#include "xparameters.h"		//Device parameters
#include "xadcps.h"				//PS XADC function declarations
#include "stdio.h"				//printf declaration
#include "xil_printf.h"			//print declaration
#include "sleep.h"				//sleep declaration

#define XADC_DEVICE_ID   XPAR_XADCPS_0_DEVICE_ID //PS XADC device ID

static  XAdcPs           xadc_inst;              //XADC driver instance

int main(void)
{
	XAdcPs_Config *ConfigPtr;   	//XADC configuration pointer

	u32 temp_rawdata=0;           	//Raw temperature data
	u32 vcc_pint_rawdata=0;       	//PS core voltage, raw data
	u32 vcc_paux_rawdata;       	//PS auxiliary voltage, raw data
	u32 vcc_pddr_rawData;       	//PS DDR voltage, raw data
	u32 vcc_int_rawdata;        	//PL core voltage, raw data
	u32 vcc_aux_rawdata;        	//PL auxiliary voltage, raw data
	u32 vcc_bram_rawData;       	//PL BRAM voltage, raw data

	float temp=0;                 	//Temperature
	float vcc_pint=0;             	//PS core voltage
	float vcc_paux=0;             	//PS auxiliary voltage
	float vcc_pddr;             	//PS DDR voltage
	float vcc_int;              	//PL core voltage
	float vcc_aux;              	//PL auxiliary voltage
	float vcc_bram;             	//PL BRAM voltage

	//Initialize the XADC driver
	ConfigPtr = XAdcPs_LookupConfig(XADC_DEVICE_ID);
	XAdcPs_CfgInitialize(&xadc_inst, ConfigPtr, ConfigPtr->BaseAddress);

	//Set the XADC to "default safe mode"
	XAdcPs_SetSequencerMode(&xadc_inst, XADCPS_SEQ_MODE_SAFE);

	while(1){
      //Read the raw temperature sensor data
      temp_rawdata = XAdcPs_GetAdcData(&xadc_inst, XADCPS_CH_TEMP);
      //Convert to temperature
      temp = XAdcPs_RawToTemperature(temp_rawdata);

      //Read VCCPINT and convert to voltage
      vcc_pint_rawdata = XAdcPs_GetAdcData(&xadc_inst, XADCPS_CH_VCCPINT);
      vcc_pint = XAdcPs_RawToVoltage(vcc_pint_rawdata);

      //Read VCCPAUX and convert to voltage
      vcc_paux_rawdata = XAdcPs_GetAdcData(&xadc_inst, XADCPS_CH_VCCPAUX);
      vcc_paux = XAdcPs_RawToVoltage(vcc_paux_rawdata);

      //Read VCCPDRO and convert to voltage
      vcc_pddr_rawData = XAdcPs_GetAdcData(&xadc_inst, XADCPS_CH_VCCPDRO);
      vcc_pddr = XAdcPs_RawToVoltage(vcc_pddr_rawData);

      //Read VCCINT and convert to voltage
      vcc_int_rawdata = XAdcPs_GetAdcData(&xadc_inst, XADCPS_CH_VCCINT);
      vcc_int = XAdcPs_RawToVoltage(vcc_int_rawdata);

      //Read VCCAUX and convert to voltage
      vcc_aux_rawdata = XAdcPs_GetAdcData(&xadc_inst, XADCPS_CH_VCCAUX);
      vcc_aux = XAdcPs_RawToVoltage(vcc_aux_rawdata);

      //Read VBRAM and convert to voltage
      vcc_bram_rawData = XAdcPs_GetAdcData(&xadc_inst, XADCPS_CH_VBRAM);
      vcc_bram = XAdcPs_RawToVoltage(vcc_bram_rawData);

      //Print temperature and voltages
      printf("Raw Temp    %lu, Real Temp    %fC \n", temp_rawdata,     temp);
      printf("Raw VccPInt %lu, Real VccPInt %fV \n", vcc_pint_rawdata, vcc_pint);
      printf("Raw VccPAux %lu, Real VccPAux %fV \n", vcc_paux_rawdata, vcc_paux);
      printf("Raw VccPDDR %lu, Real VccPDDR %fV \n", vcc_pddr_rawData, vcc_pddr);
      printf("Raw VccInt  %lu, Real VccInt  %fV \n", vcc_int_rawdata,  vcc_int);
      printf("Raw VccAux  %lu, Real VccAux  %fV \n", vcc_aux_rawdata,  vcc_aux);
      printf("Raw VccBram %lu, Real VccBram %fV \n\r",vcc_bram_rawData, vcc_bram);

      //Wait 5 s
      sleep(5);
	}

  return 0;
 }
