//FreeRTOS includes
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "timers.h"
//Xilinx includes
#include "xil_printf.h"
#include "xparameters.h"
#include "xgpiops.h"

#define TIMER_ID	1
#define DELAY_1_SECOND		1000UL  //Value for 1 second in milliseconds
#define DELAY_10_SECONDS	10000UL //Value for 10 seconds in milliseconds
#define TIMER_CHECK_THRESHOLD	9   //Timer check threshold

#define GPIO_DEVICE_ID XPAR_XGPIOPS_0_DEVICE_ID
#define MIOLED0 8                  //Connected to PS_LED0
XGpioPs Gpio;                       // GPIO driver instance
unsigned int PsLedVal = 0 ;         //ps_led state, 0: off, 1: on

//Function prototypes
static void prvTxTask( void *pvParameters );
static void prvRxTask( void *pvParameters );
static void vTimerCallback( TimerHandle_t pxTimer );
static void prvPsLedTask( void *pvParameters );

//Handles for the send task, receive task, queue and timer
static TaskHandle_t xTxTask;
static TaskHandle_t xRxTask;
static QueueHandle_t xQueue = NULL;
static TimerHandle_t xTimer = NULL;

char HWstring[15] = "ZYNQ7020-F";
long RxtaskCntr = 0;

int main( void )
{
	const TickType_t x10seconds = pdMS_TO_TICKS( DELAY_10_SECONDS );

	xil_printf( "Hello from Freertos example main\r\n" );

	//Create three tasks. The send and ps_led tasks have lower priority than the receive task,
	//so as soon as the send task puts an item in the queue, the receive task unblocks and preempts it
	xTaskCreate( 	prvTxTask, 				   //Task function
					( const char * ) "Tx", 	   //Text name of the task, used only for debugging
					configMINIMAL_STACK_SIZE,  //Task stack size
					NULL, 					   //Task parameter unused, set to NULL
					tskIDLE_PRIORITY,		   //Task runs at idle priority
					&xTxTask );                //Returned task handle (task control block)

	xTaskCreate( prvRxTask,                    //Task function
				 ( const char * ) "Rx",        //Task name
				 configMINIMAL_STACK_SIZE,     //Task stack size
				 NULL,                         //Parameter passed to the task function
				 tskIDLE_PRIORITY + 1,         //Task priority
				 &xRxTask );                   //Task handle

	xTaskCreate( prvPsLedTask,
				( const char * ) "Ps_Led",
				configMINIMAL_STACK_SIZE,
				NULL,
				tskIDLE_PRIORITY + 1,
				NULL);

    //Create the queue
	xQueue = xQueueCreate( 	1,					 //Maximum number of items the queue can hold
							sizeof( HWstring ) );//Size of one queue item
	//Check that the queue was created
	configASSERT( xQueue );

    //Create a software timer
	xTimer = xTimerCreate( (const char *) "Timer",//Text name of the timer, used only for debugging
							x10seconds,           //Timer period 10 s
							pdFALSE,              //Create a one-shot timer
							(void *) TIMER_ID,    //Timer ID
							vTimerCallback);      //Timer callback
	//Check that the timer was created
	configASSERT( xTimer );

	//Start the timer
	xTimerStart( xTimer, 0 );

	//Start the tasks and the timer
	vTaskStartScheduler();

	/*If all is well the scheduler now runs and main() never reaches the next line.
                    If the next line runs, there is probably not enough FreeRTOS heap to create the idle task*/
	for( ;; );
}

//Send task definition
static void prvTxTask( void *pvParameters )
{
const TickType_t x1second = pdMS_TO_TICKS( DELAY_1_SECOND );

	for( ;; )
	{
		//Wait 1 s
		vTaskDelay( x1second );

		//The queue should always be empty when the next value is sent, so the block time is 0
		xQueueSend( xQueue,		//Queue written to
					HWstring,   //Address of the data sent
					0UL );		//Block time
	}
}

//Receive task definition
static void prvRxTask( void *pvParameters )
{
char Recdstring[15] = "";

	for( ;; )
	{
		//The receive task blocks until data arrives in the queue
		xQueueReceive( 	xQueue,			//Queue read from
						Recdstring, 	//Address the data is read into
						portMAX_DELAY );//Wait for data with no timeout
		//Print the received data
		xil_printf( "Rx task received string from Tx task: %s\r\n", Recdstring );
		xil_printf( "The number of Rx task executions is %d\r\n", RxtaskCntr );
		RxtaskCntr++;
	}
}

//Timer callback definition
static void vTimerCallback( TimerHandle_t pxTimer )
{
	long lTimerId;
	configASSERT( pxTimer );

	lTimerId = ( long ) pvTimerGetTimerID( pxTimer );

	if (lTimerId != TIMER_ID) {
		xil_printf("FreeRTOS Hello World Example FAILED");
	}

	/*RxtaskCntr is updated on every call of the receive task, and the send task sends a message every 1 s,
	  which calls the receive task. The timer expires after 10 s. When it expires,
	  we expect RxtaskCntr to be at least9*/
	if (RxtaskCntr >= TIMER_CHECK_THRESHOLD) {
		xil_printf("Successfully ran FreeRTOS Hello World Example");
	} else {
		xil_printf("FreeRTOS Hello World Example FAILED");
	}

	vTaskDelete( xRxTask );
	vTaskDelete( xTxTask );
}

static void prvPsLedTask( void *pvParameters )
{
    const TickType_t x1second = pdMS_TO_TICKS(DELAY_1_SECOND);
	XGpioPs_Config *ConfigPtr;

	ConfigPtr = XGpioPs_LookupConfig(GPIO_DEVICE_ID) ;
	XGpioPs_CfgInitialize(&Gpio, ConfigPtr, ConfigPtr->BaseAddr) ;

	//Set MIO_8 as output
	XGpioPs_SetDirectionPin(&Gpio, MIOLED0, 1) ;
	//Enable MIO_8 output
	XGpioPs_SetOutputEnablePin(&Gpio, MIOLED0, 1) ;

	for( ;; )
	{
		XGpioPs_WritePin(&Gpio, MIOLED0, PsLedVal) ;
		PsLedVal = ~PsLedVal ;
		//Wait 1 s
		vTaskDelay( x1second );
    }
}