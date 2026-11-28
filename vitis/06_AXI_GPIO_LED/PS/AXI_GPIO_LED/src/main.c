  #include "xparameters.h"
 #include "xgpiops.h"
 #include "xgpio.h"
 #include "xscugic.h"
 #include "xil_exception.h"
 #include "xplatform_info.h"
 #include <xil_printf.h>
 #include "sleep.h"

 /************************** Constant Definitions *****************************/

 //The following constants map to xparameters.h
 #define GPIOPS_DEVICE_ID    XPAR_XGPIOPS_0_DEVICE_ID     //PS GPIO device ID
 #define AXI_GPIO_DEVICE_ID  XPAR_AXI_GPIO_0_DEVICE_ID    //PL AXI GPIO device ID
 #define SCUGIC_ID           XPAR_SCUGIC_0_DEVICE_ID      //Generic interrupt controller ID
 #define AXI_GPIO_INT_ID     XPAR_FABRIC_GPIO_0_VEC_ID    //PL AXI GPIO interrupt ID

 #define MIO_LED       8                                  //LED connected to MIO0
 #define KEY_CHANNEL1  1                                  //PL key uses AXI GPIO channel 1
 #define KEY_CH1_MASK  XGPIO_IR_CH1_MASK                  //Interrupt bit of channel 1

 /************************** Function Prototypes ******************************/
 void instance_init();
 int setup_interrupt_system(XScuGic *gic_inst_ptr, XGpio *axi_gpio_inst_ptr,
     u16 AXI_GpioIntrId);
 static void intr_handler(void *callback_ref);

 /**************************Global Variable Definitions ***********************/
 XGpioPs gpiops_inst;        //PS GPIO driver instance
 XGpio   axi_gpio_inst;      //PL AXI GPIO driver instance
 XScuGic scugic_inst;        //Interrupt controller driver instance
 int led_value=1;            //Display state of PS LED2
 u16 time = 0;
 /************************** Function Definitions *****************************/

 int main(void)
 {
     int status;

     //Initialize the device drivers
     instance_init();

     xil_printf("AXI_Gpio interrupt test \r\n");

     //Set the LED MIO pin as output and enable it
     XGpioPs_SetDirectionPin(&gpiops_inst, MIO_LED, 1);
     XGpioPs_SetOutputEnablePin(&gpiops_inst, MIO_LED, 1);
     XGpioPs_WritePin(&gpiops_inst, MIO_LED, led_value);

     //Set up the interrupt; print a message and exit on error
     status = setup_interrupt_system(&scugic_inst, &axi_gpio_inst, AXI_GPIO_INT_ID);
     if (status != XST_SUCCESS) {
         xil_printf("Setup interrupt system failed\r\n");
         return XST_FAILURE;
     }

     return XST_SUCCESS;
 }

 //Initialize the device drivers
 void instance_init()
 {
     XScuGic_Config *scugic_cfg_ptr;
     XGpioPs_Config *gpiops_cfg_ptr;

     //Initialize the interrupt controller driver
 	scugic_cfg_ptr = XScuGic_LookupConfig(SCUGIC_ID);
     XScuGic_CfgInitialize(&scugic_inst, scugic_cfg_ptr, scugic_cfg_ptr->CpuBaseAddress);

     //Initialize the PS GPIO driver
     gpiops_cfg_ptr = XGpioPs_LookupConfig(GPIOPS_DEVICE_ID );
     XGpioPs_CfgInitialize(&gpiops_inst, gpiops_cfg_ptr, gpiops_cfg_ptr->BaseAddr);

     //Initialize the PL AXI GPIO driver
     XGpio_Initialize(&axi_gpio_inst, AXI_GPIO_DEVICE_ID);
 }

 //Set up the interrupt system and enable the key interrupt
 //  @param   GicInstancePtr is a pointer to the XScuGic driver instance
 //  @param   gpio is a pointer to the GPIO instance connected to the interrupt
 //  @param   GpioIntrId is the GPIO interrupt ID
 //  @return  XST_SUCCESS on success, otherwise XST_FAILURE
 int setup_interrupt_system(XScuGic *gic_inst_ptr, XGpio *axi_gpio_inst_ptr, u16 AXI_GpioIntrId)
 {
     //Set up and enable exceptions
     Xil_ExceptionInit();
     Xil_ExceptionRegisterHandler(XIL_EXCEPTION_ID_INT,
             (Xil_ExceptionHandler) XScuGic_InterruptHandler, gic_inst_ptr);
     Xil_ExceptionEnable();

     //Set interrupt priority and trigger type (priority 0xA0, high level)
     XScuGic_SetPriorityTriggerType(gic_inst_ptr, AXI_GpioIntrId, 0xA0, 0x01);
     //Connect the interrupt handler
     XScuGic_Connect(gic_inst_ptr, AXI_GpioIntrId,
             (Xil_ExceptionHandler) intr_handler, (void *) axi_gpio_inst_ptr);

     //Enable the interrupt from the AXI GPIO
     XScuGic_Enable(gic_inst_ptr, AXI_GpioIntrId);

     //Configure the PL AXI GPIO
	 //Set AXI GPIO channel 1 as input
     XGpio_SetDataDirection(axi_gpio_inst_ptr, KEY_CHANNEL1, 1);
     XGpio_InterruptEnable(axi_gpio_inst_ptr, KEY_CH1_MASK);  //Enable the channel 1 interrupt
     XGpio_InterruptGlobalEnable(axi_gpio_inst_ptr);          //Enable the AXI GPIO global interrupt

     return XST_SUCCESS;
 }

 //Interrupt handler
 //  @param   CallBackRef is the callback reference from the upper layer
 static void intr_handler(void *callback_ref)
 {  
    XGpio *axi_gpio_inst_ptr = (XGpio *)callback_ref;
    usleep(20000); 
                                                 //Wait 20 ms to debounce the key
   if (XGpio_DiscreteRead(axi_gpio_inst_ptr, KEY_CHANNEL1) == 0) 
   {    
        //Valid key press
        time ++ ; 
 	    xil_printf("%d.AXI GPIO Interrupt Test!\r\n",time);
 	    led_value = ~led_value;
 	    XGpioPs_WritePin(&gpiops_inst, MIO_LED, led_value);	  //Change the LED state
 	    XGpio_InterruptDisable(axi_gpio_inst_ptr, KEY_CH1_MASK);//Disable the AXI GPIO interrupt
    }
 	  XGpio_InterruptClear(axi_gpio_inst_ptr, KEY_CH1_MASK);  //Clear the interrupt
 	  XGpio_InterruptEnable(axi_gpio_inst_ptr, KEY_CH1_MASK); //Enable the AXI GPIO interrupt
 }