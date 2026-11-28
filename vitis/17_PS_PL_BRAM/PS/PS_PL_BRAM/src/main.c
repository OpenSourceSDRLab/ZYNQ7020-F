#include "xil_printf.h"
#include "stdio.h"
#include "pl_rd_bram.h"
#include "xbram.h"

#define PL_BRAM_BASE        XPAR_PL_RD_BRAM_0_S00_AXI_BASEADDR   //PL_RAM_RD base address
#define PL_BRAM_START       PL_RD_BRAM_S00_AXI_SLV_REG0_OFFSET   //RAM read start register address
#define PL_BRAM_START_ADDR  PL_RD_BRAM_S00_AXI_SLV_REG1_OFFSET   //RAM start address register address
#define PL_BRAM_LEN         PL_RD_BRAM_S00_AXI_SLV_REG2_OFFSET   //Depth the PL reads from RAM

#define START_ADDR          0  //RAM start address, range 0-1023
#define BRAM_DATA_BYTE      4  //Number of BRAM data bytes

char ch_data[1024];            //Character array written to BRAM
int ch_data_len;               //Number of characters written to BRAM

//Function declarations
void str_wr_bram();
void str_rd_bram();

//main function
int main()
{
    while(1)
    {
        printf("Please enter data to read and write BRAM\n") ;
        scanf("%1024s", ch_data);        //User input string
        ch_data_len = strlen(ch_data);   //Compute the string length

        str_wr_bram();                   //Write the user's string to BRAM
        str_rd_bram();                   //Read data from BRAM
    }
}

//Write the string to BRAM
void str_wr_bram()
{
    int i=0,wr_cnt = 0;
    //Write one character to BRAM per loop
    for(i = BRAM_DATA_BYTE*START_ADDR ; i < BRAM_DATA_BYTE*(START_ADDR + ch_data_len) ;
            i += BRAM_DATA_BYTE){
        XBram_WriteReg(XPAR_BRAM_0_BASEADDR,i,ch_data[wr_cnt]) ;
        wr_cnt++;
    }
    //Set the length of the string written to BRAM
    PL_RD_BRAM_mWriteReg(PL_BRAM_BASE, PL_BRAM_LEN , BRAM_DATA_BYTE*ch_data_len) ;
    //Set the BRAM start address
    PL_RD_BRAM_mWriteReg(PL_BRAM_BASE, PL_BRAM_START_ADDR, BRAM_DATA_BYTE*START_ADDR) ;
    //Raise the BRAM start signal
    PL_RD_BRAM_mWriteReg(PL_BRAM_BASE, PL_BRAM_START , 1) ;
    //Lower the BRAM start signal
    PL_RD_BRAM_mWriteReg(PL_BRAM_BASE, PL_BRAM_START , 0) ;
}

//Read data from BRAM
void str_rd_bram()
{
    int read_data=0,i=0;
    //Read data from BRAM in a loop
    for(i = BRAM_DATA_BYTE*START_ADDR ; i < BRAM_DATA_BYTE*(START_ADDR + ch_data_len) ;
            i += BRAM_DATA_BYTE){
        read_data = XBram_ReadReg(XPAR_BRAM_0_BASEADDR,i) ;
        printf("BRAM address is %d\t,Read data is %c\n",i/BRAM_DATA_BYTE ,read_data) ;
    }
}
