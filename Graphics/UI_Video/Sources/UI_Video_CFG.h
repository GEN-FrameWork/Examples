/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UI_Video_CFG.h
*
* @class      UI_VIDEO_CFG
* @brief      GEN UI Video Config Example class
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

#define UI_VIDEOCFG_SECTIONGENERAL              NL("general")

#define UI_VIDEOCFG_SECTION_CAPTURE             NL("capture")
#define UI_VIDEOCFG_CAPTURE_FPS                 NL("fps")
#define UI_VIDEOCFG_CAPTURE_ORIENT_CCW          NL("orient_ccw")
#define UI_VIDEOCFG_CAPTURE_WIDTH               NL("width")
#define UI_VIDEOCFG_CAPTURE_HEIGHT              NL("height")
#define UI_VIDEOCFG_CAPTURE_ALLRESOLUTIONS      NL("allresolutions")

#define UI_VIDEOCFG_CAPTURE_FPS_DEFAULT         15
#define UI_VIDEOCFG_CAPTURE_ORIENT_DEFAULT      0
#define UI_VIDEOCFG_CAPTURE_WIDTH_DEFAULT       640
#define UI_VIDEOCFG_CAPTURE_HEIGHT_DEFAULT      480
#define UI_VIDEOCFG_CAPTURE_ALLRESOLUTIONS_DEFAULT  false

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class UI_VIDEO_CFG : public APPFLOWCFG
{
  public:

    static bool                     GetIsInstanced                          ();
    static UI_VIDEO_CFG&            GetInstance                             (bool ini = true);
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

    bool                            NormalizeCaptureValues                  ();

  private:

                                    UI_VIDEO_CFG                            (XCHAR* namefile);
                                    UI_VIDEO_CFG                            (UI_VIDEO_CFG const&);
    virtual                        ~UI_VIDEO_CFG                            ();

    void                            operator =                              (UI_VIDEO_CFG const&);

    void                            Clean                                   ();

    static UI_VIDEO_CFG*            instance;

    int                             capture_fps;            // 10..30 step 5
    int                             capture_orient_ccw;     // 0/90/180/270 — same for all cameras (0 = landscape)
    int                             capture_width;          // preferred capture width
    int                             capture_height;         // preferred capture height
    bool                            capture_allresolutions; // ini-only: merge common presets into res combo
};



/*---- INLINE FUNCTIONS ----------------------------------------------------------------------------------------------*/


