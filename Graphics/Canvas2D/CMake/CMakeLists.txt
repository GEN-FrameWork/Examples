# --------------------------------------------------------------------
# Canvas2d : Example of graphics Canvas 2D example  
# GEN FrameWork 
# --------------------------------------------------------------------

cmake_minimum_required(VERSION 3.16.0)

# --------------------------------------------------------------------
# PreProject

set(GEN_DIRECTORY "../../../..") 

option(USE_CLANG_COMPILER_FEATURE                               "Use Clang Compiler"                                      ON)
# Default micro of each platform. Declared before GEN_PreProject.cmake and project().
option(STM32_F072_FEATURE                                       "MCU STM32F072"                                           ON )
option(ESP32_CLASSIC_FEATURE                                    "MCU ESP32"                                               ON )
set(GEN_PROJECT_MCU_OPTIONS_DECLARED TRUE)

include("${GEN_DIRECTORY}/Common/CMake/GEN_PreProject.cmake")

project(canvas2d)

option(DEBUG_FEATURE                                            "Debug mode"                                              ON )
option(XTRACE_FEATURE                                           "XTrace"                                                  ON )
#option(XTRACE_NOINTERNET_FEATURE                                "No need for trace dependencies with Internet"            ON )
option(XTHREADCOLLECTED_FEATURE                                 "Thread Collected"                                        ON )
option(XMEMORY_CONTROL_FEATURE                                  "XMemory Control"                                         ON )


option(GRP_DIRECTBUFFER_FEATURE                                 "Graphics: force direct buffer (no ANGLE/GLES)"            OFF )

option(LINUX_X11_FEATURE                                        "Linux X11"                                               ON )
#option(LINUX_WAYLAND_FEATURE                                    "Linux WAYLAND"                                           ON )

        
option(APPFLOW_FEATURE                                          "Application Flow modules"                                ON )
option(APPFLOW_EXTENDED_FEATURE                                 "Application Flow Extended"                               ON )  
option(APPFLOW_LOG_FEATURE                                      "Application Flow Log"                                    ON )
option(APPFLOW_GRAPHICS_FEATURE                                 "Application Flow Graphics"                               ON )
option(APPFLOW_GRAPHICS_NOTCONSOLE_FEATURE                      "Application Flow Graphics (Deactive Console)"            ON ) 
option(APPFLOW_CFG_GENERAL_FEATURE                              "Application Flow CFG General"                            ON )  
option(APPFLOW_CFG_LOG_FEATURE                                  "Application Flow CFG LOG"                                ON )

option(GRP_FEATURE                                              "Graphics"                                                ON )
#option(GRP_SCREEN_CUSTOMCHROMES_FEATURE                         "Graphics Screen Custom Chromes"                          ON )
option(GRP_BITMAP_FILE_BMP_FEATURE                              "Graphics Bitmap File BMP"                                ON )
option(GRP_BITMAP_FILE_JPG_FEATURE                              "Graphics Bitmap File JPG"                                ON )
option(GRP_BITMAP_FILE_PNG_FEATURE                              "Graphics Bitmap File PNG"                                ON )
option(GRP_BITMAP_FILE_TGA_FEATURE                              "Graphics Bitmap File TGA"                                ON )
option(GRP_2D_FEATURE                                           "Graphics 2D"                                             ON )

option(INP_FEATURE                                              "Inputs"                                                  ON )

option(SND_FEATURE                                              "Sound"                                                   ON )
option(SND_FILE_WAV_FEATURE                                     "Sound WAV file"                                          ON )
option(SND_FILE_OGG_FEATURE                                     "Sound OGG file"                                          ON )


# --------------------------------------------------------------------
# Config Application Macro

set(APP_CFG_CANVAS2D "-DAPPFLOW_CFG=CANVAS2D_CFG::GetInstance()")
add_definitions(${APP_CFG_CANVAS2D})



# --------------------------------------------------------------------
# Android package settings

set(GEN_ANDROID_APP_LABEL                                  "Canvas2D")

# --------------------------------------------------------------------
# Main CMakeList of GEN

include("${GEN_DIRECTORY}/Common/CMake/GEN_Main.cmake") 
                   
                   
# --------------------------------------------------------------------
# Directorys of the Application

set(APP_DIRECTORY_APPLICATION   "../Sources")
list(APPEND GEN_INCLUDES_DIR_LIST ${APP_DIRECTORY_APPLICATION})


# --------------------------------------------------------------------
# Source code of the Application

list(APPEND GEN_SOURCES_MODULES_LIST "${APP_DIRECTORY_APPLICATION}/Canvas2D.cpp")
list(APPEND GEN_SOURCES_MODULES_LIST "${APP_DIRECTORY_APPLICATION}/Canvas2D_CFG.cpp")


# --------------------------------------------------------------------
# Platform packaging (Package/Windows|Android|Linux)

set(APP_DIRECTORY_PACKAGE "../Package")

if(COMPILE_FOR_WINDOWS)
  set(APP_DIRECTORY_PACKAGE_WINDOWS "${APP_DIRECTORY_PACKAGE}/Windows")
  list(APPEND GEN_INCLUDES_DIR_LIST ${APP_DIRECTORY_PACKAGE_WINDOWS})
  set(APP_RESOURCE_FILE "${APP_DIRECTORY_PACKAGE_WINDOWS}/Canvas2D.rc")
endif()


# --------------------------------------------------------------------
# End Proyect

include("${GEN_DIRECTORY}/Common/CMake/GEN_End.cmake")


# --------------------------------------------------------------------
# Linux packaging: .desktop + hicolor icons (build dir + ~/.local/share)

if(COMPILE_FOR_LINUX)
  include("${GEN_DIRECTORY}/Common/CMake/Main/Linux/GEN_Main_Linux_DesktopPackage.cmake")
  gen_add_linux_desktop_package(
    STEM   "canvas2d"
    PKGDIR "${CMAKE_CURRENT_SOURCE_DIR}/${APP_DIRECTORY_PACKAGE}/Linux"
  )
endif()