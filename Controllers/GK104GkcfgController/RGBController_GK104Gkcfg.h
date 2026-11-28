/*---------------------------------------------------------*\
| RGBController_GK104Gkcfg.h                          |
|                                                           |
|   RGBController for GK104 GK-CFG                    |
|                                                           |
|   Givo (givowo)                               30 Jun 2024 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include "RGBController.h"
#include "GK104GkcfgController.h"

#define BRIGHTNESS_MIN      0
#define BRIGHTNESS_MAX      127

class RGBController_GK104Gkcfg : public RGBController
{
public:
    RGBController_GK104Gkcfg(GK104GkcfgController* controller_ptr);
    ~RGBController_GK104Gkcfg();

    void        SetupZones();

    void        DeviceUpdateLEDs();
    void        DeviceUpdateZoneLEDs(int zone);
    void        DeviceUpdateSingleLED(int led);

    void        DeviceUpdateMode();

private:
    GK104GkcfgController*   controller;
};
