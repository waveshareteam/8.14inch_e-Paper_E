#include "test.h"
#include "EPD_8in14e.h"
#include "ImageData.h"

int EPD_8in14e_test(void)
{
    printf("8.14inch e-Paper E demo\r\n");
    DEV_ModuleInit();

    EPD_8IN14E_Init();
    EPD_8IN14E_Clear(EPD_8IN14E_WHITE);

    //Create a new image cache
    UBYTE *BlackImage;
    /* you have to edit the startup_stm32fxxx.s file and set a big enough heap size */
    UDOUBLE Imagesize = ((EPD_8IN14E_WIDTH % 2 == 0)? (EPD_8IN14E_WIDTH / 2 ): (EPD_8IN14E_WIDTH / 2 + 1)) * EPD_8IN14E_HEIGHT;
    if((BlackImage = (UBYTE *)malloc(Imagesize)) == NULL) {
        printf("Failed to apply for black memory...\r\n");
        return -1;
    }
    printf("Paint_NewImage\r\n");
    Paint_NewImage(BlackImage, EPD_8IN14E_WIDTH, EPD_8IN14E_HEIGHT, 0, WHITE);
    Paint_SetScale(6);

#if 1   // show bmp
    // printf("show bmp------------------------\r\n");
    // Paint_Clear(WHITE);   
    // GUI_ReadBmp("./pic/8in14.bmp", 0, 0);
    // EPD_8IN14E_Display(BlackImage);
    // DEV_Delay_ms(2000);

    EPD_8IN14E_Display(Image6color);
    DEV_Delay_ms(2000);
#endif

#if 1 // Drawing on the image
    Paint_NewImage(BlackImage, EPD_8IN14E_WIDTH, EPD_8IN14E_HEIGHT/4, 0, WHITE);
    Paint_SetScale(6);
    printf("Drawing\r\n");
    //1.Select Image
    EPD_8IN14E_Init();
    Paint_SelectImage(BlackImage);
    Paint_Clear(EPD_8IN14E_WHITE);
	
    Paint_DrawPoint(10, 55, EPD_8IN14E_RED, DOT_PIXEL_1X1, DOT_STYLE_DFT);
    Paint_DrawPoint(10, 65, EPD_8IN14E_BLUE, DOT_PIXEL_2X2, DOT_STYLE_DFT);
    Paint_DrawPoint(10, 75, EPD_8IN14E_GREEN, DOT_PIXEL_3X3, DOT_STYLE_DFT);
    Paint_DrawLine(20, 45, 70, 95, EPD_8IN14E_YELLOW, DOT_PIXEL_1X1, LINE_STYLE_SOLID);
    Paint_DrawLine(70, 45, 20, 95, EPD_8IN14E_YELLOW, DOT_PIXEL_1X1, LINE_STYLE_SOLID);
    Paint_DrawRectangle(20, 45, 70, 95, EPD_8IN14E_BLACK, DOT_PIXEL_1X1, DRAW_FILL_EMPTY);
    Paint_DrawRectangle(80, 45, 130, 95, EPD_8IN14E_BLACK, DOT_PIXEL_1X1, DRAW_FILL_FULL);
    Paint_DrawCircle(45, 70, 20, EPD_8IN14E_BLACK, DOT_PIXEL_1X1, DRAW_FILL_EMPTY);
    Paint_DrawCircle(105, 70, 20, EPD_8IN14E_WHITE, DOT_PIXEL_1X1, DRAW_FILL_FULL);
    Paint_DrawLine(85, 70, 125, 70, EPD_8IN14E_YELLOW, DOT_PIXEL_1X1, LINE_STYLE_DOTTED);
    Paint_DrawLine(105, 50, 105, 90, EPD_8IN14E_YELLOW, DOT_PIXEL_1X1, LINE_STYLE_DOTTED);
    Paint_DrawString_CN(300, 120, "ÄãºÃabc", &Font12CN, EPD_8IN14E_BLACK, EPD_8IN14E_WHITE);
    Paint_DrawString_CN(10, 100, "Î¢Ñ©µç×Ó", &Font24CN, EPD_8IN14E_WHITE, EPD_8IN14E_BLACK);
    Paint_DrawNum(10, 5, 123456789, &Font12, EPD_8IN14E_BLACK, EPD_8IN14E_WHITE);
    Paint_DrawNum(10, 22, 987654321, &Font16, EPD_8IN14E_WHITE, EPD_8IN14E_BLACK);
    Paint_DrawString_EN(145, 10, "Waveshare", &Font16, EPD_8IN14E_BLACK, EPD_8IN14E_WHITE);
    Paint_DrawString_EN(145, 30, "Waveshare", &Font16, EPD_8IN14E_GREEN, EPD_8IN14E_WHITE);
    Paint_DrawString_EN(145, 50, "Waveshare", &Font16, EPD_8IN14E_BLUE, EPD_8IN14E_WHITE);
    Paint_DrawString_EN(145, 70, "Waveshare", &Font16, EPD_8IN14E_RED, EPD_8IN14E_WHITE);
    Paint_DrawString_EN(145, 90, "Waveshare", &Font16, EPD_8IN14E_YELLOW, EPD_8IN14E_WHITE);
    Paint_DrawString_EN(145, 110, "Waveshare", &Font16, EPD_8IN14E_ORANGE, EPD_8IN14E_WHITE);
    
    EPD_8IN14E_Display_part(BlackImage);
    DEV_Delay_ms(3000);
#endif
    printf("Clear...\r\n");
    EPD_8IN14E_Init();
    EPD_8IN14E_Clear(EPD_8IN14E_WHITE);

    printf("Goto Sleep...\r\n");
    EPD_8IN14E_Sleep();
    free(BlackImage);
    BlackImage = NULL;
    DEV_Delay_ms(2000);

    // close 5V
    printf("close 5V, Module enters 0 power consumption ...\r\n");
    DEV_ModuleExit();

    return 0;
}

