#include "common.h"

typedef struct {
    u8 reserved0[0x12c];
    int invalidCode;
    u8 reserved130[12];
    int mbWidth;
    u8 reserved140[0x80];
    int macroblockSeen, quantizer;
    u8 reserved1C8[0x6b0];
    int endOfStream;
} Decoder;

u32 _sceMpegPeepBit(Decoder *, int);
u32 _sceMpegNextBit(Decoder *, int);
void flushByteBoundary(Decoder *);
void skipBits(Decoder *, int) __asm__("func_00412140");
void skipStartCode(Decoder *) __asm__("func_004122A0");
int _sceMpegMbAddressIncrement(Decoder *);
void _sceMpegError1(Decoder *, const char *, int);
void _sceMpegError(Decoder *, const char *);
extern const char invalidSlice[] __asm__("D_007286C8");
extern const char invalidAddress[] __asm__("D_007286F0");

int _sceMpegSliceA0(Decoder *s, int unused, int *address, int *increment, int prediction[2][2][2])
{
    u32 code;
    s->invalidCode = 0;
    flushByteBoundary(s);
    while (_sceMpegPeepBit(s, 24) != 1 && !s->endOfStream)
        skipBits(s, 8);
    code = _sceMpegPeepBit(s, 32);
    if (code < 0x101 || code > 0x1af) {
        _sceMpegError1(s, invalidSlice, code);
        return 2;
    }
    skipStartCode(s);
    s->quantizer = _sceMpegNextBit(s, 5);
    if (_sceMpegNextBit(s, 1)) {
        _sceMpegNextBit(s, 1);
        skipBits(s, 7);
        while (_sceMpegNextBit(s, 1))
            skipBits(s, 8);
    }
    *increment = _sceMpegMbAddressIncrement(s);
    if (s->invalidCode) {
        _sceMpegError(s, invalidAddress);
        return 1;
    }
    *address = ((code & 0xff) - 1) * s->mbWidth + *increment - 1;
    *increment = 1;
    s->macroblockSeen = 1;
    prediction[0][0][0] = prediction[0][0][1] = prediction[1][0][0] = prediction[1][0][1] = 0;
    prediction[0][1][0] = prediction[0][1][1] = prediction[1][1][0] = prediction[1][1][1] = 0;
    return 0;
}
