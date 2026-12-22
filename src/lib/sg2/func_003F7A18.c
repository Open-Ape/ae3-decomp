#include "common.h"

typedef struct {
    s32 op, arg, value;
} Command;

typedef struct {
    u32 state;
    u8 pad[4];
    s32 flags;
    u8 padC[0x9C];
    Command queue[32];
    s32 read, write;
    u8 pad230[0x18];
    s32 total;
    u8 pad24C[0x80];
    s32 current, saved;
} Stream;

s32 (*D_0072C610)(void *, s32, s32, s32);
void func_003F7540(void *, s32);
void func_003F74B8(void *);
s32 func_003F7590(void *, s32);
void func_003F7150(void *, s32);
void ____StatusWork(void *);

void func_003F7A18(Stream *s) {
    int stop = 0;
    int paused = s->state & 0x8000;
    do {
        if (s->read != s->write) {
            const s32 *entry = (s32 *)(s->read * 12 + (s32)s + 0xA0);
            int result = D_0072C610(s, entry[2], entry[3], s->queue[s->read].value);
            if (result >= 0) {
                switch (s->queue[s->read].op) {
                case 1:
                    s->total += s->queue[s->read].value;
                    break;
                case 2:
                    break;
                case 8:
                    break;
                }
                if (paused) {
                    u32 state = s->state & ~0x8000;
                    func_003F7540(s, 0);
                    func_003F74B8(s);
                    func_003F7590(s, s->saved);
                    s->state = state;
                }
                ____StatusWork(s);
                s->queue[s->read].op = 0;
                s->read = (s->read + 1) % 32;
            } else {
                if (result == -1 && !paused) {
                    func_003F7540(s, 1);
                    s->saved = s->current;
                    func_003F7150(s, 0);
                    func_003F7590(s, 0);
                    s->state |= 0x8000;
                }
                stop = 1;
            }
        } else {
            stop = 1;
        }
    } while (!stop);
}
