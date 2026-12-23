#include "common.h"

/* Inferred from the state and timer tests common to these handlers. */
struct boss_Weak {
    u8 pad[0x58];
    s32 state;
    u8 gap[4];
    s32 step;
    u8 gap64[8];
    f32 timer;
    u8 gap70[8];
    u8 disabled;
    u8 gap79[0x67];
    void *handle;
    u8 gapE4[12];
    s128 pos;
    u8 gap100[0x24];
    boss_Weak *owner;
    const char *part;
    u8 motion[0x40], emitter[12];
    f32 scale;
};
struct Matrix { s128 row[4]; };

extern "C" {
extern const char D_006BA930[], D_006BA938[];
void func_0010EFE0(void *, const char *);
void func_00104470(boss_Weak *, s32);
void func_0010A86C(void *);
void func_0023964C(void *);
void func_0010A9E8(void *, f32);
s32 func_0010F894(void *);
Matrix func_00105710(void *, const char *);

/* matching device: inline the shared step logic at both case labels. */
static inline void Update(boss_Weak *p, const char *name)
{
    s32 step = -1;
    if (!p->disabled && !(p->timer > 0.0f))
        step = p->step;
    switch (step) {
    case 0:
        func_0010EFE0(p->handle, name);
        func_00104470(p, 1);
        break;
    case 1:
        func_00104470(p, 1);
        p->timer = 0.5f;
        break;
    case 2:
        break;
    }
}

void boss_Weak_doUpdate(boss_Weak *p)
{
    switch (p->state) {
    case 1: Update(p, D_006BA938); break;
    case 2: Update(p, D_006BA930); break;
    }
    func_0010A86C(p->motion);
    func_0023964C(p->emitter);
    func_0010A9E8(p->motion, p->scale);
    p->pos = func_00105710((void *)func_0010F894(p->owner->handle), p->part).row[3];
}
}
