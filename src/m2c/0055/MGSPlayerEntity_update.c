#include "common.h"

typedef struct Clock {
    s32 pad0[2];
    s32 seconds;
    f32 frac;
} Clock;

typedef struct MGSPlayerEntity MGSPlayerEntity;
struct MGSPlayerEntity {
    u8 pad0[0x70];
    u8 sub[0x7B0 - 0x70];
    void (*update)(void *);
};

extern Clock D_00693A28;
extern f32 D_00635488;
void func_00551830(void *);
void func_00552188(MGSPlayerEntity *);

void MGSPlayerEntity_update(MGSPlayerEntity *p)
{
    Clock *c = &D_00693A28;
    f32 t = c->frac + D_00635488;
    c->frac = t;
    if (1.0f < t) {
        s32 n;
        c->frac = t - 1.0f;
        n = c->seconds + 1;
        c->seconds = n;
        if (0x57E3F < n) {
            c->seconds = 0x57E3F;
        }
    }
    func_00551830(p);
    p->update(p->sub);
    func_00552188(p);
}
