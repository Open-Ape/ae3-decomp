#include "common.h"

typedef struct { s32 f0; f32 time; } Timer;
typedef struct {
    u8 pad0[0x5C];
    u8 f5C[0x7A];
    u8 fD6;
    u8 padD7[0x11];
    Timer tm;
    u8 fF0[0x24];
    u8 f114[4];
} State_enemyspawn;

extern f32 D_00635488;
void func_00181B28(void *);
void func_00606A04(State_enemyspawn *);
void func_00606638(void *);
void func_006066C8(void *);
void func_006067FC(void *);

void State_enemyspawn_onUpdate(State_enemyspawn *p)
{
    f32 zero;
    func_00181B28(p->f5C);
    if (p->fD6)
        func_00606A04(p);
    zero = 0.0f;
    if (p->tm.time != zero) {
        Timer *t = &p->tm;
        /* matching device: preserve the neighboring load and store order. */
        __asm__ volatile("");
        p->tm.time -= D_00635488;
        if (p->tm.time <= zero) {
            func_00606638(t);
            p->tm.time = zero;
        }
    }
    func_006066C8(p->fF0);
    func_006067FC(p->f114);
}
