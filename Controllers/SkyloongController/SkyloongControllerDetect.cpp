/*---------------------------------------------------------*\
| SkyloongControllerDetect.cpp                              |
|                                                           |
|   Detector for Skyloong Keyboards                         |
|                                                           |
|   Givo (givowo)                               30 Jun 2024 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include <hidapi.h>
#include "DetectionManager.h"
#include "SkyloongGK104ProController.h"
#include "RGBController_SkyloongGK104Pro.h"

/*---------------------------------------------------------*\
| Keyboard product IDs                                      |
\*---------------------------------------------------------*/
#define SKYLOONG_KEYBOARD_VID           0x1EA7
#define SKYLOONG_GK104_PRO_PID          0x0907
#define SKYLOONG_GK104_PRO_I            1

/* DetectSkyloongGK104Pro + REGISTER live in GK104UnifiedDetect.cpp */
