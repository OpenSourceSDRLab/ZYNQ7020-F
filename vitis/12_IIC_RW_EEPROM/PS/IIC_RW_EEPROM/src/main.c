/***************************** Include Files *********************************/
#include "xparameters.h"
#include "sleep.h"
#include "xiicps.h"
#include "xscugic.h"
#include "xil_exception.h"
#include "xil_printf.h"
#include "xplatform_info.h"
/************************** Constant Definitions *****************************/
#define INTC_DEVICE_ID	 XPAR_SCUGIC_SINGLE_DEVICE_ID //Interrupt controller device ID
#define I2C0_DEVICE_ID   XPAR_XIICPS_0_DEVICE_ID      //Device ID of IIC controller 0
#define I2C0_INT_ID      XPAR_XIICPS_0_INTR           //Interrupt ID of IIC controller 0

#define IIC_SCLK_RATE		100000                   //IIC clock rate
#define SLV_MON_LOOP_COUNT 0x0001FFFF	             //Slave monitor loop counter

//The page size of the on-board EEPROM is 32 bytes
#define PAGE_SIZE_32	32
//Start word address of the EEPROM read/write test
#define EEPROM_START_ADDRESS	0

/**************************** Type Definitions *******************************/
typedef u16 AddressType;   //Word address type of the on-board EEPROM

/************************** Function Prototypes ******************************/
int IicPsEepromIntrExample(void);
static int EepromWriteData(XIicPs *IicInstance, u16 ByteCount);
static int EepromReadData(XIicPs *IicInstance, u8 *BufferPtr, u16 ByteCount);
static void Handler(void *CallBackRef, u32 Event);
static int IicPsSlaveMonitor(u16 Address, u16 DeviceId, u32 Int_Id);
static int SetupInterruptSystem(XIicPs *IicPsPtr, u32 Int_Id);
static int IicPsFindEeprom(u16 *EepromSlvAddr, u32 *PageSize);
static int IicPsConfig(u16 DeviceId, u32 Int_Id);
/************************** Variable Definitions *****************************/
XIicPs IicInstance;		        //IIC driver instance
XScuGic GicInstance;	        //Interrupt controller driver instance

//Write buffer for page writes
u8 WriteBuffer[sizeof(AddressType) + PAGE_SIZE_32];
//Read buffer for page reads
u8 ReadBuffer[PAGE_SIZE_32];

volatile u8 TransmitComplete;	//Send complete flag
volatile u8 ReceiveComplete;	//Receive complete flag
volatile u32 TotalErrorCount;	//Total error count
volatile u32 SlaveResponse;		//Slave response flag

u16 EepromAddr= 0x50;     //Actual device address of the on-board EEPROM
u16 EepromSlvAddr;        //EEPROM address found in slave monitor mode
u32 PageSize;             //EEPROM page size found in slave monitor mode
/************************** Function Definitions *****************************/
//main calls the IIC EEPROM interrupt example function
int main(void)
{
	int Status;
    int Index;

	xil_printf("IIC EEPROM Interrupt Example Test \r\n");

	//Run the IIC interrupt mode example
	Status = IicPsEepromIntrExample();
	if (Status != XST_SUCCESS) {
		xil_printf("IIC EEPROM Interrupt Example Test Failed\r\n");
		return XST_FAILURE;
	}
	xil_printf("Successfully ran IIC EEPROM Interrupt Example Test\r\n");
	//Print the data written to the EEPROM
	for (Index = 0; Index <PageSize; Index++) {
		xil_printf("eeprom word address is %d\t,Data is %d\n",Index,ReadBuffer[Index]);
	}

	return XST_SUCCESS;
}

//Write one page to the EEPROM, read it back and verify
int IicPsEepromIntrExample()
{
	u32 Index;
	int Status;
	AddressType Address = EEPROM_START_ADDRESS;
	int WrBfrOffset;
    //Find the EEPROM
	IicPsFindEeprom(&EepromSlvAddr,&PageSize);

	//Initialize the write and read buffers
		WriteBuffer[0] = (u8) (Address >> 8);
		WriteBuffer[1] = (u8) (Address);
		WrBfrOffset = 2;
	for (Index = 0; Index < PageSize; Index++) {
		WriteBuffer[WrBfrOffset + Index] = Index;
		ReadBuffer[Index] = 0;
	}
	//Write data to the EEPROM
	Status = EepromWriteData(&IicInstance, WrBfrOffset + PageSize);
	if (Status != XST_SUCCESS) {
		return XST_FAILURE;
	}
	//Read data from the EEPROM
	Status = EepromReadData(&IicInstance, ReadBuffer, PageSize);
	if (Status != XST_SUCCESS) {
		return XST_FAILURE;
	}
	//Verify that the data read matches the data written
	for (Index = 0; Index < PageSize; Index++) {
		if (ReadBuffer[Index] != WriteBuffer[Index + WrBfrOffset]) {
			return XST_FAILURE;
		}
	}
	return XST_SUCCESS;
}

//Function that finds the EEPROM
// @param	pointer to the EEPROM address
// @param	pointer to the page size
 static int IicPsFindEeprom(u16 *EepromSlvAddr,u32 *PageSize)
{
	int Status;
            //Use slave monitor mode to check whether the EEPROM is on the IIC bus
			Status = IicPsSlaveMonitor(EepromAddr,I2C0_DEVICE_ID,I2C0_INT_ID);
			if (Status == XST_SUCCESS) {
				*EepromSlvAddr = EepromAddr;
				*PageSize = PAGE_SIZE_32;
				return XST_SUCCESS;
			}
			return XST_FAILURE;
}

 //Set up the interrupt system so the IIC controller can raise interrupts
 //@param  pointer to the IIC driver instance, connected to the interrupt controller
 static int SetupInterruptSystem(XIicPs *IicPsPtr, u32 Int_Id)
 {
 	XScuGic_Config *IntcConfig;

 	IntcConfig = XScuGic_LookupConfig(INTC_DEVICE_ID);
     XScuGic_CfgInitialize(&GicInstance, IntcConfig,
 					IntcConfig->CpuBaseAddress);

 	//Set up and enable exceptions
 	Xil_ExceptionInit();
 	Xil_ExceptionRegisterHandler(XIL_EXCEPTION_ID_IRQ_INT,
 				(Xil_ExceptionHandler)XScuGic_InterruptHandler,
 				&GicInstance);
 	Xil_ExceptionEnable();
    //Connect the handler for the IIC controller interrupt
 	XScuGic_Connect(&GicInstance, Int_Id,
 			(Xil_InterruptHandler)XIicPs_MasterInterruptHandler,
 			(void *)IicPsPtr);
     //Enable the IIC controller interrupt
 	XScuGic_Enable(&GicInstance, Int_Id);
 	return XST_SUCCESS;
 }

 //Handles IIC data events; called when an interrupt occurs
 //@param callback pointer to the IIC driver instance
 //@param Event holds the kind of event that occurred
 void Handler(void *CallBackRef, u32 Event)
 {
 	//All data has been transferred
 	if (0 != (Event & XIICPS_EVENT_COMPLETE_SEND)) {
 		TransmitComplete = TRUE;
 	} else if (0 != (Event & XIICPS_EVENT_COMPLETE_RECV)){
 		ReceiveComplete = TRUE;
 	} else if (0 != (Event & XIICPS_EVENT_SLAVE_RDY)) {
 		SlaveResponse = TRUE;
 	} else if (0 != (Event & XIICPS_EVENT_ERROR)){
 		TotalErrorCount++;
 	}
 }

// IIC controller initialization
// @param device ID and interrupt ID of the IIC controller
static int IicPsConfig(u16 DeviceId, u32 Int_Id)
{
	XIicPs_Config *ConfigPtr;

	ConfigPtr = XIicPs_LookupConfig(DeviceId);
    XIicPs_CfgInitialize(&IicInstance, ConfigPtr,
					ConfigPtr->BaseAddress);

	 SetupInterruptSystem(&IicInstance, I2C0_INT_ID);

	//Call the status handler when an interrupt occurs
	XIicPs_SetStatusHandler(&IicInstance, (void *) &IicInstance,(XIicPs_IntrHandler) Handler);
	//Set the IIC serial clock rate
	XIicPs_SetSClk(&IicInstance, IIC_SCLK_RATE);
	return XST_SUCCESS;
}

//Check that the slave responds using slave monitor mode
//@param EEPROM device address
//@param IIC controller device ID
//@param IIC controller interrupt ID
 static int IicPsSlaveMonitor(u16 Address, u16 DeviceId, u32 Int_Id)
{
	u32 Index;
	XIicPs *IicPtr;
	SlaveResponse = FALSE;

	//Initialize and configure the IIC controller
	IicPsConfig(DeviceId,Int_Id);

	IicPtr = &IicInstance;
	XIicPs_DisableAllInterrupts(IicPtr->Config.BaseAddress);
	XIicPs_EnableSlaveMonitor(&IicInstance, Address);

	TotalErrorCount = 0;
	Index = 0;

	//Wait for the slave response interrupt in slave monitor mode
	while ((!SlaveResponse) && (Index < SLV_MON_LOOP_COUNT)) {
		Index++;
		//If the slave is absent the hardware raises a NACK interrupt
		if (0 != TotalErrorCount) {
			xil_printf("Test error unexpected NACK\n");
			return XST_FAILURE;
		}
	}

	if (Index >= SLV_MON_LOOP_COUNT) {
		return XST_FAILURE;
	}
	XIicPs_DisableSlaveMonitor(&IicInstance);
	return XST_SUCCESS;
}

//Write the buffer to the EEPROM
// @param ByteCount number of bytes in the buffer to write
//Note: the byte count must not exceed the EEPROM page size, PAGE_SIZE
static int EepromWriteData(XIicPs *IicInstance, u16 ByteCount)
{
	TransmitComplete = FALSE;

	//Send data in interrupt-driven master mode
	XIicPs_MasterSend(IicInstance, WriteBuffer,
			   ByteCount, EepromSlvAddr);

	//Wait for the whole buffer to be sent; the loop hangs if interrupts do not work
	while (TransmitComplete == FALSE) {
		if (0 != TotalErrorCount) {
			return XST_FAILURE;
		}
	}
	//Wait for the bus to be idle before the next transfer
	while (XIicPs_BusIsBusy(IicInstance));
	//Wait for a while
	usleep(10000);          //Maximum AT24C64 write cycle time is 10 ms

	return XST_SUCCESS;
}

//Read data from the serial EEPROM into the buffer
//@param BufferPtr address of the buffer to fill
//@param ByteCount number of bytes to read
static int EepromReadData(XIicPs *IicInstance, u8 *BufferPtr, u16 ByteCount)
{
	AddressType Address = EEPROM_START_ADDRESS;
	int WrBfrOffset;

	    //The word address pointer in the EEPROM is 2 bytes
		WriteBuffer[0] = (u8) (Address >> 8);
		WriteBuffer[1] = (u8) (Address);
		WrBfrOffset = 2;
    //Write the 2-byte start word address of the test to the EEPROM
    EepromWriteData(IicInstance, WrBfrOffset);

	ReceiveComplete = FALSE;
	//Receive data from the slave in interrupt-driven mode
	XIicPs_MasterRecv(IicInstance, BufferPtr,
			   ByteCount, EepromSlvAddr);

	while (ReceiveComplete == FALSE) {
		if (0 != TotalErrorCount) {
			return XST_FAILURE;
		}
	}
	//Wait for the bus to be idle before the next transfer
	while (XIicPs_BusIsBusy(IicInstance));

	return XST_SUCCESS;
}
