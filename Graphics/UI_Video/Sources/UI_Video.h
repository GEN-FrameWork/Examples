/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       UI_Video.h
* 
* @class      UI_VIDEO
* @brief      Graphics UI Video Example: camera record + AVI/MP4 playback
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
#include "XVector.h"
#include "XPath.h"

#include "APPFlowGraphics.h"

#include "UI_Element_Video.h"



/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

enum UI_VIDEOXFSMEVENTS
{
  UI_VIDEO_XFSMEVENT_NONE                 = 0 ,
  UI_VIDEO_XFSMEVENT_INI                      ,
  UI_VIDEO_XFSMEVENT_END                      ,

  UI_VIDEO_LASTEVENT
};


enum UI_VIDEOXFSMSTATES
{
  UI_VIDEO_XFSMSTATE_NONE                 = 0 ,
  UI_VIDEO_XFSMSTATE_INI                      ,
  UI_VIDEO_XFSMSTATE_END                      ,

  UI_VIDEO_LASTSTATE
};


enum UI_VIDEOBUTTONS
{
  UI_VIDEO_BUTTON_ESC                     = 0 ,
  UI_VIDEO_BUTTON_MOUSE                       ,
  UI_VIDEO_BUTTON_TOUCHSCREEN                 ,

  UI_VIDEO_BUTTON_MAX
};


#define APPLICATION_VERSION                       0
#define APPLICATION_SUBVERSION                    1
#define APPLICATION_SUBVERSIONERR                 0

#define APPLICATION_NAMEAPP                       NL("Camara Monitor")
#define APPLICATION_NAMEFILE                      NL("ui_video")

#define APPLICATION_OWNER                         NL("EndoraSoft")

#define APPLICATION_YEAROFCREATION                2026

#define APPLICATION_GUI_VIDEO_VIEWPORT_ID         NL("video_viewport")

#define UI_VIDEO_CAM_DEFAULT_WIDTH                640
#define UI_VIDEO_CAM_DEFAULT_HEIGHT               480
#define UI_VIDEO_CAM_DEFAULT_FPS                  15   // fallback; runtime uses APPFLOW_CFG [capture] fps
#define UI_VIDEO_CAM_FPS_MIN                      10
#define UI_VIDEO_CAM_FPS_MAX                      30
#define UI_VIDEO_CAM_FPS_STEP                     5
#define UI_VIDEO_SEEK_SECONDS                     2
#define UI_VIDEO_REC_ROWS                         32
#define UI_VIDEO_REC_ROW_HEIGHT                   30
#define UI_VIDEO_REC_ROW_GAP                      2
// UI_System nav-style washes (opaque; list-relative paint — row AABB Y is unreliable).
#define UI_VIDEO_REC_COLOR_IDLE                   NL("32,38,48")
#define UI_VIDEO_REC_COLOR_HOVER                  NL("40,52,72")
#define UI_VIDEO_REC_COLOR_SELECTED               NL("33,58,105")
#define UI_VIDEO_REC_COLOR_ACCENT                 NL("56,139,253")
#define UI_VIDEO_REC_COLOR_LABEL_SEL              NL("88,166,255")
#define UI_VIDEO_REC_COLOR_LABEL_IDLE             NL("150,162,178")
#define UI_VIDEO_REC_ACCENT_WIDTH                 4.0
// Transport / Ampliar (sampled from boceto play preselect).
#define UI_VIDEO_BTN_COLOR_IDLE                   NL("32,38,48")
#define UI_VIDEO_BTN_COLOR_HOVER                  NL("84,137,192")
#define UI_VIDEO_BTN_COLOR_BORDER                 NL("52,62,76")
// Grabar: dark red idle, intense red preselect.
#define UI_VIDEO_REC_BTN_COLOR_IDLE               NL("127,29,29")
#define UI_VIDEO_REC_BTN_COLOR_HOVER              NL("239,68,68")
#define UI_VIDEO_PREVIEW_WIDTH                    656
#define UI_VIDEO_PREVIEW_HEIGHT                   348
// Hot-plug poll + stream stall (Windows Camera–style reconnect / disconnect).
#define UI_VIDEO_CAMERA_HOTPLUG_MS                1000
#define UI_VIDEO_CAMERA_STALL_MS                  2500

// App-message console expand/collapse (single click; expanded = app-modal, chrome still live).
#define UI_VIDEO_CONSOLE_LINES_COLLAPSED          4
#define UI_VIDEO_CONSOLE_LINES_EXPANDED           20
#define UI_VIDEO_CONSOLE_PAD_Y                    6.0
// Exact Draw_Console fit: N*(sizefont+linespacing) + 2*pad_y + 2*border → equal top/bottom pad.
#define UI_VIDEO_CONSOLE_COLLAPSED_HEIGHT         66.0
#define UI_VIDEO_LAYOUT_MARGIN                    8
#define UI_VIDEO_LAYOUT_WIDTH                     1400
// Base 882 + (66-62) so the 8px bottom margin stays after the taller console.
#define UI_VIDEO_LAYOUT_HEIGHT                    886
// Custom chrome caption occupies design y 0..46; content EdgeTop starts at 54 (8px gap).
#define UI_VIDEO_CHROME_HEIGHT                    46
#define UI_VIDEO_CONTENT_TOP                      54


enum UI_VIDEO_ENLARGEMODE
{
  UI_VIDEO_ENLARGE_NONE                       = 0 ,
  UI_VIDEO_ENLARGE_CAPTURE                        ,
  UI_VIDEO_ENLARGE_PLAYBACK
};


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class XTIMER;
class INPBUTTON;
class INPCURSOR;
class UI_XEVENT;
class UI_ELEMENT;
class UI_ELEMENT_TEXT;
class UI_ELEMENT_COMBO;
class UI_ELEMENT_PROGRESSBAR;
class UI_ELEMENT_CONSOLE;
class GRPXEVENT;
class GRPBITMAP;
class GRP2DCANVAS;
class GRPVIDEOFILE;
class DIOCAMERA;
class DIOCAMERAFRAME;
class DIOCAMERARESOLUTION;
class DIOCAMERAENUMDEVICES;
class DIOCAMERADEVICE;
class UI_VIDEO_CFG;

class UI_VIDEO : public APPFLOWGRAPHICS, public XFSMACHINE
{
  public:
                                    UI_VIDEO                                ();
    virtual                        ~UI_VIDEO                                ();

    bool                            InitFSMachine                           ();

    bool                            AppProc_Ini                             ();
    bool                            AppProc_FirstUpdate                     ();
    bool                            AppProc_Update                          ();
    bool                            AppProc_End                             ();
   
  private:
    
    bool                            UpdateInput                             ();

    bool                            Ini_Graphics                            (GRPSCREEN* screen);
    bool                            Ini_Canvas                              (GRPSCREEN* screen);
    bool                            Ini_UserInterface                       (bool on);

    bool                            UserInterface_CFGChromes                (GRPSCREEN* screen);
    bool                            UserInterface_ElementSelected           (UI_ELEMENT* element);

    bool                            DrawFrame                               ();
    bool                            UI_BindElements                         ();
    bool                            UI_CacheTransportIcons                  ();
    bool                            UI_SetFooterBrandVersion                ();
    bool                            UI_InitAppConsole                       ();
    bool                            UI_ConsoleLog                           (XBYTE colorindex, XCHAR* text);
    double                          UI_ConsoleHeightForLines                (XDWORD lines);
    bool                            UI_ConsoleApplyGeometry                 ();
    bool                            UI_ConsoleSetExpanded                   (bool expanded);
    bool                            UI_ConsoleToggleExpanded                ();
    bool                            UI_ConsoleHitTest                       (int screen_x, int screen_y);
    bool                            UI_ConsoleOnClick                       ();
    bool                            UI_IsChromeHit                          (int screen_x, int screen_y);
    bool                            UI_SetElementAABB                       (UI_ELEMENT* el, double abs_x, double abs_y, double width, double height);
    bool                            UI_SetEnlargeMode                       (UI_VIDEO_ENLARGEMODE mode);
    bool                            UI_ApplyEnlargeLayout                   ();
    bool                            UI_RestoreNormalLayout                  ();
    bool                            UI_EnlargeExitHitTest                   (int screen_x, int screen_y);
    bool                            UI_ConsolePinToTail                     ();
    bool                            UI_ConsoleWipeRect                      (double left, double top, double right, double bottom, double pad = 8.0);
    int                             UI_RecsHitTest                          (int screen_x, int screen_y);
    bool                            UI_AlignHeaderStatuses                  ();
    bool                            UI_UpdatePreviewOverlays                ();
    bool                            UI_DrawPreviewOverlays                  ();
    bool                            UI_UpdateStatus                         ();
    bool                            UI_UpdateTransportChrome                ();
    bool                            UI_UpdateTimeline                       ();
    bool                            UI_UpdateRecordingsRows                 ();
    bool                            UI_PaintRecordingsRowBackgrounds        (GRP2DCANVAS* canvas);
    bool                            UI_ApplyRecordingsSelectionChrome       ();
    bool                            UI_SetText                              (XCHAR* name, XCHAR* value);
    bool                            BlitScaled                              (GRP2DCANVAS* canvas, UI_ELEMENT* target, GRPBITMAP* source, GRPBITMAP*& scaledcache);
    bool                            Preview_CaptureSlots                    ();
    bool                            Preview_FitElementToSource              (UI_ELEMENT* el, double slot_x, double slot_y, double slot_w, double slot_h, int src_w, int src_h);
    bool                            Preview_RestoreSlot                     (UI_ELEMENT* el, double slot_x, double slot_y, double slot_w, double slot_h);

    bool                            Camera_Enum                             ();
    bool                            Camera_SyncDeviceList                   (bool* listchanged = NULL);
    bool                            Camera_ResolveSelectedFromList          ();
    bool                            Camera_SelectedStillPresent             ();
    bool                            Camera_PickFallbackDevice               ();
    bool                            Camera_HotplugUpdate                    ();
    bool                            Camera_OpenSelected                     ();
    bool                            Camera_TryPickOpenMenuOption            (int design_x, int design_y);
    bool                            Camera_ApplyPickedComboItem             ();
    bool                            Camera_Close                            ();
    bool                            Camera_UpdatePreview                    (GRP2DCANVAS* canvas);
    bool                            Camera_LoadFrameBitmap                  (DIOCAMERAFRAME& frame);
    XDWORD                          Camera_GetCaptureFPS                    ();
    XDWORD                          Camera_GetCaptureWidth                  ();
    XDWORD                          Camera_GetCaptureHeight                 ();
    int                             Camera_GetCaptureOrientCCW              ();
    XCHAR*                          Camera_ResolutionClassLabel             (XDWORD width, XDWORD height);
    bool                            Camera_FormatResolutionLabel            (XDWORD width, XDWORD height, XSTRING& out);
    bool                            Camera_CollectResolutions               (XVECTOR<DIOCAMERARESOLUTION*>& resolutions);
    bool                            Camera_RefreshResolutionCombo           ();
    bool                            Camera_ApplyPickedResolution            ();
    bool                            Camera_CycleFPS                         ();
    bool                            Camera_CycleOrientation                 ();
    bool                            Camera_PersistCaptureCFG                ();
    bool                            Camera_UpdateCaptureChrome              ();
    bool                            Camera_StartRecord                      ();
    bool                            Camera_StopRecord                       ();
    bool                            Camera_UpdateRecord                     ();
    bool                            Camera_MarkFrameAlive                   ();
    bool                            Camera_IsStreamStalled                  ();

    bool                            Videos_RefreshList                      ();
    bool                            Videos_OpenSelected                     ();
    bool                            Videos_OpenIndex                        (XDWORD index);
    bool                            Videos_Close                            ();
    bool                            Videos_UpdatePlayback                   (GRP2DCANVAS* canvas);
    bool                            Videos_Play                             ();
    bool                            Videos_Pause                            ();
    bool                            Videos_Stop                             ();
    bool                            Videos_SeekRelative                     (int seconds);
    bool                            Videos_SelectRelative                   (int delta);

    bool                            BuildRecordFileName                     (XPATH& outpath);
    bool                            FormatTimeMMSS                          (XDWORD frames, XDWORD fps, XSTRING& out);
    bool                            FormatFileSize                          (XQWORD bytes, XSTRING& out);
    bool                            ParseVideoFileMeta                      (XCHAR* filename, XSTRING& fecha, XSTRING& hora, XSTRING& size);

    void                            HandleEvent_UserInterface               (UI_XEVENT* event);
    void                            HandleEvent_Graphics                    (GRPXEVENT* event);
    void                            HandleEvent                             (XEVENT* xevent);
    
    void                            Clean                                   ();

    XTIMER*                         xtimer;
    XTIMER*                         camera_hotplug_timer;
    XTIMER*                         camera_frame_timer;
    XTIMER*                         record_timer;           // wall clock while recording (pace MP4 frames)

    INPBUTTON*                      button[UI_VIDEO_BUTTON_MAX];
    INPCURSOR*                      cursor;

    bool                            exitapp;

    UI_ELEMENT_COMBO*               combo_cameras;
    UI_ELEMENT_COMBO*               combo_cam_res;
    UI_ELEMENT_COMBO*               combo_videos;
    UI_ELEMENT*                     preview_camera;
    UI_ELEMENT_VIDEO*               preview_playback;
    UI_ELEMENT_PROGRESSBAR*         play_progress;
    UI_ELEMENT_CONSOLE*             log_console;
    bool                            console_expanded;
    double                          console_foot_y;
    int                             console_gap_cleanup_frames;
    UI_ELEMENT*                     btn_view_exit;
    UI_VIDEO_ENLARGEMODE            enlarge_mode;
    // Authored panel AABBs (EdgeBottom y) restored when leaving enlarge mode.
    double                          panel_live_x;
    double                          panel_live_y;
    double                          panel_live_w;
    double                          panel_live_h;
    double                          panel_play_x;
    double                          panel_play_y;
    double                          panel_play_w;
    double                          panel_play_h;
    double                          panel_live_border;
    double                          panel_play_border;
    XDWORD                          panel_live_round;
    XDWORD                          panel_play_round;
    // Authored preview slots (copied after Preview_CaptureSlots).
    double                          cam_slot_normal_x;
    double                          cam_slot_normal_y;
    double                          cam_slot_normal_w;
    double                          cam_slot_normal_h;
    double                          play_slot_normal_x;
    double                          play_slot_normal_y;
    double                          play_slot_normal_w;
    double                          play_slot_normal_h;
    UI_ELEMENT*                     rec_rows[UI_VIDEO_REC_ROWS];
    int                             recs_preselect;   // hover index (-1 = none); UI_System-style preselect

    DIOCAMERAENUMDEVICES*           cameraenum;
    DIOCAMERA*                      camera;
    XSTRING                         cameraselectedid;
    XSTRING                         cameraselectedname;
    XSTRING                         camera_list_fingerprint;
    bool                            camera_combo_refresh_pending; // enum changed while dropdown open — apply after close
    bool                            camera_stream_stalled;
    bool                            camera_user_selected;   // true after combo pick; still allow failover if gone
    bool                            cameras_menu_was_open;  // edge-detect menu close → force preview wipe
    int                             camera_menu_cleanup_frames;
    GRPBITMAP*                      camerabmp;
    GRPBITMAP*                      camerapreviewbmp;
    XQWORD                          cameralastseq;
    XDWORD                          camerawidth;
    XDWORD                          cameraheight;
    int                             camera_orient_ccw;   // extra 0/90/180/270 after MF (USB portrait → 90)
    // Last blit rect (screen top-left + size) for overlays on the image.
    double                          cam_img_x;
    double                          cam_img_y;
    double                          cam_img_w;
    double                          cam_img_h;
    // Authored max slots (EdgeBottom y); preview elements shrink to fitted video inside these.
    double                          cam_slot_x;
    double                          cam_slot_y;
    double                          cam_slot_w;
    double                          cam_slot_h;

    GRPVIDEOFILE*                   recordfile;
    bool                            recording;
    XQWORD                          record_next_ms;         // next media time slot to stamp (1/fps pacing)

    XVECTOR<XSTRING*>               videofiles;
    XDWORD                          videoselected;
    double                          play_img_x;
    double                          play_img_y;
    double                          play_img_w;
    double                          play_img_h;
    double                          play_slot_x;
    double                          play_slot_y;
    double                          play_slot_w;
    double                          play_slot_h;
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/




