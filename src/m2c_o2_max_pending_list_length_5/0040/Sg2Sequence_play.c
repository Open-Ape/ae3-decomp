/* matching device: -O2 -G0 --param max-pending-list-length=5 keeps the rate and signature stores in order. */
#include "common.h"

/* The track layout follows the 128-byte stride and the cursor read at offset 0x64. */
typedef struct {
    s32 status;
    s32 unk4;
    s32 channel;
    u8 pad[0x14];
    s32 signature[4];
    double tempo, factor, rate, elapsed;
    double times[2];
    u8 *cursor, *start;
    u8 pad68[0x10];
    double speed;
} Track;

extern Track D_0074E440[];
extern double D_0072C560;
s32 sg2_getTickRate(void);
s32 Sg2Sequence_setParam(s32, s32, s32, s32);

/* Starts a music sequence from its beginning at 120 beats per minute; bit 0x10000 of the number also connects it to
 * the effect unit. */
s32 Sg2Sequence_play(s32 id) {
    Track *p;
    u64 ticks;
    /* matching device: keep byte in t5 across its uses. */
    register s32 byte asm("t5");
    double *times;
    s32 *sig;
    double scale;
    if (id < 0)
        return 0;
    if (id & 0x10000) {
        id &= ~0x10000;
        Sg2Sequence_setParam(D_0074E440[id].channel, 0x800, 1, 0);
    }
    p = &D_0074E440[id];
    p->tempo = 120.0;
    scale = 1.9999999999999998;
    scale *= p->factor;
    double rate = scale * (1.0 / (u32)sg2_getTickRate()) * p->speed * D_0072C560;
    u8 *start = p->start;
    sig = p->signature;

    times = p->times;
    /* matching device: keep the scale live until the cursor load. */
    __asm__ volatile("" : : "r"(scale));

    p->rate = rate;
    p->cursor = start;
    sig[1] = 4;
    sig[2] = 1;
    p->signature[0] = 4;
    sig[3] = 1;
    p->elapsed = 0;
    times[1] = 0;
    ticks = 0;
    do {
        byte = *p->cursor++;
        ticks = (ticks << 7) + (byte & 0x7f);
    } while (byte & ~0x7f);
    times[0] = ticks;
    D_0074E440[id].status = 2;
    return 0;
}
