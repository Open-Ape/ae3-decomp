#include "common.h"

typedef struct {
    u8 reserved0[0x12c];
    int invalidCode;
    u8 reserved130[0x6f8];
    int ipuPending, ipuCommand;
    u8 reserved830[0x18];
    u32 bitWindow;
    int bitCount;
} Decoder;

void mpeg_waitIpuIdle_picture(Decoder *);
u64 _sceMpegWaitIpuIdle64(Decoder *);
u32 _sceMpegNextBit(Decoder *, int);

static inline int decodeCode(Decoder *s, u32 commandWord)
{
    u64 raw;
    s64 top;
    u32 pointer;
    mpeg_waitIpuIdle_picture(s);
    {
        register volatile u32 *command __asm__("$2") = (volatile u32 *)0x10002000;
        u32 bits = commandWord;
        *command = bits;
    }
    s->ipuCommand = 0x30000000;
    s->ipuPending = 0;
    raw = _sceMpegWaitIpuIdle64(s);
    pointer = *(volatile u32 *)0x10002020;
    top = *(volatile s64 *)0x10002030;
    s->bitWindow = (s32)top;
    if (top < 0)
        s->bitCount = (32 - (pointer & 31)) & 31;
    else
        s->bitCount = 32;
    s->invalidCode = !(s32)raw;
    return (s16)raw;
}

static inline void adjustComponent(int *component, int size, int code, int residual, int fullPel)
{
    int value = *component;
    int limit = 16 << size;

    if (fullPel)
        value >>= 1;
    if (code > 0) {
        value += (((code - 1) << size) + residual) + 1;
        if (value >= limit)
            value -= 2 * limit;
    } else if (code < 0) {
        value -= (((-code - 1) << size) + residual) + 1;
        if (value < -limit)
            value += 2 * limit;
    }
    *component = fullPel ? value << 1 : value;
}

void _motionVector(Decoder *s, int *vector, int *dual, int horizontalSize,
                   int verticalSize, int dualPrime, int fieldScale, int fullPel)
{
    int code, residual;

    code = decodeCode(s, 0x38000000);
    residual = horizontalSize && code ? _sceMpegNextBit(s, horizontalSize) : 0;
    adjustComponent(&vector[0], horizontalSize, code, residual, fullPel);
    if (dualPrime)
        dual[0] = decodeCode(s, 0x3c000000);

    code = decodeCode(s, 0x38000000);
    residual = verticalSize && code ? _sceMpegNextBit(s, verticalSize) : 0;
    if (fieldScale)
        vector[1] >>= 1;
    adjustComponent(&vector[1], verticalSize, code, residual, fullPel);
    if (fieldScale)
        vector[1] <<= 1;
    if (dualPrime)
        dual[1] = decodeCode(s, 0x3c000000);
}
