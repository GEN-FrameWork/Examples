# --------------------------------------------------------------------
# GraphicsFormats : Example of graphics: Graphics Formats (SVG, DXF, PNG, JPG, MP4).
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

project(graphicsformats)

# --------------------------------------------------------------------
# features/Defines

#option(DEBUG_FEATURE                                            "Debug mode"                                              ON )
option(XTRACE_FEATURE                                           "XTrace"                                                  ON )
#option(XTRACE_NOINTERNET_FEATURE                                "No need for trace dependencies with Internet"            ON )
option(XTHREADCOLLECTED_FEATURE                                 "Thread Collected"                                        ON )
#option(XMEMORY_CONTROL_FEATURE                                  "XMemory Control"                                         ON )


option(GRP_DIRECTBUFFER_FEATURE                                 "Graphics: force direct buffer (no ANGLE/GLES)"            OFF )


#option(LINUX_X11_FEATURE                                        "Linux X11"                                               ON )
option(LINUX_WAYLAND_FEATURE                                    "Linux WAYLAND"                                           ON )
        
option(APPFLOW_FEATURE                                          "Application Flow modules"                                ON )
option(APPFLOW_EXTENDED_FEATURE                                 "Application Flow Extended"                               ON )  
option(APPFLOW_LOG_FEATURE                                      "Application Flow Log"                                    ON )
option(APPFLOW_GRAPHICS_FEATURE                                 "Application Flow Graphics"                               ON )
option(APPFLOW_GRAPHICS_NOTCONSOLE_FEATURE                      "Application Flow Graphics (Deactive Console)"            ON ) 
                                                                             
option(APPFLOW_CFG_GENERAL_FEATURE                              "Application Flow CFG General"                            ON )
option(APPFLOW_CFG_LOG_FEATURE                                  "Application Flow CFG LOG"                                ON )


option(GRP_FEATURE                                              "Graphics"                                                ON )
option(GRP_SCREEN_CUSTOMCHROMES_FEATURE                         "Graphics Screen Custom Chromes"                          ON )
option(GRP_BITMAP_FILE_BMP_FEATURE                              "Graphics Bitmap File BMP"                                ON )
option(GRP_BITMAP_FILE_JPG_FEATURE                              "Graphics Bitmap File JPG"                                ON )
option(GRP_BITMAP_FILE_PNG_FEATURE                              "Graphics Bitmap File PNG"                                ON )
option(GRP_BITMAP_FILE_TGA_FEATURE                              "Graphics Bitmap File TGA"                                ON )
option(GRP_VIDEO_FILE_AVI_FEATURE                               "Graphics Video File AVI"                                 ON )
option(GRP_VIDEO_FILE_MP4_FEATURE                               "Graphics Video File MP4 (requires FFmpeg)"               ON )
option(GRP_VECTOR_FILE_DXF_FEATURE                              "Graphics Vector File DXF"                                ON )   
option(GRP_VECTOR_FILE_SVG_FEATURE                              "Graphics Vector File SVG"                                ON ) 
option(GRP_STATISTICSCHARS_FEATURE                              "Graphics Statistics Chars"                               ON )  
option(GRP_2D_FEATURE                                           "Graphics 2D"                                             ON )

option(INP_FEATURE                                              "Inputs"                                                  ON )

option(SND_FEATURE                                              "Sound"                                                   ON )
option(SND_FILE_WAV_FEATURE                                     "Sound WAV file"                                          ON )
option(SND_FILE_OGG_FEATURE                                     "Sound OGG file"                                          ON )

option(USERINTERFACE_FEATURE                                    "User Interace"                                           ON )
#option(USERINTERFACE_DEBUG_FEATURE                              "Debug User Interace"                                     ON )

option(XCLIPBOARD_FEATURE                                       "Clipboard functions (portable text)"                     ON )


# --------------------------------------------------------------------
# Config Application Macro

set(APP_CFG_GRAPHICSFORMATS "-DAPPFLOW_CFG=GRAPHICSFORMATS_CFG::GetInstance()")
add_definitions(${APP_CFG_GRAPHICSFORMATS})


# --------------------------------------------------------------------
# Android package settings

set(GEN_ANDROID_APP_LABEL                                  "GraphicsFormats")

# --------------------------------------------------------------------
# Main CMakeList of GEN

include("${GEN_DIRECTORY}/Common/CMake/GEN_Main.cmake") 
                   
                   
# --------------------------------------------------------------------
# Directorys of the Application

set(APP_DIRECTORY_APPLICATION   "../Sources")
list(APPEND GEN_INCLUDES_DIR_LIST ${APP_DIRECTORY_APPLICATION})


# --------------------------------------------------------------------
# Source code of the Application

list(APPEND GEN_SOURCES_MODULES_LIST "${APP_DIRECTORY_APPLICATION}/GraphicsFormats.cpp")
list(APPEND GEN_SOURCES_MODULES_LIST "${APP_DIRECTORY_APPLICATION}/GraphicsFormats_CFG.cpp")



# --------------------------------------------------------------------
# Platform packaging (Package/Windows|Android|Linux)

set(APP_DIRECTORY_PACKAGE "../Package")

if(COMPILE_FOR_WINDOWS)
  set(APP_DIRECTORY_PACKAGE_WINDOWS "${APP_DIRECTORY_PACKAGE}/Windows")
  list(APPEND GEN_INCLUDES_DIR_LIST ${APP_DIRECTORY_PACKAGE_WINDOWS})
  set(APP_RESOURCE_FILE "${APP_DIRECTORY_PACKAGE_WINDOWS}/GraphicsFormats.rc")
endif()


# --------------------------------------------------------------------
# End Proyect

include("${GEN_DIRECTORY}/Common/CMake/GEN_End.cmake")


# --------------------------------------------------------------------
# Assets: always use Examples/Graphics/GraphicsFormats/assets (not a copy under Build/).

set(GRAPHICSFORMATS_PROJECT_ASSETS "${CMAKE_CURRENT_SOURCE_DIR}/../assets")
set(GRAPHICSFORMATS_BUILD_ASSETS   "${CMAKE_BINARY_DIR}/assets")

if(EXISTS "${GRAPHICSFORMATS_PROJECT_ASSETS}")
  if(COMPILE_FOR_WINDOWS)
    get_filename_component(_GRAPHICSFORMATS_ASSETS_PROJ_ABS "${GRAPHICSFORMATS_PROJECT_ASSETS}" ABSOLUTE)
    file(TO_NATIVE_PATH "${_GRAPHICSFORMATS_ASSETS_PROJ_ABS}" _GRAPHICSFORMATS_ASSETS_PROJ_NATIVE)
    file(TO_NATIVE_PATH "${GRAPHICSFORMATS_BUILD_ASSETS}"     _GRAPHICSFORMATS_ASSETS_BUILD_NATIVE)
    set(_GRAPHICSFORMATS_LINK_ASSETS_PS1 "${CMAKE_CURRENT_BINARY_DIR}/graphicsformats_link_assets.ps1")
    file(WRITE "${_GRAPHICSFORMATS_LINK_ASSETS_PS1}" [=[
param([string]$Proj, [string]$Dst)
if(Test-Path -LiteralPath $Dst) {
  $i = Get-Item -LiteralPath $Dst -Force
  $isLink = ($i.LinkType -eq 'Junction') -or ($i.LinkType -eq 'SymbolicLink')
  if(-not $isLink) {
    Remove-Item -LiteralPath $Dst -Recurse -Force
  } elseif($i.Target -and (@($i.Target)[0] -ne $Proj)) {
    Remove-Item -LiteralPath $Dst -Force
  }
}
if(-not (Test-Path -LiteralPath $Dst)) {
  $null = New-Item -ItemType Junction -Path $Dst -Target $Proj
}
$t = (Get-Item -LiteralPath $Dst).Target
Write-Host ("assets -> " + $t)
]=])
    add_custom_command(TARGET ${CMAKE_PROJECT_NAME} POST_BUILD
      COMMAND powershell -NoProfile -ExecutionPolicy Bypass -File "${_GRAPHICSFORMATS_LINK_ASSETS_PS1}" -Proj "${_GRAPHICSFORMATS_ASSETS_PROJ_NATIVE}" -Dst "${_GRAPHICSFORMATS_ASSETS_BUILD_NATIVE}"
      COMMENT "GraphicsFormats: junction Build/assets -> project assets"
      VERBATIM
    )
  elseif(COMPILE_FOR_LINUX)
    add_custom_command(TARGET ${CMAKE_PROJECT_NAME} POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E rm -rf "${GRAPHICSFORMATS_BUILD_ASSETS}"
      COMMAND ${CMAKE_COMMAND} -E create_symlink "${GRAPHICSFORMATS_PROJECT_ASSETS}" "${GRAPHICSFORMATS_BUILD_ASSETS}"
      COMMENT "GraphicsFormats: symlink Build/assets -> project assets"
      VERBATIM
    )
  endif()
endif()


# --------------------------------------------------------------------
# Linux packaging: .desktop + hicolor icons (build dir + ~/.local/share)

if(COMPILE_FOR_LINUX)
  include("${GEN_DIRECTORY}/Common/CMake/Main/Linux/GEN_Main_Linux_DesktopPackage.cmake")
  gen_add_linux_desktop_package(
    STEM   "graphicsformats"
    PKGDIR "${CMAKE_CURRENT_SOURCE_DIR}/${APP_DIRECTORY_PACKAGE}/Linux"
  )
endif()
