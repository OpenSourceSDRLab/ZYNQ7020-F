#include "xparameters.h"
#include "xscugic.h"
#include "xil_printf.h"
#include "xil_exception.h"
#include "xil_mmu.h"
#include "stdio.h"

//Macro definitions
#define INTC_DEVICE_ID	     XPAR_SCUGIC_SINGLE_DEVICE_ID //Interrupt controller ID
#define SHARE_BASE           0xffff0000                   //Shared OCM base address
#define CPU1_COPY_ADDR       0xfffffff0                   //Address that holds the CPU1 application start address
#define CPU1_START_ADDR      0x10000000                   //CPU1 application start address

#define CPU1_ID              XSCUGIC_SPI_CPU1_MASK        //CPU1 ID
#define SOFT_INTR_ID_TO_CPU0 0                            //Software interrupt number 0, range 0-15
#define SOFT_INTR_ID_TO_CPU1 1                            //Software interrupt number 1, range 0-15

//The "SEV" instruction wakes CPU1 and jumps to the program
#define sev()                __asm__("sev")               //Inline assembly: send event instruction

//Function declarations
void start_cpu1();
void cpu0_intr_init(XScuGic *intc_ptr);
void soft_intr_handler(void *CallbackRef);

//Global variables
XScuGic Intc;                    //Interrupt controller driver instance
int rec_freq_flag = 0;           //Flag: breathing frequency setting received
int freq_gear;                   //Frequency level

//CPU0 main function
int main()
{
	//S=b1 TEX=b100 AP=b11, Domain=b1111, C=b0, B=b0
	Xil_SetTlbAttributes(SHARE_BASE,0x14de2);    //Disable caching of the OCM

	//S=b1 TEX=b100 AP=b11, Domain=b1111, C=b0, B=b0
	Xil_SetTlbAttributes(CPU1_COPY_ADDR,0x14de2);//Disable caching of 0xfffffff0

	//Start CPU1
	start_cpu1();
	//CPU0 interrupt setup
	cpu0_intr_init(&Intc);
	while(1){
		if(rec_freq_flag == 0){
			xil_printf("This is CPU0,Please input the numbers 1~5 to change "
					"breath led frequency\r\n");
			scanf("%d",&freq_gear);
			if(freq_gear >= 1 && freq_gear <=5){
				xil_printf("You input number is %d\r\n",freq_gear);
				//Write the input data to the shared address
				Xil_Out8(SHARE_BASE,freq_gear);
				//Trigger an interrupt to CPU1
				XScuGic_SoftwareIntr(&Intc,SOFT_INTR_ID_TO_CPU1,CPU1_ID);
				rec_freq_flag = 1;
			}
			else{
				xil_printf("Error,The number range is 1~5\r\n");
				xil_printf("\r\n");
			}
		}
	}
	return 0 ;
}

//Start CPU1 (used for booting from flash)
void start_cpu1()
{
	//Write the CPU1 start address to CPU1_COPY_ADDR (0xFFFFFFF0)
	Xil_Out32(CPU1_COPY_ADDR, CPU1_START_ADDR);
	dmb();  //Wait for the memory write to complete (sync)
	sev();  //Wake CPU1 with the "SEV" instruction and jump to its program
}

//CPU0 interrupt setup
void cpu0_intr_init(XScuGic *intc_ptr)
{
	//Initialize the interrupt controller
	XScuGic_Config *intc_cfg_ptr;
	intc_cfg_ptr = XScuGic_LookupConfig(INTC_DEVICE_ID);
    XScuGic_CfgInitialize(intc_ptr, intc_cfg_ptr,
    		intc_cfg_ptr->CpuBaseAddress);
    //Set up and enable exception handling
    Xil_ExceptionRegisterHandler(XIL_EXCEPTION_ID_INT,
    		(Xil_ExceptionHandler)XScuGic_InterruptHandler, intc_ptr);
    Xil_ExceptionEnable();

    XScuGic_Connect(intc_ptr, SOFT_INTR_ID_TO_CPU0,
          (Xil_ExceptionHandler)soft_intr_handler, (void *)intc_ptr);

    XScuGic_Enable(intc_ptr, SOFT_INTR_ID_TO_CPU0); //CPU0 software interrupt
}

//Software interrupt handler
void soft_intr_handler(void *CallbackRef)
{
	xil_printf("This is CPU0,Soft Interrupt from CPU1\r\n");
	xil_printf("\r\n");
	rec_freq_flag = 0;
}
