#include "GK104HidProbe.h"
#include <cstring>

static uint16_t FrameCrc(const uint8_t *frame)
{
    uint16_t crc = 0xFFFF;
    for(int i = 0; i < 64; i++)
    {
        uint8_t b = (i == 56 || i == 57) ? 0 : frame[i];
        crc ^= (uint16_t)b << 8;
        for(int k = 0; k < 8; k++)
            crc = (crc & 0x8000) ? (uint16_t)((crc << 1) ^ 0x1021) : (uint16_t)(crc << 1);
    }
    return crc;
}

Gk104DetectKind Gk104ClassifyInfoFrame(const uint8_t *frame, std::size_t len)
{
    uint32_t model;
    uint16_t crc;

    if(!frame || len < 64)
        return GK104_DETECT_UNKNOWN;

    crc = (uint16_t)(frame[56] | (frame[57] << 8));
    if(FrameCrc(frame) != crc)
        return GK104_DETECT_UNKNOWN;

    if(frame[0] != 1 || frame[1] != 0x81 || frame[7] != 0)
        return GK104_DETECT_UNKNOWN;

    if(frame[6] < 4)
        return GK104_DETECT_UNKNOWN;

    model = (uint32_t)frame[8]
          | ((uint32_t)frame[9] << 8)
          | ((uint32_t)frame[10] << 16)
          | ((uint32_t)frame[11] << 24);

    if(model == GKCFG_MODEL_ID_LE && frame[6] >= 7 && frame[14] >= 1)
        return GK104_DETECT_GKCFG;

    return GK104_DETECT_SKYLOONG;
}