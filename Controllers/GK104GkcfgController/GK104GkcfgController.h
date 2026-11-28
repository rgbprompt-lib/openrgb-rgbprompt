#pragma once

#include <string>
#include <vector>
#include <hidapi.h>
#include "RGBController.h"

#define GKCFG_FRAME_SIZE            64
#define GKCFG_PAYLOAD_MAX           48
#define GK104_HOST_RGB_BYTES        396

class GK104GkcfgController
{
public:
    GK104GkcfgController(hid_device* dev_handle, const char* path, std::string dev_name);
    ~GK104GkcfgController();

    std::string     GetDeviceLocation();
    std::string     GetDeviceName();

    void            SendHostRgbFrame(std::vector<RGBColor> colors, std::vector<led> *leds);
    void            EndHostRgbSession();

private:
    hid_device*     dev;
    std::string     location;
    std::string     name;
    bool            session_active;
    uint8_t         seq;

    uint16_t        FrameCrc(const uint8_t *frame);
    bool            SendFrame(uint8_t op, uint16_t offset, const uint8_t *payload, uint8_t payload_len);
    void            PackHostBuffer(const std::vector<RGBColor> &colors, const std::vector<led> &leds, uint8_t *out);
};
