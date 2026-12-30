/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       Canvas2DDisplay.h
* 
* @class      CANVAS2DDISPLAY
* @brief      Canvas 2D Display example class
* @ingroup    EXAMPLES
* 
* @copyright  EndoraSoft. All rights reserved.
* 
* @cond
* Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated
* documentation files(the "Software"), to deal in the Software without restriction, including without limitation
* the rights to use, copy, modify, merge, publish, distribute, sublicense, and/ or sell copies of the Software,
* and to permit persons to whom the Software is furnished to do so, subject to the following conditions:
* 
* The above copyright notice and this permission notice shall be included in all copies or substantial portions of
* the Software.
* 
* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO
* THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.IN NO EVENT SHALL THE
* AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
* SOFTWARE.
* @endcond
* 
* --------------------------------------------------------------------------------------------------------------------*/

#pragma once

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XBuffer.h"
#include "APPFlowBase.h"
#include "DIOGPIO.h"

#ifdef HW_ESP32
#include "GEN_ESP32_Board.h"
#endif



/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define APPLICATION_VERSION                       0
#define APPLICATION_SUBVERSION                    1
#define APPLICATION_SUBVERSIONERR                 0

#define APPLICATION_NAMEAPP                       NL("Canvas 2D Display")
#define APPLICATION_NAMEFILE                      NL("canvas2ddisplay")

#define APPLICATION_OWNER                         NL("EndoraSoft")

#define APPLICATION_YEAROFCREATION                2022



enum CANVAS2DDISPLAY_GPIOENTRYID
{
  CANVAS2DDISPLAY_GPIOENTRYID_RESET               = DIOGPIO_ID_NOTDEFINED + 1 ,
  CANVAS2DDISPLAY_GPIOENTRYID_DC                                              ,
  CANVAS2DDISPLAY_GPIOENTRYID_BACKLIGHT                                       ,
  CANVAS2DDISPLAY_GPIOENTRYID_BUSY
};

enum CANVAS2DDISPLAY_SPIDISPLAY
{
  CANVAS2DDISPLAY_SPIDISPLAY_ST7789               = 0 ,
  CANVAS2DDISPLAY_SPIDISPLAY_ILI9341                  ,
  CANVAS2DDISPLAY_SPIDISPLAY_SSD1306                  ,
  CANVAS2DDISPLAY_SPIDISPLAY_SSD1331                  ,
  CANVAS2DDISPLAY_SPIDISPLAY_PCF8833                  ,
  CANVAS2DDISPLAY_SPIDISPLAY_SSD1681
};

#define CANVAS2DDISPLAY_SPIDISPLAY_DEFAULT        CANVAS2DDISPLAY_SPIDISPLAY_ST7789

#define CANVAS2DDISPLAY_I2C_PORT                  1
#define CANVAS2DDISPLAY_SPI_PORT                  1
#define CANVAS2DDISPLAY_SPI_CHIPSELECT            0
#define CANVAS2DDISPLAY_TIMEOUT                   3

#define CANVAS2DDISPLAY_SSD1306_WIDTH             128
#define CANVAS2DDISPLAY_SSD1306_HEIGHT            64



#ifdef HW_INTEL

  #define SCREEN_GRP_RESET              DIOGPIO_PINSGROUP_A
  #define SCREEN_PIN_RESET              0

  #define SCREEN_GRP_DC                 DIOGPIO_PINSGROUP_A
  #define SCREEN_PIN_DC                 1

  #define SCREEN_GRP_SPI_CS             DIOGPIO_PINSGROUP_A
  #define SCREEN_PIN_SPI_CS             5

  #define SCREEN_GRP_SPI_MOSI           DIOGPIO_PINSGROUP_A
  #define SCREEN_PIN_SPI_MOSI           2

  #define SCREEN_GRP_SPI_MISO           DIOGPIO_PINSGROUP_A
  #define SCREEN_PIN_SPI_MISO           3

  #define SCREEN_GRP_SPI_CLK            DIOGPIO_PINSGROUP_A
  #define SCREEN_PIN_SPI_CLK            4

#endif



#ifdef HW_RASPBERRYPI

  #define SCREEN_GRP_RESET              DIOGPIO_PINSGROUP_NONE
  #define SCREEN_PIN_RESET              31

  #define SCREEN_GRP_DC                 DIOGPIO_PINSGROUP_NONE
  #define SCREEN_PIN_DC                 29

#endif

#ifdef HW_STM32

  // STM32 GPIO entries take the pin mask.
  #ifdef STM32F072xB

    #define SCREEN_GRP_RESET            DIOGPIO_PINSGROUP_B
    #define SCREEN_PIN_RESET            (1 << 9)

    #define SCREEN_GRP_DC               DIOGPIO_PINSGROUP_A
    #define SCREEN_PIN_DC               (1 << 8)

  #else

    #define SCREEN_GRP_RESET            DIOGPIO_PINSGROUP_A
    #define SCREEN_PIN_RESET            (1 << 0)

    #define SCREEN_GRP_DC               DIOGPIO_PINSGROUP_A
    #define SCREEN_PIN_DC               (1 << 2)

    #define SCREEN_GRP_BACKLIGHT        DIOGPIO_PINSGROUP_A
    #define SCREEN_PIN_BACKLIGHT        (1 << 3)

  #endif

#endif

#ifdef HW_ESP32

  // DIOESP32STREAMSPI drives the display chip select (CANVAS2DDISPLAY_SPI_CHIPSELECT).
  #define SCREEN_GRP_RESET              DIOGPIO_PINSGROUP_NONE
  #define SCREEN_PIN_RESET              GEN_ESP32_BOARD_PIN_DISPLAY_RST

  #define SCREEN_GRP_DC                 DIOGPIO_PINSGROUP_NONE
  #define SCREEN_PIN_DC                 GEN_ESP32_BOARD_PIN_DISPLAY_DC

  #if (GEN_ESP32_BOARD_PIN_DISPLAY_BL >= 0)
  #define SCREEN_GRP_BACKLIGHT          DIOGPIO_PINSGROUP_NONE
  #define SCREEN_PIN_BACKLIGHT          GEN_ESP32_BOARD_PIN_DISPLAY_BL
  #endif

  #if (GEN_ESP32_BOARD_PIN_DISPLAY_BUSY >= 0)
  #define SCREEN_GRP_BUSY               DIOGPIO_PINSGROUP_NONE
  #define SCREEN_PIN_BUSY               GEN_ESP32_BOARD_PIN_DISPLAY_BUSY
  #endif

#endif



/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIODISPLAYDEVICE;
class MAIN;

class CANVAS2DDISPLAY : public APPFLOWBASE
{
  public:
                        CANVAS2DDISPLAY                     ();
    virtual            ~CANVAS2DDISPLAY                     ();

    bool                AppProc_Ini                         ();
    bool                AppProc_FirstUpdate                 ();
    bool                AppProc_Update                      ();
    bool                AppProc_End                         ();

    bool                Test_DIOStreamI2C                   ();
    bool                Test_DIOStreamSPI                   (CANVAS2DDISPLAY_SPIDISPLAY display = CANVAS2DDISPLAY_SPIDISPLAY_DEFAULT);

  private:

    bool                CreateGPIOEntries                   ();
    bool                BindGPIOEntries                     (DIODISPLAYDEVICE* display);

    void                Clean                               ();
};




/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/


