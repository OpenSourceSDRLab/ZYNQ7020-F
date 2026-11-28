#include "xparameters.h"
#include "xscugic.h"
#include "xil_printf.h"
#include "xil_exception.h"
#include "xil_mmu.h"
#include "stdio.h"
#include "breath_led_ip.h"

//Macro definitions
#define INTC_DEVICE_ID	     XPAR_SCUGIC_SINGLE_DEVICE_ID //Interrupt controller ID
#define SHARE_BASE  	     0xffff0000                   //Shared OCM base address

#define CPU0_ID              XSCUGIC_SPI_CPU0_MASK        //CPU0 ID
#define SOFT_INTR_ID_TO_CPU0 0                            //Software interrupt number 0, range 0-15
#define SOFT_INTR_ID_TO_CPU1 1                            //Software interrupt number 1, range 0-15

#define  LED_IP_BASEADDR     XPAR_BREATH_LED_IP_0_S0_AXI_BASEADDR //LED IP base address
#define  LED_IP_REG0         BREATH_LED_IP_S0_AXI_SLV_REG0_OFFSET //LED IP register 0 address
#define  LED_IP_REG1         BREATH_LED_IP_S0_AXI_SLV_REG1_OFFSET //LED IP register 1 address

//Function declarations
void cpu1_intr_init(XScuGic *intc_ptr);
void soft_intr_handler(void *CallbackRef);

//Global variables
XScuGic Intc;               //Interrupt controller driver instance
int soft_intr_flag = 0;     //Software interrupt flag
int freq_gear;              //Frequency level

//CPU1 main function
int main()
{
	int freq_step = 0;
	//S=b1 TEX=b100 AP=b11, Domain=b1111, C=b0, B=b0
	Xil_SetTlbAttributes(SHARE_BASE,0x14de2);    //Disable caching of the OCM

	//CPU1 interrupt setup
	cpu1_intr_init(&Intc);
	//Turn the breathing LED on
	BREATH_LED_IP_mWriteReg(LED_IP_BASEADDR, LED_IP_REG0, 1);//1
	while(1){
		if(soft_intr_flag){
			freq_gear = Xil_In8(SHARE_BASE);     //Read data from the shared OCM
			xil_printf("CUP1 Received data is %d\r\n",freq_gear) ;
			switch(freq_gear){
				case 1 : freq_step = 1;break;
				case 2 : freq_step = 3;break;
				case 3 : freq_step = 5;break;
				case 4 : freq_step = 7;break;
				case 5 : freq_step = 9;break;
				default : freq_step = 1;break;
			}
			//Set the breathing frequency; MSB = 1 makes it take effect
			BREATH_LED_IP_mWriteReg(LED_IP_BASEADDR,LED_IP_REG1,(0x80000000|freq_step));
			//Trigger an interrupt to CPU0
			XScuGic_SoftwareIntr(&Intc,SOFT_INTR_ID_TO_CPU0,CPU0_ID);
			soft_intr_flag = 0;
		}
	}
	return 0 ;
}

//CPU1 interrupt setup
void cpu1_intr_init(XScuGic *intc_ptr)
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

    XScuGic_Connect(intc_ptr, SOFT_INTR_ID_TO_CPU1,
          (Xil_ExceptionHandler)soft_intr_handler, (void *)intc_ptr);

    XScuGic_Enable(intc_ptr, SOFT_INTR_ID_TO_CPU1); //CPU1 software interrupt
}

//Software interrupt handler
void soft_intr_handler(void *CallbackRef)
{
	xil_printf("This is CUP1,Soft Interrupt from CPU0\r\n") ;
	soft_intr_flag = 1;
}
