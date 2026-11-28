#include "xparameters.h"
#include "xstatus.h"
#include <xil_printf.h>
#include "xgpiops.h"
#include "sleep.h"

//define GPIO_DEVICE_ID
#define GPIO_DEVICE_ID  XPAR_XGPIOPS_0_DEVICE_ID

#define MIO_LED1		8
#define MIO_LED2		7
#define MIO_KEY1		0
#define MIO_KEY2		12

#define EMIO_LED1		54
#define EMIO_LED2		55
#define EMIO_KEY1		57
#define EMIO_KEY2		56


XGpioPs Gpio;	/* The driver instance for GPIO Device. */
XGpioPs_Config *ConfigPtr;

int main(void)
{
	print("GPIO KEY LED Test! \r\n");

	int Status;

	ConfigPtr = XGpioPs_LookupConfig(GPIO_DEVICE_ID);
	Status = XGpioPs_CfgInitialize(&Gpio, ConfigPtr,ConfigPtr->BaseAddr);

	if (Status != XST_SUCCESS)
	{
		return XST_FAILURE;
	}

	//Set the direction for the pin to be output
	XGpioPs_SetDirectionPin(&Gpio, MIO_LED1, 1);
	XGpioPs_SetDirectionPin(&Gpio, MIO_LED2, 1);
	XGpioPs_SetDirectionPin(&Gpio, EMIO_LED1, 1);
	XGpioPs_SetDirectionPin(&Gpio, EMIO_LED2, 1);

	//Enable the Output enable for the LED Pin.
	XGpioPs_SetOutputEnablePin(&Gpio, MIO_LED1, 1);
	XGpioPs_SetOutputEnablePin(&Gpio, MIO_LED2, 1);
	XGpioPs_SetOutputEnablePin(&Gpio, EMIO_LED1, 1);
	XGpioPs_SetOutputEnablePin(&Gpio, EMIO_LED2, 1);

	//Set the direction for the pin to be input
	XGpioPs_SetDirectionPin(&Gpio, MIO_KEY1, 0);
	XGpioPs_SetDirectionPin(&Gpio, MIO_KEY2, 0);
	XGpioPs_SetDirectionPin(&Gpio, EMIO_KEY1, 0);
	XGpioPs_SetDirectionPin(&Gpio, EMIO_KEY2, 0);

	//Enable the Output enable for the KEY Pin.
	XGpioPs_SetOutputEnablePin(&Gpio, MIO_LED1, 1);
	XGpioPs_SetOutputEnablePin(&Gpio, MIO_LED2, 1);
	XGpioPs_SetOutputEnablePin(&Gpio, EMIO_KEY1, 1);
	XGpioPs_SetOutputEnablePin(&Gpio, EMIO_KEY2, 1);

	//set LED initial state
	XGpioPs_WritePin(&Gpio, MIO_LED1, 0x0);
    XGpioPs_WritePin(&Gpio, MIO_LED2, 0x0);
    XGpioPs_WritePin(&Gpio, EMIO_LED1, 0x0);
    XGpioPs_WritePin(&Gpio, EMIO_LED2, 0x0);

    while(1)
    {
    	//MIO
    	XGpioPs_WritePin(&Gpio, MIO_LED1, ~XGpioPs_ReadPin(&Gpio, MIO_KEY1));
    	XGpioPs_WritePin(&Gpio, MIO_LED2, ~XGpioPs_ReadPin(&Gpio, MIO_KEY2));
    	//EMIO
    	XGpioPs_WritePin(&Gpio, EMIO_LED1, ~XGpioPs_ReadPin(&Gpio, EMIO_KEY1));
    	XGpioPs_WritePin(&Gpio, EMIO_LED2, ~XGpioPs_ReadPin(&Gpio, EMIO_KEY2));
    }
}
