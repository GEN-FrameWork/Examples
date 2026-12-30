# --------------------------------------------------------------------
# Canvas2dDisplay : Example of console (Canvas minimal app)
# GEN FrameWork 
# --------------------------------------------------------------------

cmake_minimum_required(VERSION 3.16.0)

# --------------------------------------------------------------------
# PreProject

set(GEN_DIRECTORY "../../../..") 

option(USE_CLANG_COMPILER_FEATURE                               "Use Clang Compiler"                                      ON)
# Default micro of each platform. Declared before GEN_PreProject.cmake and project().
option(STM32_WB55_FEATURE                                       "MCU STM32WB55"                                           ON )
option(ESP32_CLASSIC_FEATURE                                    "MCU ESP32"                                               ON )
set(GEN_PROJECT_MCU_OPTIONS_DECLARED TRUE)

include("${GEN_DIRECTORY}/Common/CMake/GEN_PreProject.cmake")

project(canvas2ddisplay)

# --------------------------------------------------------------------
# Activate features/Defines

option(DEBUG_FEATURE                                            "Debug mode"                                              ON )
option(XTRACE_FEATURE                                           "XTrace"                                                  ON )
option(XMEMORY_CONTROL_FEATURE                                  "XMemory Control"                                         ON )

                                                                                                
option(DIO_FEATURE                                              "Data Input/Output"                                       ON ) 
option(DIO_STREAM_FEATURE                                       "Data Input/Output Stream"                                ON )
option(DIO_STREAMUART_FEATURE                                   "Data Input/Output Stream UART"                           ON )
option(DIO_STREAMUSB_FEATURE                                    "Data Input/Output Stream USB"                            ON )
option(DIO_GPIO_FEATURE                                         "GPIO"                                                    ON )
option(DIO_DISPLAYDEVICE_FEATURE                                "Display Device"                                          ON )
option(DIO_STREAMI2C_FEATURE                                    "Stream I2C"                                              ON )
option(DIO_STREAMI2C_OLEDDISPLAY_SSD1306_FEATURE                "Stream I2C OLED Display SSD1306"                         ON )
option(DIO_STREAMSPI_FEATURE                                    "Stream SPI"                                              ON )
option(DIO_STREAMSPI_LCDDISPLAY_PCF8833_FEATURE                 "Stream SPI LCD Display PCF8833"                          ON )
option(DIO_STREAMSPI_OLEDDISPLAY_SSD1306_FEATURE                "Stream SPI OLED Display SSD1306"                         ON )
option(DIO_STREAMSPI_OLEDDISPLAY_SSD1331_FEATURE                "Stream SPI OLED Display SSD1331"                         ON )
option(DIO_STREAMSPI_TFTDISPLAY_ILI9341_FEATURE                 "Stream SPI TFT Display ILI9341"                          ON )
option(DIO_STREAMSPI_TFTDISPLAY_ST7789_FEATURE                  "Stream SPI TFT Display ST7789"                           ON )
option(DIO_STREAMSPI_EPAPERDISPLAY_SSD1681_FEATURE              "Stream SPI e-Paper Display SSD1681"                      ON )
                                                              
option(APPFLOW_FEATURE                                          "Application flow modules"                                ON )

# The classic ESP32 has no USB peripheral.
if("${TARGET}" STREQUAL "ESP32" AND ESP32_CLASSIC_FEATURE)
  set(DIO_STREAMUSB_FEATURE                                     OFF CACHE BOOL "Data Input/Output Stream USB"                FORCE)
endif()

# STM32 USB CDC is wired only for NUCLEO-WB55.
if("${TARGET}" STREQUAL "STM32" AND NOT STM32_WB55_FEATURE)
  set(DIO_STREAMUSB_FEATURE                                     OFF CACHE BOOL "Data Input/Output Stream USB"                FORCE)
endif()


# --------------------------------------------------------------------
# Main CMakeList of GEN

include("${GEN_DIRECTORY}/Common/CMake/GEN_Main.cmake") 

                     
# --------------------------------------------------------------------
# Directorys of the Application

set(APP_DIRECTORY_APPLICATION   "../Sources")
list(APPEND GEN_INCLUDES_DIR_LIST ${APP_DIRECTORY_APPLICATION})


# --------------------------------------------------------------------
# Source code of the Application

list(APPEND GEN_SOURCES_MODULES_LIST "${APP_DIRECTORY_APPLICATION}/Canvas2DDisplay.cpp")


# --------------------------------------------------------------------
# End Proyect 

include("${GEN_DIRECTORY}/Common/CMake/GEN_End.cmake")
