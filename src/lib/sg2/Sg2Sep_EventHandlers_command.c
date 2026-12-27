#include "common.h"

typedef struct {
    s32 state;
    u8 pad04[0x1C];
    f32 time;
    f32 wait;
    s32 repeats;
    u8 *start;
    u8 *pc;
    u8 skip;
} SequenceTrack;

s32 sh_isValid(s32);
SequenceTrack *sh_getPointer(s32);
u64 Sg2Sep_readVariableLength(s32);
extern u8 D_0074B500[];
s32 D_0072C638;
s32 D_0072C63C;

/* Appends one byte to the outgoing MIDI message buffer. */
#define PUT(x) (D_0074B500[D_0072C638++] = (x))

/* Starts a system exclusive message; the status byte is sent only when it changes. */
#define START_EXCLUSIVE()        \
    if (D_0072C63C != 0xF0) {    \
        D_0072C63C = 0xF0;       \
        PUT(0xF0);               \
    }                            \
    PUT(0)

static inline void restartWait(s32 id)
{
    if (sh_isValid(id)) {
        SequenceTrack *track = sh_getPointer(id);
        track->wait = Sg2Sep_readVariableLength(id);
        track->time = 0;
    }
}

/* Handles one extended sequence command: exclusive messages and the loop jump. */
void Sg2Sep_EventHandlers_command(s32 id)
{
    if (sh_isValid(id)) {
        SequenceTrack *track = sh_getPointer(id);
        u8 op = *track->pc++;
        u8 a = *track->pc++;
        u8 b = *track->pc++;
        u8 c = *track->pc++;
        u8 d;
        switch (op) {
        case 1:
            START_EXCLUSIVE();
            PUT(0x7F);
            PUT(op);
            PUT(a);
            PUT(b);
            PUT(c);
            PUT(0xF7);
            break;
        case 2:
            START_EXCLUSIVE();
            PUT(0x7F);
            PUT(op);
            PUT(a);
            PUT(b);
            PUT(c);
            PUT(0xF7);
            break;
        case 7:
            d = *track->pc++;
            START_EXCLUSIVE();
            PUT(0x7E);
            PUT(1);
            PUT(a >> 4);
            PUT(a & 15);
            PUT(b >> 4);
            PUT(b & 15);
            PUT(c);
            PUT(d);
            PUT(0xF7);
            break;
        case 10:
            d = *track->pc++;
            START_EXCLUSIVE();
            PUT(0x7E);
            PUT(0);
            PUT(a >> 4);
            PUT(a & 15);
            PUT(b >> 4);
            PUT(b & 15);
            PUT(c);
            PUT(d);
            PUT(0xF7);
            break;
        case 65:
            d = *track->pc++;
            START_EXCLUSIVE();
            PUT(0x7E);
            PUT(2);
            PUT(a >> 4);
            PUT(a & 15);
            PUT(b >> 4);
            PUT(b & 15);
            PUT(c);
            PUT(d);
            PUT(0xF7);
            break;
        case 96:
            if (c != 0) {
                if (track->repeats == c) {
                    track->repeats = 0;
                } else {
                    track->skip = 1;
                    restartWait(id);
                    track->repeats++;
                    track->pc = track->start + ((b << 8) | a);
                }
            } else {
                track->skip = 1;
                restartWait(id);
                track->pc = track->start + ((b << 8) | a);
            }
            break;
        }
    }
}
