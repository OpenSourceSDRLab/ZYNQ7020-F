#include "xparameters.h"
#include "xstatus.h"
#include <xil_printf.h>
#include "xgpiops.h"
#include "sleep.h"

//define GPIO_DEVICE_ID
#define GPIO_DEVICE_ID  XPAR_XGPIOPS_0_DEVICE_ID
#define MIO_LED0		7
#define MIO_LED1		8

XGpioPs Gpio;	/* The driver instance for GPIO Device. */

int main(void)
{
	int Status;
	int count = 1;

	XGpioPs_Config *ConfigPtr;
	print("MIO LED Flash Test! \r\n");

	ConfigPtr = XGpioPs_LookupConfig(GPIO_DEVICE_ID);
	Status = XGpioPs_CfgInitialize(&Gpio, ConfigPtr,
			ConfigPtr->BaseAddr);
	if (Status != XST_SUCCESS) {
			return XST_FAILURE;
		}


 	//Set the direction for the pin to be output and
	XGpioPs_SetDirectionPin(&Gpio, MIO_LED0, 1);
	XGpioPs_SetDirectionPin(&Gpio, MIO_LED1, 1);

	//Enable the Output enable for the LED Pin.
	XGpioPs_SetOutputEnablePin(&Gpio, MIO_LED0, 1);
	XGpioPs_SetOutputEnablePin(&Gpio, MIO_LED1, 1);

	while(count < 11)
	{
		/* Set the GPIO output to be low. */
	    XGpioPs_WritePin(&Gpio, MIO_LED0, 0x0);
	    XGpioPs_WritePin(&Gpio, MIO_LED1, 0x1);
	    printf("%d.Successfully ran LED1!\r\n",count);
	    sleep(1);

	    XGpioPs_WritePin(&Gpio, MIO_LED0, 0x1);
	   	XGpioPs_WritePin(&Gpio, MIO_LED1, 0x0);
	   	printf("%d.Successfully ran LED0!\r\n",count);

	   	sleep(1);
		printf("Successfully ran %d Times GPIO Test!\r\n",count);
		sleep(1);
		count++;
	}
	XGpioPs_WritePin(&Gpio, MIO_LED0, 0x0);
	XGpioPs_WritePin(&Gpio, MIO_LED1, 0x0);
	print("Successfully Finished GPIO Test!\r\n");
	return XST_SUCCESS;
}
