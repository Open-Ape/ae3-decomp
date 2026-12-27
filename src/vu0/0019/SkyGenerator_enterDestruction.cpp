#include "common.h"
#include "game/enemies/SkyGenerator.h"

extern const void *SkyGenerator_DestructionTimerContinuation_vtable;

struct Handler {
    const void *vt;
    Handler() : vt(&SkyGenerator_DestructionTimerContinuation_vtable) {}
};

struct Table {
    u8 pad[0x38];
    void **entries;
    int count;
    void *get(int i) const { return i < count ? entries[i] : 0; }
};
struct State {
    u8 pad[0x20];
    void *item;
    s32 timer;
    bool flag, pad29, active;
};

extern "C" int enemy_ActionMachine_dispatch(void *, int);
typedef float v4sf __attribute__((vector_size(16)));
register v4sf vz asm("vf0");

static inline v4sf normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

struct Model {
    u8 pad[0x20];
    v4sf dir;
};
extern "C" Model *Puppet_getMatrix(void *);

/* Sets the destruction timer to 40 intervals of 0.1 seconds and prepares the tumble axis and half-second turn timer. */
extern "C" int SkyGenerator_enterDestruction(SkyGenerator *p)
{
    static Handler handler;
    f32 k = 0.1f;
    p->unknown_488 = k;
    p->unknown_484 = k;
    p->unknown_498 = &handler;
    p->unknown_48C = 40;
    enemy_ActionMachine_dispatch(&p->step, 3);
    v4sf d = normalized(Puppet_getMatrix(p->model)->dir);
    v4sf up = __builtin_mips5900_vsub(13, vz, vz, up);
    up = __builtin_mips5900_vaddbc(2, vz, vz, 8, up);
    p->axis = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(d, up), up, d);
    p->unknown_C10 = 0;
    p->timer = 0.5f;
    return 0;
}
