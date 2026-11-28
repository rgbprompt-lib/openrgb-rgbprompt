/*---------------------------------------------------------*\
| GK104GkcfgControllerDetect.cpp                            |
|   GK104 vendor HID (VID 1EA7 PID 0907 IF1) GK-CFG RGB     |
\*---------------------------------------------------------*/

#include "DetectionManager.h"
#include "GK104GkcfgController.h"
#include "RGBController_GK104Gkcfg.h"

#define GK104_KEYBOARD_VID  0x1EA7
#define GK104_KEYBOARD_PID  0x0907
#define GK104_VENDOR_IF     1

DetectedControllers DetectGK104Gkcfg(hid_device_info* info, const std::string& name)
{
    DetectedControllers detected_controllers;

    hid_device* dev = hid_open_path(info->path);
    if(dev)
    {
        GK104GkcfgController* controller = new GK104GkcfgController(dev, info->path, name);
        RGBController_GK104Gkcfg* rgb_controller = new RGBController_GK104Gkcfg(controller);
        detected_controllers.push_back(rgb_controller);
    }

    return detected_controllers;
}

/* Detector registered in SkyloongController/GK104UnifiedDetect.cpp (OP_INFO probe). */
