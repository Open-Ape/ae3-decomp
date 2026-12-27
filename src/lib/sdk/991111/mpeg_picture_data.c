#include "common.h"

typedef struct {
    u8 reserved0[0x12c];
    int invalidCode;
    u8 reserved130[12];
    int mbWidth, mbHeight;
    u8 reserved144[0x40];
    int pictureStructure;
    u8 reserved188[0x418];
    struct { u8 reserved[0x13c]; int skipped; } block[2];
    int active, pending;
    u8 reserved828[0x20];
    u32 bitWindow;
    int bitCount;
    u8 reserved850[0x18];
    void *mpeg;
    u8 reserved86C[0xc];
    int endOfStream;
} Decoder;
int _slice0(Decoder *, int);
void mpeg_waitIpuIdle_picture(Decoder *);
int _sceMpegDispatchMpegCbNodata(void *);
void _sceMpegStopIpuDma(void);
void _sceMpegErrorBdec(Decoder *);
void _sceMpegError(Decoder *, const char *);
void _doMC(Decoder *, int);
extern const char incompletePicture[] __asm__("D_00728600");

#define REG32(address) (*(volatile u32 *)(address))

static inline int finishBlock(Decoder *s)
{
    int ok = 1;
    u32 pointer;
    s64 top;
    mpeg_waitIpuIdle_picture(s);
    while (REG32(0x1000b020) && !(REG32(0x10002010) & 0x4000)) {
        if (!REG32(0x1000b420) && !(REG32(0x1000b400) & 0x100))
            _sceMpegDispatchMpegCbNodata(s->mpeg);
        if (s->endOfStream) {
            _sceMpegStopIpuDma();
            return 0;
        }
    }
    pointer = REG32(0x10002020);
    top = *(volatile s64 *)0x10002030;
    s->bitWindow = (s32)top;
    if (top < 0)
        s->bitCount = (pointer & 31) ? 32 - (pointer & 31) : 0;
    else
        s->bitCount = 32;
    if (REG32(0x10002010) & 0x4000) {
        _sceMpegErrorBdec(s);
        ok = 0;
    }
    return ok;
}

int _sceMpegPictureData0(Decoder *s)
{
    int limit, result;
    u32 status;
    s->active = 0;
    s->pending = 0;
    limit = s->mbWidth * s->mbHeight;
    if (s->pictureStructure != 3)
        limit >>= 1;
    do {
        result = _slice0(s, limit);
    } while (result == 1 || result == 3);
    mpeg_waitIpuIdle_picture(s);
    if (!finishBlock(s)) {
        if (s->endOfStream) return 4;
        result = 2;
    }
    do {
        status = (REG32(0x1000d400) >> 8) & 1;
        __asm__ volatile("nop");
    } while (status);
    if (!result) _doMC(s, !s->active);
    if (result == 1 || result == 2)
        _sceMpegError(s, incompletePicture);
    return !result;
}

int _sceMpegSliceA0(Decoder *, int, int *, int *, int [2][2][2]);
u32 _sceMpegPeepBit(Decoder *, int);
int _sceMpegMbAddressIncrement(Decoder *);
int _decMB0(Decoder *, int *, int *, int *, int [2][2][2], int [2][2], int [4]);
int _skipMB0(Decoder *, int [2][2][2], int *, int [2][2], int *);
int _motionComp0(Decoder *, int, int, int, int, int [2][2][2], int [2][2], int [4]);
extern const char pastPicture[] __asm__("D_00728620");

int _slice0(Decoder *s, int limit)
{
    int prediction[2][2][2];
    int fieldSelect[2][2], dualPrime[4];
    int address = 0, increment = 0;
    int macroblockType, motionType, dctType;
    int result = _sceMpegSliceA0(s, limit, &address, &increment, prediction);
    if (result) return result;
    s->invalidCode = 0;
    for (;;) {
        if (address >= limit) return 0;
        s->block[s->active].skipped = 0;
        if (!finishBlock(s)) {
            int status = 4;
            if (!s->endOfStream) status = 2;
            return status;
        }
        if (!increment) {
            if (!_sceMpegPeepBit(s, 23) || s->invalidCode) {
                s->invalidCode = 0;
                return 3;
            }
            increment = _sceMpegMbAddressIncrement(s);
            if (s->invalidCode) {
                s->invalidCode = 0;
                return 1;
            }
        }
        if (address >= limit) {
            _sceMpegError(s, pastPicture);
            return 2;
        }
        if (increment == 1) {
            if (!_decMB0(s, &macroblockType, &motionType, &dctType, prediction, fieldSelect, dualPrime)) {
                s->invalidCode = 0;
                return 1;
            }
        } else if (!_skipMB0(s, prediction, &motionType, fieldSelect, &macroblockType)) {
            s->invalidCode = 0;
            return 2;
        }
        if (!_motionComp0(s, address, increment, macroblockType, motionType, prediction, fieldSelect, dualPrime)) {
            s->invalidCode = 0;
            return 2;
        }
        if (address) _doMC(s, s->active ^ 1);
        s->active ^= 1;
        ++address;
        --increment;
    }
}
