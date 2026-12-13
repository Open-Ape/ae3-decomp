#include "common.h"

typedef struct {
    u8 reserved0[0x12c];
    int invalidCode;
    u8 reserved130[0x6f8];
    int ipuPending, ipuCommand;
    u8 reserved830[0x18];
    u32 bitWindow;
    int bitCount, hasIntra, hasNonIntra, mpeg2;
} Decoder;

void waitCommand(Decoder *) __asm__("func_0040FFD8");
u64 _sceMpegWaitIpuIdle64(Decoder *);
u32 _sceMpegPeepBit(Decoder *, int);
void consumeBits(Decoder *, int) __asm__("func_00410010");
void _sceMpegError1(Decoder *, const char *, int);
extern const char invalidIncrement[] __asm__("D_00728690");

static inline unsigned decodeIncrement(Decoder *s)
{
    u64 raw;
    s64 top;
    u32 pointer;
    waitCommand(s);
    {
        register volatile u32 *command __asm__("$2") = (volatile u32 *)0x10002000;
        *command = 0x30000000;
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

int _sceMpegMbAddressIncrement(Decoder *s)
{
    int increment = 0;
    int again;
    do {
        unsigned lookahead;
        unsigned value = decodeIncrement(s);
        switch (value) {
        case 34:
            again = 1;
            break;
        case 35:
            again = 1;
            increment += 33;
            break;
        case 0:
            lookahead = _sceMpegPeepBit(s, 11);
            if (s->mpeg2 && lookahead == 15) {
                consumeBits(s, 11);
                again = 1;
            } else {
                _sceMpegError1(s, invalidIncrement, value);
                s->invalidCode = 1;
                return 1;
            }
            break;
        default:
            increment += value;
            again = 0;
            break;
        }
    } while (again);
    return increment;
}
