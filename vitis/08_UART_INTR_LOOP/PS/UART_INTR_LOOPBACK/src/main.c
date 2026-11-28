#include "xparameters.h"		//Device parameters
#include "xuartps.h"			//PS UART function declarations
#include "xil_printf.h"			//print() function
#include "xscugic.h"			//Interrupt function declarations
#include "stdio.h"				//printf declaration

#define UART_DEVICE_ID     XPAR_PS7_UART_0_DEVICE_ID    //UART device ID
#define INTC_DEVICE_ID     XPAR_SCUGIC_SINGLE_DEVICE_ID //Interrupt controller ID
#define UART_INT_IRQ_ID    XPAR_XUARTPS_0_INTR          //UART interrupt ID

XScuGic Intc;              //Interrupt controller driver instance
XUartPs Uart_Ps;           //UART driver instance

//UART initialization function
int uart_init(XUartPs* uart_ps)
{
	int status;
    XUartPs_Config *uart_cfg;

    uart_cfg = XUartPs_LookupConfig(UART_DEVICE_ID);
    if (NULL == uart_cfg)
       return XST_FAILURE;
    status = XUartPs_CfgInitialize(uart_ps, uart_cfg, uart_cfg->BaseAddress);
    if (status != XST_SUCCESS)
       return XST_FAILURE;

    //UART self-test
     status = XUartPs_SelfTest(uart_ps);
    if (status != XST_SUCCESS)
       return XST_FAILURE;

    //Operating mode: normal
    XUartPs_SetOperMode(uart_ps, XUARTPS_OPER_MODE_NORMAL);
    //Baud rate: 115200
    XUartPs_SetBaudRate(uart_ps,115200);
    //RxFIFO interrupt trigger level
    XUartPs_SetFifoThreshold(uart_ps, 1);

    return XST_SUCCESS;
}

//UART interrupt handler
void uart_intr_handler(void *call_back_ref)
{
	XUartPs *uart_instance_ptr = (XUartPs *) call_back_ref;
    u32 rec_data = 0 ;
    u32 isr_status ;                           //Interrupt status flags

    //Read the interrupt ID register to find which interrupt fired
    isr_status = XUartPs_ReadReg(uart_instance_ptr->Config.BaseAddress,XUARTPS_IMR_OFFSET);
    isr_status &= XUartPs_ReadReg(uart_instance_ptr->Config.BaseAddress,XUARTPS_ISR_OFFSET);

    //Check whether the RxFIFO flag is set
    if (isr_status & (u32)XUARTPS_IXR_RXOVR){
        rec_data = XUartPs_RecvByte(XPAR_PS7_UART_0_BASEADDR);
        //Clear the interrupt flag
        XUartPs_WriteReg(uart_instance_ptr->Config.BaseAddress,XUARTPS_ISR_OFFSET, XUARTPS_IXR_RXOVR) ;
    }
    XUartPs_SendByte(XPAR_PS7_UART_0_BASEADDR,rec_data);
}

//UART interrupt setup
int uart_intr_init(XScuGic *intc, XUartPs *uart_ps)
{
	int status;
    //Initialize the interrupt controller
    XScuGic_Config *intc_cfg;
    intc_cfg = XScuGic_LookupConfig(INTC_DEVICE_ID);
    if (NULL == intc_cfg)
        return XST_FAILURE;
    status = XScuGic_CfgInitialize(intc, intc_cfg,intc_cfg->CpuBaseAddress);
    if (status != XST_SUCCESS)
        return XST_FAILURE;

    //Set up and enable exception handling
    Xil_ExceptionInit();
    Xil_ExceptionRegisterHandler(XIL_EXCEPTION_ID_INT,
            (Xil_ExceptionHandler)XScuGic_InterruptHandler,
            (void *)intc);
    Xil_ExceptionEnable();

    //Connect the interrupt handler
    XScuGic_Connect(intc, UART_INT_IRQ_ID,
            (Xil_ExceptionHandler) uart_intr_handler,(void *) uart_ps);
    //Set the UART interrupt trigger type
    XUartPs_SetInterruptMask(uart_ps, XUARTPS_IXR_RXOVR);
    //Enable the UART interrupt in the GIC
    XScuGic_Enable(intc, UART_INT_IRQ_ID);
    return XST_SUCCESS;
}

//main function
int main(void)
{
   int status;

   status = uart_init(&Uart_Ps);    //UART initialization
   if (status == XST_FAILURE) {
       xil_printf("Uart Initial Failed\r\n");
       return XST_FAILURE;
   }

   uart_intr_init(&Intc, &Uart_Ps); //UART interrupt setup
   while (1);
   return status;
}
