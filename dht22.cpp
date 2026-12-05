#include "pxt.h"
#include "decoder.h"

namespace meteoescolesNative {
#if MICROBIT_CODAL
static uint8_t samples[8000];
static bool busy = false;

// Edge connector pin -> nRF52833 GPIO number (port 1 starts at 32).
static int gpioNumber(int edge) {
    switch (edge) {
        case 0: return 2;  case 1: return 3;  case 2: return 4;
        case 8: return 10; case 9: return 9; case 12: return 12;
        case 13: return 17; case 14: return 1; case 15: return 13;
        case 16: return 34;
        default: return -1;
    }
}

// Same continuous sampling approach as the working MicroPython ARM prototype.
static void capture(volatile uint32_t *in, unsigned shift,
                    volatile uint32_t *cnf, unsigned pull) {
    uint32_t irq, v, delay;
    uint8_t *out=samples;
    unsigned count=sizeof(samples);
    asm volatile("mrs %0, primask\n cpsid i" : "=r"(irq) :: "memory");
    *cnf=pull; // Release DATA to input, with optional internal pull-up.
    asm volatile(
        "1:\n"
        "ldr %[v], [%[in]]\n"
        "lsr.w %[v], %[v], %[shift]\n"
        "and.w %[v], %[v], #1\n"
        "strb %[v], [%[out]]\n"
        "adds.w %[out], %[out], #1\n"
        "mov.w %[delay], #32\n"
        "2:\n"
        "subs.w %[delay], %[delay], #1\n"
        "bne 2b\n"
        "subs.w %[count], %[count], #1\n"
        "bne 1b\n"
        : [out] "+&r"(out), [count] "+&r"(count),
          [v] "=&r"(v), [delay] "=&r"(delay)
        : [in] "r"(in), [shift] "r"(shift)
        : "cc", "memory");
    asm volatile("msr primask, %0" :: "r"(irq) : "memory");
}
#endif

//% blockHidden=1
int readRaw(int edge, bool pullUp) {
#if MICROBIT_CODAL
    int g=gpioNumber(edge);
    if (g<0) return -6;
    if (busy) return -7;
    busy=true;
    // GPIO register offsets in Nordic nRF52833 product specification.
    uintptr_t base=(g<32)?0x50000000u:0x50000300u;
    unsigned bit=(unsigned)g&31u;
    volatile uint32_t *outclr=(volatile uint32_t *)(base+0x50c);
    volatile uint32_t *in=(volatile uint32_t *)(base+0x510);
    volatile uint32_t *cnf=(volatile uint32_t *)(base+0x700+4*bit);
    // Reserve DATA exclusively for this extension; do not use other pin blocks.
    *outclr=1u<<bit;
    *cnf=1; // Output low; input buffer connected, standard drive.
    fiber_sleep(2);
    capture(in,bit,cnf,pullUp?12u:0u);
    int result=dht22detail::decode(samples,sizeof(samples));
    busy=false;
    return result;
#else
    return -5; // No register access on micro:bit V1.
#endif
}
}
