/* matching device: -G8 addresses the event count and status through gp. */
#include "common.h"

/* Inferred from the Sg2 event loop and the tempo and time signature messages. */
typedef struct {
    s32 state;
    u8 pad[0x1C];
    s32 denominator, numerator;
    u8 gap28[8];
    f64 bpm, period, step;
    u8 gap48[0x18];
    u8 *cursor;
    u8 gap64[4];
    u8 status;
    u8 gap69[15];
    f64 speed;
} Slot;

s32 D_0072C694, D_0072C698;
extern u8 D_0074E840[];
extern f64 D_0072C598;
s32 sg2_getTickRate(void);
/* matching device: keep constant operands first in tempo products. */
f64 dpmul(f64, f64) __attribute__((const));

static inline u64 length(Slot *p)
{
    u64 value = 0;
    u64 b;
    do {
        b = *p->cursor;
        ++p->cursor;
        value = (value << 7) + (b & 127);
    } while (b & ~127);
    return value;
}

static inline void emit(u8 b)
{
    D_0074E840[D_0072C694++] = b;
}

static inline void copy(Slot *p, u64 n)
{
    u8 *src = p->cursor;
    s32 count = n;
    if (count) {
        do {
            --count;
            emit(*src++);
        } while (count);
    }
    p->cursor += n;
}

void Sg2Sequence_EventHandlers_systemEvent(Slot *p)
{
    s32 status = p->status;
    switch (status) {
    case 0xF0: {
        u64 n = length(p);
        D_0074E840[D_0072C694++] = (s8)0xF0;
        copy(p, n);
        break;
    }
    case 0xF7:
        copy(p, length(p));
        break;
    case 0xFF: {
        u8 type = *p->cursor++;
        u8 size = *p->cursor++;
        switch (type) {
        case 0x2F:
            p->cursor = 0;
            p->state = 1;
            if (D_0072C698 != status) {
                D_0072C698 = status;
                emit(status);
            }
            emit(type);
            emit(size);
            break;
        case 0x58: {
            p->numerator = *p->cursor++;
            s32 d = *p->cursor++;
            p->denominator = d * d;
            p->cursor += 2;
            break;
        }
        case 0x51: {
            u32 tempo = *p->cursor++ << 16;
            tempo |= *p->cursor++ << 8;
            tempo |= *p->cursor++;
            p->bpm = dpmul(60000000.0, 1.0 / tempo);
            f64 duration = dpmul(60000000.0, 1.0 / p->bpm);
            /* matching device: hold the dividend in a0. */
            register f64 one asm("a0") = 1.0;
            /* matching device: keep the divisor move in the delay slot. */
            asm("" : "+r"(duration) : "r"(one));
            f64 factor = dpmul(1000000.0, one / duration) * p->period;
            p->step = factor * (1.0 / (u32)sg2_getTickRate());
            p->step = p->step * p->speed * D_0072C598;
            break;
        }
        default:
            p->cursor += size;
        }
        break;
    }
    }
}
