/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UI_CameraMonitor_CFG.h
*
* @class      UI_CAMERAMONITOR_CFG
* @brief      GEN UI Camera Monitor Config Example class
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
*---------------------------------------------------------------------------------------------------------------------*/

#pragma once

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "APPFlowCFG.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define UI_CAMERAMONITORCFG_SECTIONGENERAL                      NL("general")

#define UI_CAMERAMONITORCFG_SECTION_CAPTURE                     NL("capture")
#define UI_CAMERAMONITORCFG_CAPTURE_FPS                         NL("fps")
#define UI_CAMERAMONITORCFG_CAPTURE_ORIENT_CCW                  NL("orient_ccw")
#define UI_CAMERAMONITORCFG_CAPTURE_WIDTH                       NL("width")
#define UI_CAMERAMONITORCFG_CAPTURE_HEIGHT                      NL("height")
#define UI_CAMERAMONITORCFG_CAPTURE_ALLRESOLUTIONS              NL("allresolutions")

// Optional capture clipping (ROI): when enabled, the camera output behaves as if only that ROI was captured.
// Coordinates are expressed in raw camera pixels (before UI rotation).
#define UI_CAMERAMONITORCFG_CAPTURE_CLIP_ENABLE                 NL("clip_enable")
#define UI_CAMERAMONITORCFG_CAPTURE_CLIP_X                      NL("clip_x")
#define UI_CAMERAMONITORCFG_CAPTURE_CLIP_Y                      NL("clip_y")
#define UI_CAMERAMONITORCFG_CAPTURE_CLIP_WIDTH                  NL("clip_width")
#define UI_CAMERAMONITORCFG_CAPTURE_CLIP_HEIGHT                 NL("clip_height")

#define UI_CAMERAMONITORCFG_CAPTURE_FPS_DEFAULT                 15
#define UI_CAMERAMONITORCFG_CAPTURE_ORIENT_DEFAULT              0
#define UI_CAMERAMONITORCFG_CAPTURE_WIDTH_DEFAULT               640
#define UI_CAMERAMONITORCFG_CAPTURE_HEIGHT_DEFAULT              480
#define UI_CAMERAMONITORCFG_CAPTURE_ALLRESOLUTIONS_DEFAULT      false

#define UI_CAMERAMONITORCFG_CAPTURE_CLIP_ENABLE_DEFAULT         false
#define UI_CAMERAMONITORCFG_CAPTURE_CLIP_X_DEFAULT              0
#define UI_CAMERAMONITORCFG_CAPTURE_CLIP_Y_DEFAULT              0
#define UI_CAMERAMONITORCFG_CAPTURE_CLIP_WIDTH_DEFAULT          0
#define UI_CAMERAMONITORCFG_CAPTURE_CLIP_HEIGHT_DEFAULT         0

#ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
#define UI_CAMERAMONITORCFG_SECTION_MOTION                      NL("motion")
#define UI_CAMERAMONITORCFG_MOTION_ENABLE                       NL("enable")
#define UI_CAMERAMONITORCFG_MOTION_INTERVAL_MS                  NL("interval_ms")
#define UI_CAMERAMONITORCFG_MOTION_DOWNSCALE_WIDTH              NL("downscale_width")
#define UI_CAMERAMONITORCFG_MOTION_SENSITIVITY                  NL("sensitivity")
#define UI_CAMERAMONITORCFG_MOTION_MIN_CHANGED                  NL("min_changed")
#define UI_CAMERAMONITORCFG_MOTION_COOLDOWN_MS                  NL("cooldown_ms")
#define UI_CAMERAMONITORCFG_MOTION_STARTUP_IGNORE_MS            NL("startup_ignore_ms")
#define UI_CAMERAMONITORCFG_MOTION_RECORD_ON_DETECT             NL("record_on_detect")
#define UI_CAMERAMONITORCFG_MOTION_RECORD_DURATION_SEC          NL("record_duration_sec")

#define UI_CAMERAMONITORCFG_MOTION_ENABLE_DEFAULT               false
#define UI_CAMERAMONITORCFG_MOTION_INTERVAL_MS_DEFAULT          250
#define UI_CAMERAMONITORCFG_MOTION_DOWNSCALE_WIDTH_DEFAULT      160
#define UI_CAMERAMONITORCFG_MOTION_SENSITIVITY_DEFAULT          40
#define UI_CAMERAMONITORCFG_MOTION_MIN_CHANGED_DEFAULT          0.02f
#define UI_CAMERAMONITORCFG_MOTION_COOLDOWN_MS_DEFAULT          5000
#define UI_CAMERAMONITORCFG_MOTION_STARTUP_IGNORE_MS_DEFAULT    5000
#define UI_CAMERAMONITORCFG_MOTION_RECORD_ON_DETECT_DEFAULT     false
#define UI_CAMERAMONITORCFG_MOTION_RECORD_DURATION_SEC_DEFAULT  180
#endif

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class UI_CAMERAMONITOR_CFG : public APPFLOWCFG
{
  public:

    static bool                     GetIsInstanced                          ();
    static UI_CAMERAMONITOR_CFG&    GetInstance                             (bool ini = true);
    static bool                     DelInstance                             ();

    bool                            DoVariableMapping                       ();
    bool                            DoDefault                               ();

    int                             GetCaptureFPS                           ();
    void                            SetCaptureFPS                           (int fps);

    int                             GetCaptureOrientCCW                     ();
    void                            SetCaptureOrientCCW                     (int degrees_ccw);

    int                             GetCaptureWidth                         ();
    void                            SetCaptureWidth                         (int width);

    int                             GetCaptureHeight                        ();
    void                            SetCaptureHeight                        (int height);

    bool                            GetCaptureAllResolutions                ();
    void                            SetCaptureAllResolutions                (bool enable);

    bool                            GetCaptureClipEnable                    ();
    void                            SetCaptureClipEnable                    (bool enable);

    int                             GetCaptureClipX                         ();
    void                            SetCaptureClipX                         (int x);

    int                             GetCaptureClipY                         ();
    void                            SetCaptureClipY                         (int y);

    int                             GetCaptureClipWidth                     ();
    void                            SetCaptureClipWidth                     (int width);

    int                             GetCaptureClipHeight                    ();
    void                            SetCaptureClipHeight                    (int height);

    #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
    bool                            GetMotionEnable                         ();
    void                            SetMotionEnable                         (bool enable);

    int                             GetMotionIntervalMs                     ();
    void                            SetMotionIntervalMs                     (int ms);

    int                             GetMotionDownscaleWidth                 ();
    void                            SetMotionDownscaleWidth                 (int width);

    int                             GetMotionSensitivity                    ();
    void                            SetMotionSensitivity                    (int sensitivity);

    float                           GetMotionMinChanged                     ();
    void                            SetMotionMinChanged                     (float ratio);

    int                             GetMotionCooldownMs                     ();
    void                            SetMotionCooldownMs                     (int ms);

    int                             GetMotionStartupIgnoreMs                ();
    void                            SetMotionStartupIgnoreMs                (int ms);

    bool                            GetMotionRecordOnDetect                 ();
    void                            SetMotionRecordOnDetect                 (bool enable);

    int                             GetMotionRecordDurationSec              ();
    void                            SetMotionRecordDurationSec              (int seconds);

    bool                            NormalizeMotionValues                   ();
    #endif

    bool                            NormalizeCaptureValues                  ();

  private:

                                    UI_CAMERAMONITOR_CFG                    (XCHAR* namefile);
                                    UI_CAMERAMONITOR_CFG                    (UI_CAMERAMONITOR_CFG const&);
    virtual                        ~UI_CAMERAMONITOR_CFG                    ();

    void                            operator =                              (UI_CAMERAMONITOR_CFG const&);

    void                            Clean                                   ();

    static UI_CAMERAMONITOR_CFG*    instance;

    int                             capture_fps;                // 10..30 step 5
    int                             capture_orient_ccw;         // 0/90/180/270 — same for all cameras (0 = landscape)
    int                             capture_width;              // preferred capture width
    int                             capture_height;             // preferred capture height
    bool                            capture_allresolutions;     // ini-only: merge common presets into res combo

    bool                            capture_clip_enable;        // capture clipping (ROI)
    int                             capture_clip_x;             // raw camera x
    int                             capture_clip_y;             // raw camera y
    int                             capture_clip_width;         // ROI width (output when enabled)
    int                             capture_clip_height;        // ROI height (output when enabled)

    #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
    bool                            motion_enable;              // surveillance analyzer armed when camera is live
    int                             motion_interval_ms;         // analysis interval
    int                             motion_downscale_width;     // analyzer max width
    int                             motion_sensitivity;         // 0..100
    float                           motion_min_changed;         // 0..1 changed-pixel ratio
    int                             motion_cooldown_ms;         // anti-retrigger
    int                             motion_startup_ignore_ms;   // ignore motion after arm (AF settle)
    bool                            motion_record_on_detect;    // start recording when motion fires
    int                             motion_record_duration_sec; // clip length; 0 = unlimited
    #endif
};



/*---- INLINE FUNCTIONS ----------------------------------------------------------------------------------------------*/


