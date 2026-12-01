/*****************************************************************************
* | File        :   EPD_12in48.c
* | Author      :   Waveshare team
* | Function    :   Electronic paper driver
* | Info     :
*----------------
* | This version:   V1.0
* | Date     :   2018-11-29
* | Info     :
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documnetation files(the "Software"), to deal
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
#include "EPD_8in14e.h"
#include "Debug.h"
#include "time.h"

/******************************************************************************
function :	Software reset
parameter:
******************************************************************************/
static void EPD_8IN14E_Reset(void)
{
    DEV_Digital_Write(EPD_RST_PIN, 0);
    DEV_Delay_ms(30);
    DEV_Digital_Write(EPD_RST_PIN, 1);
    DEV_Delay_ms(30);
    DEV_Digital_Write(EPD_RST_PIN, 0);
    DEV_Delay_ms(30);
    DEV_Digital_Write(EPD_RST_PIN, 1);
    DEV_Delay_ms(10);
}

/******************************************************************************
function :	send command
parameter:
     Reg : Command register
******************************************************************************/
static void EPD_8IN14E_SendCommand_M(UBYTE Reg)
{
    DEV_Digital_Write(EPD_DC_PIN, 0);
    DEV_SPI_WriteByte_M(Reg);
}

static void EPD_8IN14E_SendCommand_S(UBYTE Reg)
{
    DEV_Digital_Write(EPD_DC_PIN, 0);
    DEV_SPI_WriteByte_S(Reg);
}

static void EPD_8IN14E_SendCommand_ALL(UBYTE Reg)
{
    DEV_Digital_Write(EPD_DC_PIN, 0);
    DEV_SPI_WriteByte_ALL(Reg);
}
/******************************************************************************
function :	send data
parameter:
    Data : Write data
******************************************************************************/
static void EPD_8IN14E_SendData_M(UBYTE Data)
{
    DEV_Digital_Write(EPD_DC_PIN, 1);
    DEV_SPI_WriteByte_M(Data);
}

static void EPD_8IN14E_SendData_S(UBYTE Data)
{
    DEV_Digital_Write(EPD_DC_PIN, 1);
    DEV_SPI_WriteByte_S(Data);
}

static void EPD_8IN14E_SendData_ALL(UBYTE Data)
{
    DEV_Digital_Write(EPD_DC_PIN, 1);
    DEV_SPI_WriteByte_ALL(Data);
}

static void EPD_8IN14E_SendData2_M(UBYTE *buf, uint32_t Len)
{
    DEV_Digital_Write(EPD_DC_PIN, 1);
    DEV_SPI_Write_nByte_M(buf,Len);
}

static void EPD_8IN14E_SendData2_S(UBYTE *buf, uint32_t Len)
{
    DEV_Digital_Write(EPD_DC_PIN, 1);
    DEV_SPI_Write_nByte_S(buf,Len);
}

static void EPD_8IN14E_SendData2_ALL(UBYTE *buf, uint32_t Len)
{
    DEV_Digital_Write(EPD_DC_PIN, 1);
    DEV_SPI_Write_nByte_ALL(buf,Len);
}

/******************************************************************************
function :	Wait until the busy_pin goes LOW
parameter:
******************************************************************************/
static void EPD_8IN14E_ReadBusyH(void)
{
    Debug("e-Paper busy\r\n");
	while(!DEV_Digital_Read(EPD_BUSY_PIN)) {      //LOW: busy, HIGH: idle
        DEV_Delay_ms(10);
    }
	DEV_Delay_ms(20);
    Debug("e-Paper busy release\r\n");
}


/******************************************************************************
function :  Turn On Display
parameter:
******************************************************************************/
static void EPD_8IN14E_TurnOnDisplay(void)
{
    printf("Write PON \r\n");
    EPD_8IN14E_SendCommand_ALL(0x04); // POWER_ON
    EPD_8IN14E_ReadBusyH();
    DEV_Delay_ms(10);//At least 10ms

    EPD_8IN14E_SendCommand_ALL(0x06);  // BTST2
    EPD_8IN14E_SendData_ALL(0x6F);
    EPD_8IN14E_SendData_ALL(0x1F);
    EPD_8IN14E_SendData_ALL(0x16);
    EPD_8IN14E_SendData_ALL(0x25);

    printf("Write DRF \r\n");
    DEV_Delay_ms(50);

    EPD_8IN14E_SendCommand_ALL(0x12); // DISPLAY_REFRESH
    EPD_8IN14E_SendData_ALL(0x00);
    EPD_8IN14E_ReadBusyH();

    DEV_Delay_ms(10);//At least 10ms

    printf("Write POF \r\n");
    EPD_8IN14E_SendCommand_ALL(0x02); // POWER_OFF
    EPD_8IN14E_SendData_ALL(0X00);
    EPD_8IN14E_ReadBusyH();
    DEV_Delay_ms(10);//At least 10ms

    printf("Display Done!! \r\n");
}

/******************************************************************************
function :	Initialize the e-Paper register
parameter:
******************************************************************************/
void EPD_8IN14E_Init(void)
{
	EPD_8IN14E_Reset();
    EPD_8IN14E_ReadBusyH();

    EPD_8IN14E_SendCommand_ALL(0xAA);
    EPD_8IN14E_SendData_ALL(0x49);
    EPD_8IN14E_SendData_ALL(0x55);
    EPD_8IN14E_SendData_ALL(0x20);
    EPD_8IN14E_SendData_ALL(0x08);
    EPD_8IN14E_SendData_ALL(0x09);
    EPD_8IN14E_SendData_ALL(0x18);
    
    EPD_8IN14E_SendCommand_ALL(0x01);    // PWR
    EPD_8IN14E_SendData_ALL(0x3F);
    
    //Must wait BUSY_N of master then add 10ms DEV_Delay_ms
    EPD_8IN14E_SendCommand_ALL(0x00);   // PSR
    EPD_8IN14E_SendData_ALL(0x5F);
    EPD_8IN14E_SendData_ALL(0x69);
    EPD_8IN14E_ReadBusyH();
    DEV_Delay_ms(10);//At least 10ms
    
    EPD_8IN14E_SendCommand_ALL(0x05);
    EPD_8IN14E_SendData_ALL(0x40);
    EPD_8IN14E_SendData_ALL(0x1F);
    EPD_8IN14E_SendData_ALL(0x1F);
    EPD_8IN14E_SendData_ALL(0x2C);
    
    EPD_8IN14E_SendCommand_ALL(0x08);
    EPD_8IN14E_SendData_ALL(0x6F);
    EPD_8IN14E_SendData_ALL(0x1F);
    EPD_8IN14E_SendData_ALL(0x1F);
    EPD_8IN14E_SendData_ALL(0x22);

    
    //20211212
    //First setting
    EPD_8IN14E_SendCommand_ALL(0x06);  // BTST2
    EPD_8IN14E_SendData_ALL(0x6F);
    EPD_8IN14E_SendData_ALL(0x1F);
    EPD_8IN14E_SendData_ALL(0x16);
    EPD_8IN14E_SendData_ALL(0x16);
    
    EPD_8IN14E_SendCommand_ALL(0x03);  // POFS
    EPD_8IN14E_SendData_ALL(0x00);
    EPD_8IN14E_SendData_ALL(0x54);
    EPD_8IN14E_SendData_ALL(0x00);
    EPD_8IN14E_SendData_ALL(0x44);
    
    EPD_8IN14E_SendCommand_ALL(0x60);  // TCON
    EPD_8IN14E_SendData_ALL(0x02);
    EPD_8IN14E_SendData_ALL(0x00);
    //Please notice that 50th byte is new definition for version 2 IC
    EPD_8IN14E_SendCommand_ALL(0x30);  // PLL
    EPD_8IN14E_SendData_ALL(0x08);
    

    //Must wait BUSY_N of master then add 10ms DEV_Delay_ms
    EPD_8IN14E_SendCommand_ALL(0x61);  // TRES
    EPD_8IN14E_SendData_ALL(0x02);
    EPD_8IN14E_SendData_ALL(0x00);
    EPD_8IN14E_SendData_ALL(0x02);
    EPD_8IN14E_SendData_ALL(0x40);
    EPD_8IN14E_ReadBusyH();
    DEV_Delay_ms(10);//At least 10ms
    
    EPD_8IN14E_SendCommand_ALL(0x50);  // CDI
    EPD_8IN14E_SendData_ALL(0x3F);
    
    
    EPD_8IN14E_SendCommand_ALL(0xE3);  // PWS
    EPD_8IN14E_SendData_ALL(0x2F);
    
    
    EPD_8IN14E_SendCommand_ALL(0x84);  // T_VDCS
    EPD_8IN14E_SendData_ALL(0x01);
    
    EPD_8IN14E_SendCommand_ALL(0xE0);
    EPD_8IN14E_SendData_ALL(0x01);

    // EPD_8IN14E_SendCommand_ALL(0xE6);
    // EPD_8IN14E_SendData_ALL(0x10);
}

/******************************************************************************
function :  Clear screen
parameter:
******************************************************************************/
void EPD_8IN14E_Clear(UBYTE color)
{
    UWORD Width, Height;
    UBYTE Color;
    Width = (EPD_8IN14E_WIDTH % 2 == 0)? (EPD_8IN14E_WIDTH / 2 ): (EPD_8IN14E_WIDTH / 2 + 1);
    Height = EPD_8IN14E_HEIGHT;
    Color = (color<<4)|color;

    UBYTE buf[EPD_8IN14E_WIDTH/2];

    for (UWORD j = 0; j < EPD_8IN14E_WIDTH/2; j++) {
        buf[j] = Color;
    }

    EPD_8IN14E_SendCommand_M(0x10);
    for (UWORD j = 0; j < Height/2; j++) {
        EPD_8IN14E_SendData2_M(buf,EPD_8IN14E_WIDTH/2);
    }

    EPD_8IN14E_SendCommand_S(0x10);
    for (UWORD j = 0; j < Height/2; j++) {
        EPD_8IN14E_SendData2_S(buf,EPD_8IN14E_WIDTH/2);
    }

    // EPD_8IN14E_SendCommand_M(0x10);
    // for (UWORD j = 0; j < Height; j++) {
    //     for (UWORD i = 0; i < Width/2; i++) {
    //         EPD_8IN14E_SendData_M(Color);
    //     }
    // }

    // EPD_8IN14E_SendCommand_S(0x10);
    // for (UWORD j = 0; j < Height; j++) {
    //     for (UWORD i = 0; i < Width/2; i++) {
    //         EPD_8IN14E_SendData_S(Color);
    //     }
    // }

    EPD_8IN14E_TurnOnDisplay();
}

void EPD_8IN14E_DisplayPart(const UBYTE *Image, UWORD xstart, UWORD ystart, UWORD image_width, UWORD image_heigh)
{
    UDOUBLE Width, Width1, Height;
    Width = (EPD_8IN14E_WIDTH % 2 == 0)? (EPD_8IN14E_WIDTH / 2 ): (EPD_8IN14E_WIDTH / 2 + 1);
    Width1 = (Width % 2 == 0)? (Width / 2 ): (Width / 2 + 1);
    Height = EPD_8IN14E_HEIGHT;
    
    UWORD Xend = ((xstart + image_width)%2 == 0)?((xstart + image_width) / 2 - 1): ((xstart + image_width) / 2 );
    UWORD Yend = ystart + image_heigh-1;
    xstart = xstart / 2;
    
    if(xstart > 300 )
    {
        Xend = Xend - 300;
        xstart = xstart - 300;
        DEV_Digital_Write(EPD_CS_M_PIN, 0);
        EPD_8IN14E_SendCommand_M(0x10);
        for (UDOUBLE i = 0; i < Height; i++) {
            for (UDOUBLE j = 0; j < Width1; j++) {
                EPD_8IN14E_SendData_M(0x11);
            }
        }
        
        DEV_Digital_Write(EPD_CS_S_PIN, 0);
        EPD_8IN14E_SendCommand_S(0x10);
        for (UDOUBLE i = 0; i < Height; i++) {
            for (UDOUBLE j = 0; j < Width1; j++) {
                if((i<Yend) && (i>=ystart) && (j<Xend) && (j>=xstart)) {
                    EPD_8IN14E_SendData_S(Image[(j-xstart) + (image_width/2*(i-ystart))]);
                }
                else
                    EPD_8IN14E_SendData_S(0x11);
            }
        }
    }
    else if(Xend < 300 )
    {
        DEV_Digital_Write(EPD_CS_M_PIN, 0);
        EPD_8IN14E_SendCommand_M(0x10);
        for (UDOUBLE i = 0; i < Height; i++) {
            for (UDOUBLE j = 0; j < Width1; j++) {
                if((i<Yend) && (i>=ystart) && (j<Xend) && (j>=xstart)) {
                    EPD_8IN14E_SendData_M(Image[(j-xstart) + (image_width/2*(i-ystart))]);
                }
                else
                    EPD_8IN14E_SendData_M(0x11);
            }
        }
        
        
        DEV_Digital_Write(EPD_CS_S_PIN, 0);
        EPD_8IN14E_SendCommand_S(0x10);
        for (UDOUBLE i = 0; i < Height; i++) {
            for (UDOUBLE j = 0; j < Width1; j++) {
                EPD_8IN14E_SendData_S(0x11);
            }
        }
    }
    else
    {
        DEV_Digital_Write(EPD_CS_M_PIN, 0);
        EPD_8IN14E_SendCommand_M(0x10);
        for (UDOUBLE i = 0; i < Height; i++) {
            for (UDOUBLE j = 0; j < Width1; j++) {
                if((i<Yend) && (i>=ystart) && (j>=xstart)) {
                    EPD_8IN14E_SendData_M(Image[(j-xstart) + (image_width/2*(i-ystart))]);
                }
                else
                    EPD_8IN14E_SendData_M(0x11);
            }
        }
        
        
        DEV_Digital_Write(EPD_CS_S_PIN, 0);
        EPD_8IN14E_SendCommand_S(0x10);
        for (UDOUBLE i = 0; i < Height; i++) {
            for (UDOUBLE j = 0; j < Width1; j++) {
                if((i<Yend) && (i>=ystart) && (j<Xend-300)) {
                    EPD_8IN14E_SendData_S(Image[(j+300-xstart) + (image_width/2*(i-ystart))]);
                }
                else
                    EPD_8IN14E_SendData_S(0x11);
            }
        }
    }

    EPD_8IN14E_TurnOnDisplay();
}



/******************************************************************************
function :	Sends the image buffer in RAM to e-Paper and displays
parameter:
******************************************************************************/
void EPD_8IN14E_Display(const UBYTE *Image)
{
    UWORD Width, Height;
    UBYTE Color;
    Width = (EPD_8IN14E_WIDTH % 2 == 0)? (EPD_8IN14E_WIDTH / 2 ): (EPD_8IN14E_WIDTH / 2 + 1);
    Height = EPD_8IN14E_HEIGHT;

    // EPD_8IN14E_SendCommand_M(0x10);
    // for (UWORD j = 0; j < Height; j++) {
    //     EPD_8IN14E_SendData2_M(buf,EPD_8IN14E_WIDTH/2);
    // }

    // EPD_8IN14E_SendCommand_S(0x10);
    // for (UWORD j = 0; j < Height; j++) {
    //     EPD_8IN14E_SendData2_S(buf,EPD_8IN14E_WIDTH/2);
    // }

    EPD_8IN14E_SendCommand_M(0x10);
    for (UWORD j = 0; j < Height; j++) {
        for (UWORD i = 0; i < Width/2; i++) {
            EPD_8IN14E_SendData_M(Image[j*Width + i]);
        }
    }

    EPD_8IN14E_SendCommand_S(0x10);
    for (UWORD j = 0; j < Height; j++) {
        for (UWORD i = 0; i < Width/2; i++) {
            EPD_8IN14E_SendData_S(Image[j*Width + i + Width/2]);
        }
    }

    EPD_8IN14E_TurnOnDisplay();
}

/******************************************************************************
function :  Enter sleep mode
parameter:
******************************************************************************/
void EPD_8IN14E_Sleep(void)
{
    EPD_8IN14E_SendCommand_ALL(0x07); // DEEP_SLEEP
    EPD_8IN14E_SendData_ALL(0XA5);
}





