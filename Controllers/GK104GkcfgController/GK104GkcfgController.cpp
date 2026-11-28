#include <cstring>
#include "GK104GkcfgController.h"

#define OP_RGB_BEGIN  0x28
#define OP_RGB_DATA   0x29
#define OP_RGB_COMMIT 0x2A
#define OP_RGB_END    0x2B
#define OP_RGB_PING   0x2C

GK104GkcfgController::GK104GkcfgController(hid_device* dev_handle, const char* path, std::string dev_name)
{
    dev                 = dev_handle;
    location            = path;
    name                = dev_name;
    session_active      = false;
    seq                 = 0;
}

GK104GkcfgController::~GK104GkcfgController()
{
    EndHostRgbSession();
    hid_close(dev);
}

std::string GK104GkcfgController::GetDeviceLocation()
{
    return("HID: " + location);
}

std::string GK104GkcfgController::GetDeviceName()
{
    return(name);
}

uint16_t GK104GkcfgController::FrameCrc(const uint8_t *frame)
{
    uint16_t crc = 0xFFFF;

    for(int i = 0; i < GKCFG_FRAME_SIZE; i++)
    {
        uint8_t b = (i == 56 || i == 57) ? 0 : frame[i];
        crc ^= (uint16_t)b << 8;
        for(int k = 0; k < 8; k++)
            crc = (crc & 0x8000) ? (uint16_t)((crc << 1) ^ 0x1021) : (uint16_t)(crc << 1);
    }
    return crc;
}

bool GK104GkcfgController::SendFrame(uint8_t op, uint16_t offset, const uint8_t *payload, uint8_t payload_len)
{
    uint8_t frame[GKCFG_FRAME_SIZE];
    uint8_t out[65];
    uint16_t crc;
    int wr;

    memset(frame, 0, sizeof(frame));
    frame[0] = 1;
    frame[1] = op;
    frame[2] = seq++;
    frame[4] = (uint8_t)(offset & 0xFF);
    frame[5] = (uint8_t)(offset >> 8);
    frame[6] = payload_len;
    if(payload_len && payload)
        memcpy(&frame[8], payload, payload_len);
    crc = FrameCrc(frame);
    frame[56] = (uint8_t)(crc & 0xFF);
    frame[57] = (uint8_t)(crc >> 8);

    out[0] = 0;
    memcpy(&out[1], frame, GKCFG_FRAME_SIZE);
    wr = hid_write(dev, out, (size_t)(1 + GKCFG_FRAME_SIZE));
    if(wr < 0)
        wr = hid_write(dev, frame, GKCFG_FRAME_SIZE);
    return wr >= 0;
}

void GK104GkcfgController::PackHostBuffer(const std::vector<RGBColor> &colors, const std::vector<led> &leds, uint8_t *out)
{
    memset(out, 0, GK104_HOST_RGB_BYTES);
    for(size_t i = 0; i < colors.size() && i < leds.size(); i++)
    {
        unsigned slot = leds[i].value;
        if(slot >= 132)
            continue;
        unsigned base = slot * 3;
        out[base + 0] = RGBGetRValue(colors[i]);
        out[base + 1] = RGBGetGValue(colors[i]);
        out[base + 2] = RGBGetBValue(colors[i]);
    }
}

void GK104GkcfgController::SendHostRgbFrame(std::vector<RGBColor> colors, std::vector<led> *leds)
{
    uint8_t packed[GK104_HOST_RGB_BYTES];
    uint16_t offset = 0;

    if(!leds)
        return;

    PackHostBuffer(colors, *leds, packed);

    {
        uint8_t begin_pl[2] = { (uint8_t)(GK104_HOST_RGB_BYTES & 0xFF), (uint8_t)(GK104_HOST_RGB_BYTES >> 8) };
        if(!SendFrame(OP_RGB_BEGIN, 0, begin_pl, 2))
            return;
        session_active = true;
    }

    while(offset < GK104_HOST_RGB_BYTES)
    {
        uint8_t chunk = (uint8_t)((GK104_HOST_RGB_BYTES - offset) > GKCFG_PAYLOAD_MAX ? GKCFG_PAYLOAD_MAX : (GK104_HOST_RGB_BYTES - offset));
        if(!SendFrame(OP_RGB_DATA, offset, packed + offset, chunk))
            return;
        offset = (uint16_t)(offset + chunk);
    }

    SendFrame(OP_RGB_COMMIT, 0, nullptr, 0);
    SendFrame(OP_RGB_PING, 0, nullptr, 0);
}

void GK104GkcfgController::EndHostRgbSession()
{
    if(!session_active)
        return;
    SendFrame(OP_RGB_END, 0, nullptr, 0);
    session_active = false;
}
