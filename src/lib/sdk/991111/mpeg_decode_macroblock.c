#include "common.h"

typedef struct {
    void *work, *samples;
    u8 reserved008[0x134];
    int skipped;
} Macroblock;
typedef struct {
    u8 reserved[0x12c];
    int invalidCode;
    u8 reserved130[0x30];
    int pictureType, forwardFullPel, forwardCode, backwardFullPel, backwardCode;
    int fCode[2][2];
    int structure, topFirst, frameDct, conceal;
    u8 reserved194[0x2c];
    int resetDc, quantizer;
    u8 reserved1C8[0x3d8];
    Macroblock block[2];
    int active, pending, ipuPending, ipuCommand;
    u8 reserved830[0x18];
    u32 bitWindow;
    int bitCount, hasIntra, hasNonIntra, mpeg2;
} Decoder;

void _sceMpegError(Decoder *, const char *);
extern const char badType[] __asm__("D_00728670");
void _motionVector(Decoder *, int *, int *, int, int, int, int, int);
void _motionVectors(Decoder *, int [2][2][2], int *, int [2][2], int, int, int, int, int, int, int);
void receiveDataFromIPU(void *, int);
void mpeg_flushBuf_picture(Decoder *, int);
#define REG32(a) (*(volatile u32 *)(a))
void waitCommand(Decoder *) __asm__("mpeg_waitIpuIdle_picture");
u64 _sceMpegWaitIpuIdle64(Decoder *);
u32 _sceMpegNextBit(Decoder *, int);

static inline int decodeMacroblockType(Decoder *s)
{
    u64 raw;
    s64 top;
    u32 pointer;
    waitCommand(s);
    {
        register volatile u32 *command __asm__("$2") = (volatile u32 *)0x10002000;
        u32 bits = 0x34000000;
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

int _decMB0(Decoder *s, int *kind, int *motion, int *dct, int pmv[2][2][2], int sel[2][2], int *dual)
{
    int count, frameMotion, dualPrime, scale;

    REG32(0x10002010) = (REG32(0x10002010) & 0xf8ffffff) | (s->pictureType << 24);
    *kind = decodeMacroblockType(s);
    if (!*kind) {
        _sceMpegError(s, badType);
        s->invalidCode = 1;
        return 0;
    }
    if (*kind & 12) {
        if (s->structure == 3 && s->frameDct)
            *motion = 2;
        else
            *motion = _sceMpegNextBit(s, 2);
    } else if ((*kind & 1) && s->conceal) {
        *motion = s->structure == 3 ? 2 : 1;
    }
    if (s->structure == 3) {
        count = *motion == 1 ? 2 : 1;
        frameMotion = *motion == 2;
    } else {
        count = *motion == 2 ? 2 : 1;
        frameMotion = 0;
    }
    dualPrime = *motion == 3;
    scale = !frameMotion && s->structure == 3;
    *dct = s->structure == 3 && !s->frameDct && (*kind & 3) ? _sceMpegNextBit(s, 1) : 0;
    if (*kind & 16)
        s->quantizer = _sceMpegNextBit(s, 5);
    if ((*kind & 8) || ((*kind & 1) && s->conceal)) {
        if (s->mpeg2) {
            _motionVectors(s, pmv, dual, sel, 0, count, frameMotion,
                           s->fCode[0][0] - 1, s->fCode[0][1] - 1, dualPrime, scale);
        } else {
            _motionVector(s, pmv[0][0], dual, s->forwardCode - 1, s->forwardCode - 1, 0, 0,
                          s->forwardFullPel);
        }
    }
    if (s->invalidCode)
        return 0;
    if (*kind & 4) {
        if (s->mpeg2) {
            _motionVectors(s, pmv, dual, sel, 1, count, frameMotion,
                           s->fCode[1][0] - 1, s->fCode[1][1] - 1, 0, scale);
        } else {
            _motionVector(s, pmv[0][1], dual, s->backwardCode - 1, s->backwardCode - 1, 0, 0,
                          s->backwardFullPel);
        }
    }
    if (s->invalidCode)
        return 0;
    if ((*kind & 1) && s->conceal)
        mpeg_flushBuf_picture(s, 1);
    if (*kind & 3) {
        u32 command, opcode;
        receiveDataFromIPU(s->block[s->active].samples, 0x300);
        waitCommand(s);
        {
            u32 quantizer = (s->quantizer << 16) | 0x20000000;
            u32 flags = (*dct << 25) | (s->resetDc << 26);
            u32 intra = ((*kind & 1) << 27);
            command = (intra | flags) | quantizer;
        }
        REG32(0x10002000) = command;
        opcode = command & 0xf0000000;
        s->ipuCommand = opcode;
        if (opcode == 0x20000000 || opcode == 0x30000000 || opcode == 0x40000000)
            s->ipuPending = 0;
        else
            s->ipuPending = 1;
    } else {
        s->block[s->active].skipped = 1;
    }
    s->resetDc = 0;
    if (s->invalidCode)
        return 0;
    if (!(*kind & 1))
        s->resetDc = 1;
    if ((*kind & 1) && !s->conceal) {
        pmv[0][0][0] = pmv[0][0][1] = pmv[1][0][0] = pmv[1][0][1] = 0;
        pmv[0][1][0] = pmv[0][1][1] = pmv[1][1][0] = pmv[1][1][1] = 0;
    }
    if (s->pictureType == 2 && !(*kind & 9)) {
        pmv[0][0][0] = pmv[0][0][1] = pmv[1][0][0] = pmv[1][0][1] = 0;
        if (s->structure == 3)
            *motion = 2;
        else {
            *motion = 1;
            sel[0][0] = s->structure == 2;
        }
    }
    return 1;
}
