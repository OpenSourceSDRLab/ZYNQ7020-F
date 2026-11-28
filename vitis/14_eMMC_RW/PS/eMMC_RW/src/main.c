#include "xparameters.h"
#include "xil_printf.h"
#include "ff.h"
#include "xdevcfg.h"

#define FILE_NAME "1:OSSLAB.txt"                //File name

char src_str[30] = "ZYNQ7020-F"; //Text content
static FATFS fatfs;                         //File system

//Initialize the file system
int platform_init_fs()
{
	FRESULT status;
	TCHAR *Path = "1:/";
	BYTE work[FF_MAX_SS];

    //Register a work area (mount the file system)
    //f_mount must register a work area for each volume before any other file function is used
	status = f_mount(&fatfs, Path, 1);  //Mount the SD card
	if (status != FR_OK) {
		xil_printf("Volume is not FAT formated; formating FAT\r\n");
		//Format the SD card
		status = f_mkfs(Path, 0, work, sizeof work);
		if (status != FR_OK) {
			xil_printf("Unable to format FATfs\r\n");
			return -1;
		}
		//Mount the SD card again after formatting
		status = f_mount(&fatfs, Path, 1);
		if (status != FR_OK) {
			xil_printf("Unable to mount FATfs\r\n");
			return -1;
		}
	}
	return 0;
}

//Mount the SD (TF) card
int sd_mount()
{
    FRESULT status;
    //Initialize the file system (mount the SD card; format it if mounting fails)
    status = platform_init_fs();
    if(status){
        xil_printf("ERROR: f_mount returned %d!\r\n",status);
        return XST_FAILURE;
    }
    return XST_SUCCESS;
}

//Write data to the SD card
int sd_write_data(char *file_name,u32 src_addr,u32 byte_len)
{
    FIL fil;         //File object
    UINT bw;         //f_write returns the number of bytes written

    //Open a file, creating it if it does not exist
    f_open(&fil,file_name,FA_CREATE_ALWAYS | FA_WRITE);
    //Move the file read/write pointer, 0: start of file
    f_lseek(&fil, 0);
    //Write data to the file
    f_write(&fil,(void*) src_addr,byte_len,&bw);
    //Close the file
    f_close(&fil);
    return 0;
}

//Read data from the SD card
int sd_read_data(char *file_name,u32 src_addr,u32 byte_len)
{
	FIL fil;         //File object
    UINT br;         //f_read returns the number of bytes read

    //Open a file read-only
    f_open(&fil,file_name,FA_READ);
    //Move the file read/write pointer, 0: start of file
    f_lseek(&fil,0);
    //Read data from the SD card
    f_read(&fil,(void*)src_addr,byte_len,&br);
    //Close the file
    f_close(&fil);
    return 0;
}

//main function
int main()
{
    int status,len;
    char dest_str[30] = "";

    status = sd_mount();           //Mount the SD card
    if(status != XST_SUCCESS){
		xil_printf("Failed to open SD card!\r\n");
		return 0;
    }
    else
        xil_printf("Success to open SD card!\r\n");

    len = strlen(src_str);         //String length
    //Write data to the SD card
    sd_write_data(FILE_NAME,(u32)src_str,len);
    //Read data from the SD card
    sd_read_data(FILE_NAME,(u32)dest_str,len);

    //Check that the written and read strings match
    if (strcmp(src_str, dest_str) == 0)
    	xil_printf("src_str is equal to dest_str,SD card test success!\r\n");
    else
    	xil_printf("src_str is not equal to dest_str,SD card test failed!\r\n");

    return 0;
}
