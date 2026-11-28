/*---------------------------------------------------------*\
| GK104UnifiedDetect.cpp                                    |
| VID 1EA7 PID 0907 IF1: OP_INFO probe → GK-CFG vs Skyloong  |
\*---------------------------------------------------------*/

#include <chrono>
#include <cstring>
#include <hidapi.h>
#include "DetectionManager.h"
#include "GK104HidProbe.h"
#include "GK104GkcfgController.h"
#include "RGBController_GK104Gkcfg.h"
#include "SkyloongGK104ProController.h"
#include "RGBController_SkyloongGK104Pro.h"

#define GK104_KEYBOARD_VID  0x1EA7
#define GK104_KEYBOARD_PID  0x0907
#define GK104_VENDOR_IF     1

static uint16_t pack_info_crc(uint8_t *f)
{
    uint16_t crc = 0xFFFF;
    for(int i = 0; i < 64; i++)
    {
        uint8_t b = (i == 56 || i == 57) ? 0 : f[i];
        crc ^= (uint16_t)b << 8;
        for(int k = 0; k < 8; k++)
            crc = (crc & 0x8000) ? (uint16_t)((crc << 1) ^ 0x1021) : (uint16_t)(crc << 1);
    }
    return crc;
}

static bool probe_gkcfg(hid_device *dev)
{
    uint8_t req[65];
    uint8_t rsp[64];
    uint16_t c;

    memset(req, 0, sizeof(req));
    req[0] = 0;
    {
        uint8_t *f = &req[1];
        f[0] = 1;
        f[1] = 0x01;
        f[2] = 0;
        c = pack_info_crc(f);
        f[56] = (uint8_t)(c & 0xFF);
        f[57] = (uint8_t)(c >> 8);
    }

    if(hid_write(dev, req, sizeof(req)) < 0)
    {
        if(hid_write(dev, &req[1], 64) < 0)
            return false;
    }

    int got = hid_read_timeout(dev, rsp, sizeof(rsp), 250);
    if(got < 64)
        return false;

    return Gk104ClassifyInfoFrame(rsp, (size_t)got) == GK104_DETECT_GKCFG;
}

DetectedControllers DetectSkyloongGK104Pro(hid_device_info* info, const std::string& name)
{
    DetectedControllers detected_controllers;
    hid_device*         dev;

    dev = hid_open_path(info->path);
    if(!dev)
        return detected_controllers;

    if(probe_gkcfg(dev))
    {
        GK104GkcfgController* controller = new GK104GkcfgController(dev, info->path, name);
        RGBController_GK104Gkcfg* rgb = new RGBController_GK104Gkcfg(controller);
        detected_controllers.push_back(rgb);
        return detected_controllers;
    }

    SkyloongGK104ProController*     controller      = new SkyloongGK104ProController(dev, info->path, name);
    RGBController_SkyloongGK104Pro* rgb_controller  = new RGBController_SkyloongGK104Pro(controller);
    detected_controllers.push_back(rgb_controller);

    return detected_controllers;
}

REGISTER_HID_DETECTOR_I("GK104 / Skyloong GK104 Pro", DetectSkyloongGK104Pro, GK104_KEYBOARD_VID, GK104_KEYBOARD_PID, GK104_VENDOR_IF);