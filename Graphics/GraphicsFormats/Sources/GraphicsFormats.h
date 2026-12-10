/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       GraphicsFormats.h
* 
* @class      GRAPHICSFORMATS
* @brief      Graphics Formats Example class (SVG, PNG sequence, JPG, MP4)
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

#include "XDateTime.h"
#include "XFSMachine.h"
#include "XString.h"
#include "XScheduler.h"

#include "DIOStream.h"
#include "DIOURL.h"

#include "APPFlowGraphics.h"

#include "GRP2DVectorFileRenderAGG.h"



/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

enum GRAPHICSFORMATSXFSMEVENTS
{
  GRAPHICSFORMATS_XFSMEVENT_NONE                  = 0 ,
  GRAPHICSFORMATS_XFSMEVENT_INI                       ,
  GRAPHICSFORMATS_XFSMEVENT_END                       ,

  GRAPHICSFORMATS_LASTEVENT
};


enum GRAPHICSFORMATSXFSMSTATES
{
  GRAPHICSFORMATS_XFSMSTATE_NONE                  = 0 ,
  GRAPHICSFORMATS_XFSMSTATE_INI                       ,
  GRAPHICSFORMATS_XFSMSTATE_END                       ,

  GRAPHICSFORMATS_LASTSTATE
};


enum GRAPHICSFORMATSTASKID
{
  GRAPHICSFORMATSTASKID_UNKNOWN                   = 0 ,
  GRAPHICSFORMATSTASKID_CHECKMEMORYSTATUS             ,
};


enum GRAPHICSFORMATS_BUTTONS
{
  GRAPHICSFORMATS_BUTTON_UP                       = 0 ,
  GRAPHICSFORMATS_BUTTON_DOWN                         ,
  GRAPHICSFORMATS_BUTTON_LEFT                         ,
  GRAPHICSFORMATS_BUTTON_RIGHT                        ,
  GRAPHICSFORMATS_BUTTON_SPACE                        ,
  GRAPHICSFORMATS_BUTTON_ESC                          ,
  GRAPHICSFORMATS_BUTTON_F1                           ,
  GRAPHICSFORMATS_BUTTON_F2                           ,
  GRAPHICSFORMATS_BUTTON_F5                           ,
  GRAPHICSFORMATS_BUTTON_F9                           ,
  GRAPHICSFORMATS_BUTTON_PLUS                         ,
  GRAPHICSFORMATS_BUTTON_MINUS                        ,

  GRAPHICSFORMATS_BUTTON_MOUSE                        ,

  GRAPHICSFORMATS_BUTTON_TOUCHSCREEN                  ,

  GRAPHICSFORMATS_BUTTON_MAX
};


#define XTHREADGROUPID_GRAPHICSFORMATS_DRAWFRAME        XTHREADGROUPID_APPOWNER + 100

#define APPLICATION_VERSION                             0
#define APPLICATION_SUBVERSION                          1
#define APPLICATION_SUBVERSIONERR                       1

#define APPLICATION_NAMEAPP                             NL("GraphicsFormats")
#define APPLICATION_NAMEFILE                            NL("graphicsformats")

#define APPLICATION_OWNER                               NL("EndoraSoft")

#define APPLICATION_YEAROFCREATION                      2018

// 1320x840 compact showcase geometry (matches assets/ui_layouts/example/example.xml)
#define GRAPHICSFORMATS_SCREEN_WIDTH                    1320
#define GRAPHICSFORMATS_SCREEN_HEIGHT                   840

// Top-left card: JPG raster stage (x=32..588, y=102..470, 556x368)
#define GRAPHICSFORMATS_JPG_STAGE_X                     32.0
#define GRAPHICSFORMATS_JPG_STAGE_Y                     102.0
#define GRAPHICSFORMATS_JPG_STAGE_W                     556.0
#define GRAPHICSFORMATS_JPG_STAGE_H                     368.0

// Bottom-left card: SVG vector stage (x=32..588, y=556..788, 556x232)
#define GRAPHICSFORMATS_SVG_STAGE_X                     32.0
#define GRAPHICSFORMATS_SVG_STAGE_Y                     556.0
#define GRAPHICSFORMATS_SVG_STAGE_W                     556.0
#define GRAPHICSFORMATS_SVG_STAGE_H                     232.0
#define GRAPHICSFORMATS_SVG_MIN_SIZE                    162.0
#define GRAPHICSFORMATS_SVG_MAX_SIZE                    220.0
#define GRAPHICSFORMATS_SVG_REBUILD_X                   197.0
#define GRAPHICSFORMATS_SVG_REBUILD_Y                   559.0
#define GRAPHICSFORMATS_SVG_REBUILD_W                   226.0
#define GRAPHICSFORMATS_SVG_REBUILD_H                   226.0

// Bottom-right card: PNG sequence stage (x=636..1288, y=556..788, 652x232)
#define GRAPHICSFORMATS_PNG_STAGE_X                     636.0
#define GRAPHICSFORMATS_PNG_STAGE_Y                     556.0
#define GRAPHICSFORMATS_PNG_STAGE_W                     652.0
#define GRAPHICSFORMATS_PNG_STAGE_H                     232.0
#define GRAPHICSFORMATS_PNG_TRACK_MIN_X                 656.0
#define GRAPHICSFORMATS_PNG_TRACK_MAX_X                 1268.0
#define GRAPHICSFORMATS_PNG_REBUILD_X                   648.0
#define GRAPHICSFORMATS_PNG_REBUILD_Y                   588.0
#define GRAPHICSFORMATS_PNG_REBUILD_W                   628.0
#define GRAPHICSFORMATS_PNG_REBUILD_H                   166.0
#define GRAPHICSFORMATS_PNG_SPEED_PX_SEC                173.4



/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class XTIME;
class XTIMER;
class XRAND;
class XTHREAD;
class XDIR;
class XSCHEDULER;
class XSCHEDULER_XEVENT;
class DIOINTERNET;
class DIOCHECKTCPIPCONNECTIONS;
class DIOCHECKINTERNETCONNECTION;
class DIOSCRAPERWEBPUBLICIP;
class DIOSCRAPERWEBGEOLOCATIONIP;
class DIOSCRAPERWEBUSERAGENTID;
class GRPXEVENT;
class GRPBITMAP;
class GRPBITMAPSEQUENCE;
class GRPVECTORFILE;
class GRPVECTORFILESVG;
class INPBUTTON;
class INPCURSOR;
class UI_XEVENT;
class UI_ELEMENT;
class UI_ELEMENT_TEXT;
class UI_ELEMENT_VIDEO;
class SNDITEM;
class GRAPHICSFORMATS_CFG;

class GRAPHICSFORMATS : public APPFLOWGRAPHICS, public XFSMACHINE
{
  public:
                                    GRAPHICSFORMATS                         ();
    virtual                        ~GRAPHICSFORMATS                         ();

    bool                            InitFSMachine                           ();

    bool                            AppProc_Ini                             ();
    bool                            AppProc_FirstUpdate                     ();
    bool                            AppProc_Update                          ();
    bool                            AppProc_End                             ();
   
  private:
    
    bool                            UpdateInput                             ();

    bool                            Ini_Graphics                            (GRPSCREEN* screen);
    bool                            Ini_UserInterface                       (bool on);

    bool                            UI_SetText                              (XCHAR* name, XCHAR* value);
    bool                            UI_UpdateLegends                        ();

    bool                            MP4Audio_Open                           (XCHAR* mp4path);
    bool                            MP4Audio_Close                          ();

    bool                            DrawFrame                               ();

    bool                            UserInterface_ElementSelected           (UI_ELEMENT* element);
    bool                            UserInterface_ChangeLiteralText         (UI_ELEMENT_TEXT* element_text, XSTRING* maskvalue, XSTRING* maskresult);

    bool                            UserInterface_CFGChromes                (GRPSCREEN* screen);

    void                            HandleEvent_UserInterface               (UI_XEVENT* event);
    void                            HandleEvent_Graphics                    (GRPXEVENT* event);
    void                            HandleEvent                             (XEVENT* xevent);
    
    void                            Clean                                   ();

    XTIMER*                         xtimer;
    XTIMER*                         animtimer;

    XRAND*                          xrand;

    INPBUTTON*                      button[GRAPHICSFORMATS_BUTTON_MAX];
    INPCURSOR*                      cursor;

    XSTRING                         makeaction;

    GRPVECTORFILE*                  vectorfile; 
    GRP2DVECTORFILERENDERAGG        vectorfile_render;
    GRPBITMAP*                      svg_bg_bitmap;
    double                          svg_zoom;
    bool                            svg_zoom_invert;
    
    GRPBITMAP*                      jpgbitmap;

    GRPBITMAPSEQUENCE*              pngsequence[2];
    int                             png_dir;
    double                          png_pos_x;

    UI_ELEMENT_VIDEO*               video_mp4;
    bool                            mp4_legend_updated;
    SNDITEM*                        mp4_audio;
    XDWORD                          mp4_audio_rate;
    XDWORD                          mp4_audio_channels;
};




/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/





