/*****************************************************************************
* | File      	:	EPD_12in48.h
* | Author      :   Waveshare team
* | Function    :   Electronic paper driver
* | Info        :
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
#ifndef _EPD_8IN14E_H_
#define _EPD_8IN14E_H_

#include "DEV_Config.h"

// M/S 控制区域 512*576
#define EPD_8IN14E_WIDTH        1024
#define EPD_8IN14E_HEIGHT       576    


#define EPD_8IN14E_BLACK        0x0
#define EPD_8IN14E_WHITE        0x1
#define EPD_8IN14E_YELLOW       0x2
#define EPD_8IN14E_RED          0x3
#define EPD_8IN14E_ORANGE       0x4
#define EPD_8IN14E_BLUE         0x5
#define EPD_8IN14E_GREEN        0x6


void EPD_8IN14E_Init(void);
void EPD_8IN14E_Clear(UBYTE color);
void EPD_8IN14E_Show7Block(void);
void EPD_8IN14E_Display(const UBYTE *Image);
void EPD_8IN14E_DisplayPart(const UBYTE *Image, UWORD xstart, UWORD ystart, UWORD image_width, UWORD image_heigh);
void EPD_8IN14E_Sleep(void);

#endif