/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       Canvas2DDisplay.cpp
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

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"



/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "Canvas2DDisplay.h"

#include <stdio.h>
#include <string.h>

#include "VersionFrameWork.h"

#include "XFactory.h"
#include "XSleep.h"
#include "XTimer.h"
#include "XTrace.h"

#include "DIOFactory.h"
#include "DIOGPIO.h"
#include "DIODisplayDevice.h"

#ifdef DIO_STREAMI2C_OLEDDISPLAY_SSD1306_ACTIVE
#include "DIOI2COLEDDisplaySSD1306.h"
#endif

#ifdef DIO_STREAMSPI_TFTDISPLAY_ST7789_ACTIVE
#include "DIOSPITFTDisplayST7789.h"
#endif

#ifdef DIO_STREAMSPI_TFTDISPLAY_ILI9341_ACTIVE
#include "DIOSPITFTDisplayILI9341.h"
#endif

#ifdef DIO_STREAMSPI_OLEDDISPLAY_SSD1306_ACTIVE
#include "DIOSPIOLEDDisplaySSD1306.h"
#endif

#ifdef DIO_STREAMSPI_OLEDDISPLAY_SSD1331_ACTIVE
#include "DIOSPIOLEDDisplaySSD1331.h"
#endif

#ifdef DIO_STREAMSPI_LCDDISPLAY_PCF8833_ACTIVE
#include "DIOSPILCDDisplayPCF8833.h"
#endif

#ifdef DIO_STREAMSPI_EPAPERDISPLAY_SSD1681_ACTIVE
#include "DIOSPIEPAPERDisplaySSD1681.h"
#endif



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

APPLICATIONCREATEINSTANCE(CANVAS2DDISPLAY, uart_usb)



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         CANVAS2DDISPLAY::CANVAS2DDISPLAY()
* @brief      Constructor.
* @ingroup    EXAMPLES
*
* @return     Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
CANVAS2DDISPLAY::CANVAS2DDISPLAY()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         CANVAS2DDISPLAY::~CANVAS2DDISPLAY()
* @brief      Destructor.
* @note       VIRTUAL
* @ingroup    EXAMPLES
*
* @return     Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
CANVAS2DDISPLAY::~CANVAS2DDISPLAY()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool CANVAS2DDISPLAY::AppProc_Ini()
* @brief      Initializes the application process.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool CANVAS2DDISPLAY::AppProc_Ini()
{
  XSTRING string;

  GEN_SET_VERSION(APPLICATION_NAMEAPP, APPLICATION_NAMEFILE, APPLICATION_VERSION, APPLICATION_SUBVERSION, APPLICATION_SUBVERSIONERR, APPLICATION_OWNER, APPLICATION_YEAROFCREATION)

  string = APPLICATION_NAMEAPP;
  XTRACE_SETAPPLICATIONNAME(string);
  XTRACE_SETAPPLICATIONVERSION(APPLICATION_VERSION, APPLICATION_SUBVERSION, APPLICATION_SUBVERSIONERR);

  #ifdef MICROCONTROLLER
    XTRACE_SETTARGET(0, XTRACE_TYPE_SPECIAL , XTRACE_DEFAULT_SPECIALAIM);
  #else
    XTRACE_SETTARGET(0, XTRACE_TYPE_NET, GEN_XTRACE_NET_DEFAULT_01);
  #endif

  XTRACE_PRINTCOLOR(1, NL("Start Application"));

  CreateGPIOEntries();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool CANVAS2DDISPLAY::AppProc_FirstUpdate()
* @brief      Executes the first application update.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool CANVAS2DDISPLAY::AppProc_FirstUpdate()
{
  Test_DIOStreamI2C();
  Test_DIOStreamSPI();

  #ifndef MICROCONTROLLER
  SetExitType(APPFLOWBASE_EXITTYPE_BY_APPLICATION);
  #endif

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool CANVAS2DDISPLAY::AppProc_Update()
* @brief      Executes the application update cycle.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool CANVAS2DDISPLAY::AppProc_Update()
{
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool CANVAS2DDISPLAY::AppProc_End()
* @brief      Ends the application process.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool CANVAS2DDISPLAY::AppProc_End()
{

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool CANVAS2DDISPLAY::Test_DIOStreamI2C()
* @brief      Runs the I2C display test.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool CANVAS2DDISPLAY::Test_DIOStreamI2C()
{
  bool status = false;

  #ifdef DIO_STREAMI2C_OLEDDISPLAY_SSD1306_ACTIVE
  DIOI2COLEDDISPLAYSSD1306* screen = GEN_NEW DIOI2COLEDDISPLAYSSD1306(CANVAS2DDISPLAY_SSD1306_WIDTH, CANVAS2DDISPLAY_SSD1306_HEIGHT);
  if(!screen) return false;

  status = screen->Ini(CANVAS2DDISPLAY_I2C_PORT, DIOI2COLEDDISPLAYSSD1306_ADDR, CANVAS2DDISPLAY_TIMEOUT);
  XTRACE_PRINTCOLOR(status?XTRACE_COLOR_GREEN:XTRACE_COLOR_RED, NL("[SSD1306 I2C] Ini : %s"), status?NL("Ok!"):NL("Error!"));

  if(status)
    {
      XBYTE* buffer = GEN_NEW XBYTE[screen->GetSizeBuffer()];
      if(buffer)
        {
          memset(buffer, 0x00, screen->GetSizeBuffer());

          status = screen->Update(buffer);

          for(int x=0; x<screen->GetWidth(); x++)
            {
              screen->PutPixel(x, 0, true);
              screen->PutPixel(x, screen->GetHeight() - 1, true);
            }

          for(int y=0; y<screen->GetHeight(); y++)
            {
              screen->PutPixel(0, y, true);
              screen->PutPixel(screen->GetWidth() - 1, y, true);
              screen->PutPixel(y, y, true);
            }

          XTIMER* timer = GEN_XFACTORY.CreateTimer();
          if(timer) timer->Reset();

          status = screen->Update(buffer);

          XTRACE_PRINTCOLOR(status?XTRACE_COLOR_GREEN:XTRACE_COLOR_RED, NL("[SSD1306 I2C] Update %d bytes in %d ms : %s"), (int)screen->GetSizeBuffer(), timer?(int)timer->GetMeasureMilliSeconds():0, status?NL("Ok!"):NL("Error!"));

          if(timer) GEN_XFACTORY.DeleteTimer(timer);

          GEN_XSLEEP.Seconds(2);

          screen->End();

          GEN_DELETE_ARRAY buffer;

        } else status = false;
    }

  screen->End();

  GEN_DELETE screen;
  #endif

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool CANVAS2DDISPLAY::Test_DIOStreamSPI(CANVAS2DDISPLAY_SPIDISPLAY display)
* @brief      Runs the SPI display test.
* @ingroup    EXAMPLES
*
* @param[in]  display : SPI display to test.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool CANVAS2DDISPLAY::Test_DIOStreamSPI(CANVAS2DDISPLAY_SPIDISPLAY display)
{
  bool status = false;

  switch(display)
    {
      #ifdef DIO_STREAMSPI_TFTDISPLAY_ST7789_ACTIVE
      case CANVAS2DDISPLAY_SPIDISPLAY_ST7789 :
        {
          DIOSPITFTDISPLAYST7789* screen = GEN_NEW DIOSPITFTDISPLAYST7789(DIOSPITFTDISPLAYST7789_TFTWIDTH, DIOSPITFTDISPLAYST7789_TFTHEIGHT);
          if(!screen) return false;

          BindGPIOEntries(screen);

          status = screen->Ini(CANVAS2DDISPLAY_SPI_PORT, CANVAS2DDISPLAY_SPI_CHIPSELECT, CANVAS2DDISPLAY_TIMEOUT);
          XTRACE_PRINTCOLOR(status?XTRACE_COLOR_GREEN:XTRACE_COLOR_RED, NL("[ST7789] Ini : %s"), status?NL("Ok!"):NL("Error!"));

          if(status)
            {
              XWORD colors[3] = { DIOSPITFTDISPLAYST7789_COLOR_RED, DIOSPITFTDISPLAYST7789_COLOR_GREEN, DIOSPITFTDISPLAYST7789_COLOR_BLUE };

              XTIMER* timer = GEN_XFACTORY.CreateTimer();

              for(int c=0; (c<3) && status; c++)
                {
                  if(timer) timer->Reset();

                  status = screen->Clear(colors[c]);

                  XTRACE_PRINTCOLOR(status?XTRACE_COLOR_GREEN:XTRACE_COLOR_RED, NL("[ST7789] Clear %d bytes in %d ms : %s"), (int)screen->GetSizeBuffer(), timer?(int)timer->GetMeasureMilliSeconds():0, status?NL("Ok!"):NL("Error!"));

                  GEN_XSLEEP.Seconds(1);
                }

              if(timer) GEN_XFACTORY.DeleteTimer(timer);

              for(int c=0; (c<32) && status; c++)
                {
                  status = screen->PutPixel(c, c, DIOSPITFTDISPLAYST7789_COLOR_RED);
                }

              GEN_XSLEEP.Seconds(1);
            }

          screen->End();

          GEN_DELETE screen;
        }
        break;
      #endif

      #ifdef DIO_STREAMSPI_TFTDISPLAY_ILI9341_ACTIVE
      case CANVAS2DDISPLAY_SPIDISPLAY_ILI9341 :
        {
          DIOSPITFTDISPLAYILI9341* screen = GEN_NEW DIOSPITFTDISPLAYILI9341();
          if(!screen) return false;

          BindGPIOEntries(screen);

          status = screen->Ini(CANVAS2DDISPLAY_SPI_PORT, CANVAS2DDISPLAY_SPI_CHIPSELECT, CANVAS2DDISPLAY_TIMEOUT);
          XTRACE_PRINTCOLOR(status?XTRACE_COLOR_GREEN:XTRACE_COLOR_RED, NL("[ILI9341] Ini : %s"), status?NL("Ok!"):NL("Error!"));

          if(status)
            {
              XWORD colors[3] = { DIOSPITFTDISPLAYILI9341_COLOR_RED, DIOSPITFTDISPLAYILI9341_COLOR_GREEN, DIOSPITFTDISPLAYILI9341_COLOR_BLUE };

              XTIMER* timer = GEN_XFACTORY.CreateTimer();

              for(int c=0; (c<3) && status; c++)
                {
                  if(timer) timer->Reset();

                  status = screen->Clear(colors[c]);

                  XTRACE_PRINTCOLOR(status?XTRACE_COLOR_GREEN:XTRACE_COLOR_RED, NL("[ILI9341] Clear %d bytes in %d ms : %s"), (int)screen->GetSizeBuffer(), timer?(int)timer->GetMeasureMilliSeconds():0, status?NL("Ok!"):NL("Error!"));

                  GEN_XSLEEP.Seconds(1);
                }

              if(timer) GEN_XFACTORY.DeleteTimer(timer);

              for(int c=0; (c<32) && status; c++)
                {
                  status = screen->PutPixel(c, c, DIOSPITFTDISPLAYILI9341_COLOR_RED);
                }

              GEN_XSLEEP.Seconds(1);
            }

          screen->End();

          GEN_DELETE screen;
        }
        break;
      #endif

      #ifdef DIO_STREAMSPI_OLEDDISPLAY_SSD1306_ACTIVE
      case CANVAS2DDISPLAY_SPIDISPLAY_SSD1306 :
        {
          DIOSPIOLEDDISPLAYSSD1306* screen = GEN_NEW DIOSPIOLEDDISPLAYSSD1306(CANVAS2DDISPLAY_SSD1306_WIDTH, CANVAS2DDISPLAY_SSD1306_HEIGHT);
          if(!screen) return false;

          BindGPIOEntries(screen);

          status = screen->Ini(CANVAS2DDISPLAY_SPI_PORT, CANVAS2DDISPLAY_SPI_CHIPSELECT, CANVAS2DDISPLAY_TIMEOUT);
          XTRACE_PRINTCOLOR(status?XTRACE_COLOR_GREEN:XTRACE_COLOR_RED, NL("[SSD1306 SPI] Ini : %s"), status?NL("Ok!"):NL("Error!"));

          if(status)
            {
              XBYTE* buffer = GEN_NEW XBYTE[screen->GetSizeBuffer()];
              if(buffer)
                {
                  memset(buffer, 0x00, screen->GetSizeBuffer());

                  status = screen->Update(buffer);

                  for(int x=0; x<screen->GetWidth(); x++)
                    {
                      screen->PutPixel(x, 0, true);
                      screen->PutPixel(x, screen->GetHeight() - 1, true);
                    }

                  for(int y=0; y<screen->GetHeight(); y++)
                    {
                      screen->PutPixel(0, y, true);
                      screen->PutPixel(screen->GetWidth() - 1, y, true);
                      screen->PutPixel(y, y, true);
                    }

                  XTIMER* timer = GEN_XFACTORY.CreateTimer();
                  if(timer) timer->Reset();

                  status = screen->Update(buffer);

                  XTRACE_PRINTCOLOR(status?XTRACE_COLOR_GREEN:XTRACE_COLOR_RED, NL("[SSD1306 SPI] Update %d bytes in %d ms : %s"), (int)screen->GetSizeBuffer(), timer?(int)timer->GetMeasureMilliSeconds():0, status?NL("Ok!"):NL("Error!"));

                  if(timer) GEN_XFACTORY.DeleteTimer(timer);

                  GEN_XSLEEP.Seconds(2);

                  screen->End();

                  GEN_DELETE_ARRAY buffer;

                } else status = false;
            }

          screen->End();

          GEN_DELETE screen;
        }
        break;
      #endif

      #ifdef DIO_STREAMSPI_OLEDDISPLAY_SSD1331_ACTIVE
      case CANVAS2DDISPLAY_SPIDISPLAY_SSD1331 :
        {
          DIOSPIOLEDDISPLAYSSD1331* screen = GEN_NEW DIOSPIOLEDDISPLAYSSD1331();
          if(!screen) return false;

          BindGPIOEntries(screen);

          status = screen->Ini(CANVAS2DDISPLAY_SPI_PORT, CANVAS2DDISPLAY_SPI_CHIPSELECT, CANVAS2DDISPLAY_TIMEOUT);
          XTRACE_PRINTCOLOR(status?XTRACE_COLOR_GREEN:XTRACE_COLOR_RED, NL("[SSD1331] Ini : %s"), status?NL("Ok!"):NL("Error!"));

          if(status)
            {
              XWORD colors[3] = { DIOSPIOLEDDISPLAYSSD1331_COLOR_RED, DIOSPIOLEDDISPLAYSSD1331_COLOR_GREEN, DIOSPIOLEDDISPLAYSSD1331_COLOR_BLUE };

              XTIMER* timer = GEN_XFACTORY.CreateTimer();

              for(int c=0; (c<3) && status; c++)
                {
                  if(timer) timer->Reset();

                  status = screen->Clear(colors[c]);

                  XTRACE_PRINTCOLOR(status?XTRACE_COLOR_GREEN:XTRACE_COLOR_RED, NL("[SSD1331] Clear %d bytes in %d ms : %s"), (int)screen->GetSizeBuffer(), timer?(int)timer->GetMeasureMilliSeconds():0, status?NL("Ok!"):NL("Error!"));

                  GEN_XSLEEP.Seconds(1);
                }

              if(timer) GEN_XFACTORY.DeleteTimer(timer);

              for(int c=0; (c<32) && status; c++)
                {
                  status = screen->PutPixel(c, c, DIOSPIOLEDDISPLAYSSD1331_COLOR_RED);
                }

              GEN_XSLEEP.Seconds(1);
            }

          screen->End();

          GEN_DELETE screen;
        }
        break;
      #endif

      #ifdef DIO_STREAMSPI_LCDDISPLAY_PCF8833_ACTIVE
      case CANVAS2DDISPLAY_SPIDISPLAY_PCF8833 :
        {
          DIOSPILCDDISPLAYPCF8833* screen = GEN_NEW DIOSPILCDDISPLAYPCF8833(DIOSPILCDDISPLAYPCF8833_PHILLIPS);
          if(!screen) return false;

          BindGPIOEntries(screen);

          status = screen->Ini(CANVAS2DDISPLAY_SPI_PORT, CANVAS2DDISPLAY_SPI_CHIPSELECT, CANVAS2DDISPLAY_TIMEOUT);
          XTRACE_PRINTCOLOR(status?XTRACE_COLOR_GREEN:XTRACE_COLOR_RED, NL("[PCF8833] Ini : %s"), status?NL("Ok!"):NL("Error!"));

          if(status)
            {
              XWORD colors[3] = { DIOSPILCDDISPLAYPCF8833_COLOR_RED, DIOSPILCDDISPLAYPCF8833_COLOR_GREEN, DIOSPILCDDISPLAYPCF8833_COLOR_BLUE };

              XTIMER* timer = GEN_XFACTORY.CreateTimer();

              for(int c=0; (c<3) && status; c++)
                {
                  if(timer) timer->Reset();

                  status = screen->Clear(colors[c]);

                  XTRACE_PRINTCOLOR(status?XTRACE_COLOR_GREEN:XTRACE_COLOR_RED, NL("[PCF8833] Clear %d bytes in %d ms : %s"), (int)screen->GetSizeBuffer(), timer?(int)timer->GetMeasureMilliSeconds():0, status?NL("Ok!"):NL("Error!"));

                  GEN_XSLEEP.Seconds(1);
                }

              if(timer) GEN_XFACTORY.DeleteTimer(timer);

              for(int c=0; (c<32) && status; c++)
                {
                  status = screen->PutPixel(c, c, DIOSPILCDDISPLAYPCF8833_COLOR_RED);
                }

              GEN_XSLEEP.Seconds(1);
            }

          screen->End();

          GEN_DELETE screen;
        }
        break;
      #endif

      #ifdef DIO_STREAMSPI_EPAPERDISPLAY_SSD1681_ACTIVE
      case CANVAS2DDISPLAY_SPIDISPLAY_SSD1681 :
        {
          DIOSPIEPAPERDISPLAYSSD1681* screen = GEN_NEW DIOSPIEPAPERDISPLAYSSD1681(DIOSPIEPAPERDISPLAYSSD1681_WIDTH, DIOSPIEPAPERDISPLAYSSD1681_HEIGHT);
          if(!screen) return false;

          BindGPIOEntries(screen);

          status = screen->Ini(CANVAS2DDISPLAY_SPI_PORT, CANVAS2DDISPLAY_SPI_CHIPSELECT, CANVAS2DDISPLAY_TIMEOUT);
          XTRACE_PRINTCOLOR(status?XTRACE_COLOR_GREEN:XTRACE_COLOR_RED, NL("[SSD1681] Ini : %s"), status?NL("Ok!"):NL("Error!"));

          if(status)
            {
              status = screen->Clear(DIOSPIEPAPERDISPLAYSSD1681_COLOR_WHITE);
              XTRACE_PRINTCOLOR(status?XTRACE_COLOR_GREEN:XTRACE_COLOR_RED, NL("[SSD1681] Clear %d bytes : %s"), (int)screen->GetSizeBuffer(), status?NL("Ok!"):NL("Error!"));
            }

          screen->End();

          GEN_DELETE screen;
        }
        break;
      #endif

      default : break;
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool CANVAS2DDISPLAY::CreateGPIOEntries()
* @brief      Creates the GPIO entries of the display pins.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool CANVAS2DDISPLAY::CreateGPIOEntries()
{
  #if defined(HW_RASPBERRYPI)

  GEN_DIOGPIO.GPIOEntry_SetIDByPin(CANVAS2DDISPLAY_GPIOENTRYID_RESET, SCREEN_PIN_RESET, SCREEN_GRP_RESET);
  GEN_DIOGPIO.GPIOEntry_SetIDByPin(CANVAS2DDISPLAY_GPIOENTRYID_DC, SCREEN_PIN_DC, SCREEN_GRP_DC);

  #elif defined(SCREEN_PIN_RESET)

  GEN_DIOGPIO.GPIOEntry_CreateByPin(CANVAS2DDISPLAY_GPIOENTRYID_RESET, SCREEN_PIN_RESET, SCREEN_GRP_RESET);
  GEN_DIOGPIO.GPIOEntry_CreateByPin(CANVAS2DDISPLAY_GPIOENTRYID_DC, SCREEN_PIN_DC, SCREEN_GRP_DC);

  #ifdef SCREEN_PIN_BACKLIGHT
  GEN_DIOGPIO.GPIOEntry_CreateByPin(CANVAS2DDISPLAY_GPIOENTRYID_BACKLIGHT, SCREEN_PIN_BACKLIGHT, SCREEN_GRP_BACKLIGHT);
  #endif

  #ifdef SCREEN_PIN_BUSY
  GEN_DIOGPIO.GPIOEntry_CreateByPin(CANVAS2DDISPLAY_GPIOENTRYID_BUSY, SCREEN_PIN_BUSY, SCREEN_GRP_BUSY);
  #endif

  #endif

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool CANVAS2DDISPLAY::BindGPIOEntries(DIODISPLAYDEVICE* display)
* @brief      Binds the available GPIO entries to a display.
* @ingroup    EXAMPLES
*
* @param[in]  display : Display to bind.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool CANVAS2DDISPLAY::BindGPIOEntries(DIODISPLAYDEVICE* display)
{
  if(!display) return false;

  if(GEN_DIOGPIO.GPIOEntry_GetByID(CANVAS2DDISPLAY_GPIOENTRYID_RESET))     display->SetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_RESET, CANVAS2DDISPLAY_GPIOENTRYID_RESET);
  if(GEN_DIOGPIO.GPIOEntry_GetByID(CANVAS2DDISPLAY_GPIOENTRYID_DC))        display->SetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_DC, CANVAS2DDISPLAY_GPIOENTRYID_DC);
  if(GEN_DIOGPIO.GPIOEntry_GetByID(CANVAS2DDISPLAY_GPIOENTRYID_BACKLIGHT)) display->SetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_BACKLIGHT, CANVAS2DDISPLAY_GPIOENTRYID_BACKLIGHT);
  if(GEN_DIOGPIO.GPIOEntry_GetByID(CANVAS2DDISPLAY_GPIOENTRYID_BUSY))      display->SetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_BUSY, CANVAS2DDISPLAY_GPIOENTRYID_BUSY);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void CANVAS2DDISPLAY::Clean()
* @brief      Cleans the object internal state.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void CANVAS2DDISPLAY::Clean()
{

}




