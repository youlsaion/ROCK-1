/* SPDX-License-Identifier: GPL-3.0-only */
/* The frames the FM-1 sends the editor (web/editor): built here, away from the hardware, so a host test (tests/host/dxproto_test.c) can check their sizes and
 * bytes. Every frame is F0 7D 50 kind ... F7 with 7-bit data, and none is longer than PX_FRAME_MAX: the buffer the caller builds it in. */
#pragma once
#include <stdint.h>

#define PX_FRAME_MAX 144u  /* Shared with backup frames. */

/* kind 51: parameters first .. first + n - 1 (n <= 24): their values + 8192, each as two 7-bit bytes */
static inline uint32_t px_build_dump(uint8_t *f, uint32_t first, const int32_t *v, uint32_t n)
{
    uint32_t k, o = 0;
    f[o++] = 0xF0, f[o++] = 0x7D, f[o++] = 0x50, f[o++] = 0x51;
    f[o++] = (uint8_t)((first >> 7) & 0x7Fu), f[o++] = (uint8_t)(first & 0x7Fu), f[o++] = (uint8_t)n;
    for (k = 0; k < n; k++) {
        const uint32_t u = (uint32_t)(v[k] + 8192) & 0x3FFFu;
        f[o++] = (uint8_t)(u >> 7), f[o++] = (uint8_t)(u & 0x7Fu);
    }
    f[o++] = 0xF7;
    return o;
}
