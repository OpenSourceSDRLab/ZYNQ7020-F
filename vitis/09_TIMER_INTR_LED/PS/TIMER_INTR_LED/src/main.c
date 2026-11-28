#include "xparameters.h"				//Device parameter definitions
#include "xscutimer.h"					//Timer interrupt function declarations
#include "xscugic.h"					//Interrupt function declarations
#include "xgpiops.h"					//PS GPIO function declarations
#include "xil_printf.h"

#define TIMER_DEVICE_ID     XPAR_XSCUTIMER_0_DEVICE_ID   //Timer ID
#define INTC_DEVICE_ID      XPAR_SCUGIC_SINGLE_DEVICE_ID //Interrupt controller ID
#define TIMER_IRPT_INTR     XPAR_SCUTIMER_INTR           //Timer interrupt ID
#define GPIO_DEVICE_ID      XPAR_XGPIOPS_0_DEVICE_ID     //GPIO_PS device ID
#define MIO_LED             8                            //LED connected to MIO0

//Private timer clock = CPU clock / 2 = 333 MHz
//Blink every 0.2 s: 0.2*1000_000_000/(1000/333) - 1 = 3F83C3F
#define TIMER_LOAD_VALUE    0x3F83C3F                    //Timer load value

XScuGic Intc;               //Interrupt controller driver instance
XScuTimer Timer;            //Timer driver instance
XGpioPs Gpio;               //GPIO driver instance

//MIO pin initialization
int mio_init(XGpioPs *mio_ptr)
{
	int status;

    XGpioPs_Config *mio_cfg_ptr;
    mio_cfg_ptr = XGpioPs_LookupConfig(GPIO_DEVICE_ID);
    if (NULL == mio_cfg_ptr)
        return XST_FAILURE;
    status = XGpioPs_CfgInitialize(mio_ptr, mio_cfg_ptr, mio_cfg_ptr->BaseAddr);
    if (status != XST_SUCCESS)
        return XST_FAILURE;

    //Set pin direction: 0 input, 1 output
    XGpioPs_SetDirectionPin(&Gpio, MIO_LED, 1);
    //Enable pin output: 0 disabled, 1 enabled
    XGpioPs_SetOutputEnablePin(&Gpio, MIO_LED, 1);
    return XST_SUCCESS;
}

//Timer initialization
int timer_init(XScuTimer *timer_ptr)
{
	int status;
    //Initialize the private timer
    XScuTimer_Config *timer_cfg_ptr;
    timer_cfg_ptr = XScuTimer_LookupConfig(TIMER_DEVICE_ID);
    if (NULL == timer_cfg_ptr)
        return XST_FAILURE;
    status = XScuTimer_CfgInitialize(timer_ptr, timer_cfg_ptr,timer_cfg_ptr->BaseAddr);
    if (status != XST_SUCCESS)
        return XST_FAILURE;

    XScuTimer_LoadTimer(timer_ptr, TIMER_LOAD_VALUE); // Load the period count
    XScuTimer_EnableAutoReload(timer_ptr);            // Set auto-reload mode

    return XST_SUCCESS;
}

//Timer interrupt handler
void timer_intr_handler(void *CallBackRef)
{
    //LED state, used to toggle the LED
    static int led_state = 0;
    XScuTimer *timer_ptr = (XScuTimer *) CallBackRef;
    if(led_state == 0)
        led_state = 1;
    else
        led_state = 0;
    //Write 0 or 1 to the pin
    XGpioPs_WritePin(&Gpio, MIO_LED,led_state);
    //Clear the timer interrupt flag
    XScuTimer_ClearInterruptStatus(timer_ptr);
}

//Timer interrupt setup
void timer_intr_init(XScuGic *intc_ptr,XScuTimer *timer_ptr)
{
	//Initialize the interrupt controller
    XScuGic_Config *intc_cfg_ptr;
    intc_cfg_ptr = XScuGic_LookupConfig(INTC_DEVICE_ID);
    XScuGic_CfgInitialize(intc_ptr, intc_cfg_ptr,intc_cfg_ptr->CpuBaseAddress);
    //Set up and enable exception handling
    Xil_ExceptionRegisterHandler(XIL_EXCEPTION_ID_INT,
            (Xil_ExceptionHandler)XScuGic_InterruptHandler, intc_ptr);
    Xil_ExceptionEnable();

    //Set up the timer interrupt
    XScuGic_Connect(intc_ptr, TIMER_IRPT_INTR,
          (Xil_ExceptionHandler)timer_intr_handler, (void *)timer_ptr);

    XScuGic_Enable(intc_ptr, TIMER_IRPT_INTR); //Enable the timer interrupt in the GIC
    XScuTimer_EnableInterrupt(timer_ptr);      //Enable the timer interrupt
}

//main function
int main()
{
	int status;
    xil_printf("SCU Timer Interrupt Test \r\n");

    mio_init(&Gpio);                 //MIO pin initialization
    status = timer_init(&Timer);     //Initialize the timer
    if (status != XST_SUCCESS) {
        xil_printf("Timer Initial Failed\r\n");
        return XST_FAILURE;
    }
    timer_intr_init(&Intc,&Timer);   //Timer interrupt setup
    XScuTimer_Start(&Timer);         //Start the timer

    while(1);
    return 0;
}
