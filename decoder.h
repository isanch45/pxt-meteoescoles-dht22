#pragma once
#include <stdint.h>

namespace dht22detail {
// Return packed tenths, or a negative diagnostic status.
static int decode(const uint8_t *s, unsigned n) {
    uint16_t lengths[100];
    uint8_t levels[100];
    unsigned runs = 0, start = 0;
    if (!n) return -1;
    for (unsigned i = 1; i < n && runs < 100; ++i) {
        if (s[i] != s[start]) {
            levels[runs] = s[start]; lengths[runs++] = i - start;
            start = i;
        }
    }
    // Only completed runs are recorded; a truncated last bit is rejected.
    bool header = false, frame = false, checksum = false;
    for (unsigned k = 0; k < 6 && k + 1 < runs; ++k) {
        if (levels[k] != 0) continue;
        unsigned ref = lengths[k], ack = lengths[k+1];
        if (ref < 8 || ack * 100 < ref * 65 || ack * 100 > ref * 140) continue;
        header = true;
        if (k + 81 >= runs) continue;
        uint8_t data[5] = {0,0,0,0,0};
        bool ok = true;
        for (unsigned bit=0; bit<40; ++bit) {
            unsigned j = k + 2 + bit * 2;
            unsigned lo=lengths[j], hi=lengths[j+1];
            if (lo*100 < ref*35 || lo*100 > ref*95 ||
                hi*100 < ref*15 || hi*100 > ref*120) { ok=false; break; }
            // Reject ambiguous pulse widths around the nominal threshold.
            if (hi*100 > ref*48 && hi*100 < ref*62) { ok=false; break; }
            data[bit/8] = (uint8_t)((data[bit/8]<<1) | (hi*100 >= ref*62));
        }
        if (!ok) continue;
        frame = true;
        if ((uint8_t)(data[0]+data[1]+data[2]+data[3]) != data[4]) continue;
        checksum = true;
        int h=(data[0]<<8)|data[1];
        int t=((data[2]&127)<<8)|data[3];
        if (data[2]&128) t=-t;
        if (h>1000 || t< -400 || t>800) continue;
        return (t+400)*1024+h;
    }
    if (checksum) return -4;
    if (frame) return -3;
    if (header) return -2;
    return -1;
}
}
