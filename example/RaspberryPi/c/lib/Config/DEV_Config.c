/*****************************************************************************
* | File      	:   DEV_Config.c
* | Author      :   Waveshare team
* | Function    :   Hardware underlying interface
* | Info        :
*                Used to shield the underlying layers of each master
*                and enhance portability with hardware SPI.
*----------------
* |	This version:   V1.0
* | Date        :   2018-11-29
* | Info        :

#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documnetation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to  whom the Software is
# furished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS OR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
# THE SOFTWARE.
#
******************************************************************************/
#include "DEV_Config.h"

int GPIO_Handle;
int SPI_Handle_M;
int SPI_Handle_S;

/******************************************************************************
function:	Write GPIO
parameter:
Info:   
******************************************************************************/
void DEV_Digital_Write(UWORD Pin, UBYTE Value)
{ 
    lgGpioWrite(GPIO_Handle, Pin, Value);
}

/******************************************************************************
function:	Read Write GPIO
parameter:
Info:   return  IO status
******************************************************************************/
UBYTE DEV_Digital_Read(UWORD Pin)
{
	UBYTE Read_value = 0;
    Read_value = lgGpioRead(GPIO_Handle,Pin);
	return Read_value;
}

/******************************************************************************
function:	Set GPIO mode
parameter:
Info:
******************************************************************************/
void DEV_GPIO_Mode(UWORD Pin, UWORD Mode)
{ 
    if(Mode == 0 || Mode == LG_SET_INPUT){
        lgGpioClaimInput(GPIO_Handle,LFLAGS,Pin);
        // printf("IN Pin = %d\r\n",Pin);
    }else{
        lgGpioClaimOutput(GPIO_Handle, LFLAGS, Pin, LG_LOW);
        // printf("OUT Pin = %d\r\n",Pin);
    }
}

/**
 * SPI
**/
void DEV_SPI_WriteByte_M(uint8_t Value)
{
    lgSpiWrite(SPI_Handle_M,(char*)&Value, 1);
}

void DEV_SPI_Write_nByte_M(uint8_t *pData, uint32_t Len)
{
    lgSpiWrite(SPI_Handle_M,(char*)pData, Len);
}

void DEV_SPI_WriteByte_S(uint8_t Value)
{
    lgSpiWrite(SPI_Handle_S,(char*)&Value, 1);
}

void DEV_SPI_Write_nByte_S(uint8_t *pData, uint32_t Len)
{
    lgSpiWrite(SPI_Handle_S,(char*)pData, Len);
}

void DEV_SPI_WriteByte_ALL(uint8_t Value)
{
    lgSpiWrite(SPI_Handle_M,(char*)&Value, 1);
    lgSpiWrite(SPI_Handle_S,(char*)&Value, 1);
}

void DEV_SPI_Write_nByte_ALL(uint8_t *pData, uint32_t Len)
{
    lgSpiWrite(SPI_Handle_M,(char*)pData, Len);
    lgSpiWrite(SPI_Handle_S,(char*)pData, Len);
}

/******************************************************************************
function:	Initialization pin
parameter:
Info:
******************************************************************************/
static void DEV_GPIOConfig(void)
{
    DEV_GPIO_Mode(EPD_DC_PIN, 1);

    DEV_GPIO_Mode(EPD_RST_PIN, 1);
    DEV_GPIO_Mode(EPD_BUSY_PIN, 0);
    DEV_GPIO_Mode(EPD_PWR_PIN, 1);

    DEV_Digital_Write(EPD_DC_PIN, 0);

    DEV_Digital_Write(EPD_RST_PIN, 0);
    // DEV_Digital_Write(EPD_BUSY_PIN, 0);
    DEV_Digital_Write(EPD_PWR_PIN, 1);	
}

/******************************************************************************
function:	Module Initialize, the BCM2835 library and initialize the pins, SPI protocol
parameter:
Info:
******************************************************************************/
UBYTE DEV_ModuleInit(void)
{
    char buffer[NUM_MAXBUF];
    FILE *fp;

    fp = popen("cat /proc/cpuinfo | grep 'Raspberry Pi 5'", "r");
    if (fp == NULL) {
        printf("It is not possible to determine the model of the Raspberry PI\n");
        return -1;
    }

    if(fgets(buffer, sizeof(buffer), fp) != NULL)
    {
        GPIO_Handle = lgGpiochipOpen(4);
        if (GPIO_Handle < 0)
        {
            printf( "gpiochip4 Export Failed\n");
            return -1;
        }
    }
    else
    {
        GPIO_Handle = lgGpiochipOpen(0);
        if (GPIO_Handle < 0)
        {
            printf( "gpiochip0 Export Failed\n");
            return -1;
        }
    }
    SPI_Handle_M = lgSpiOpen(0, 0, 10000000, 0);
    SPI_Handle_S = lgSpiOpen(0, 1, 10000000, 0);	
	DEV_GPIOConfig();
    return 0;
}

/******************************************************************************
function:	Microsecond delay
parameter:
Info:
******************************************************************************/
void DEV_Delay_us(UWORD xus)
{
    UWORD i;
    while(xus) {
        for(i = 0; i < 10; i++);
        xus--;
    }
}

/**
 * delay x ms
**/
void DEV_Delay_ms(UDOUBLE xms)
{
    lguSleep(xms/1000.0);
}


/******************************************************************************
function:	Module exits, closes SPI and BCM2835 library
parameter:
Info:
******************************************************************************/
void DEV_ModuleExit(void)
{


    DEV_Digital_Write(EPD_DC_PIN, 0);

    DEV_Digital_Write(EPD_RST_PIN, 0);
    // DEV_Digital_Write(EPD_BUSY_PIN, 0);
    DEV_Digital_Write(EPD_PWR_PIN, 0);	

    lgSpiClose(SPI_Handle_S);
    lgSpiClose(SPI_Handle_M);
    lgGpiochipClose(GPIO_Handle);

}
