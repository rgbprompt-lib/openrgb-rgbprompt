#pragma once

#include <cstddef>
#include <cstdint>

enum Gk104DetectKind : int
{
    GK104_DETECT_UNKNOWN = 0,
    GK104_DETECT_GKCFG   = 1,
    GK104_DETECT_SKYLOONG = 2,
};

static constexpr uint32_t GKCFG_MODEL_ID_LE = 0x27260108u;

Gk104DetectKind Gk104ClassifyInfoFrame(const uint8_t *frame, std::size_t len);