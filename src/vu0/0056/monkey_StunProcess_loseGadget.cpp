#include "common.h"
#include "name_compare.h"

typedef float v4sf __attribute__((vector_size(16)));

struct Body_567648 {
    u8 pad0[0x50];
    u128 dir;
};

struct Unit_567648 {
    u8 pad0[0x14];
    Body_567648 *body;
    u8 pad18[0x1C];
    void *f34;
};

struct Obj_567648 {
    u8 pad0[4];
    Unit_567648 *unit;
    u8 pad8[8];
    u128 dir;
};

extern "C" {
s32 monkeyBody_canThrowGadget(Unit_567648 *);
void MonkeyGadget_showDrop(void *);
void monkeyBody_throwGadgetTo(Unit_567648 *, v4sf) throw();
void monkey_StunProcess_loseGadget(Obj_567648 *p);
}

struct Tmp_567648 {
    v4sf v;
    Tmp_567648(v4sf a) : v(a) {}
    ~Tmp_567648() {}
};

register v4sf vz asm("vf0");

static inline v4sf normalize_567648(v4sf a)
{
    /* matching device: register pin for the input vector */
    register v4sf v asm("vf2") = a;
    v4sf d;
    d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

void monkey_StunProcess_loseGadget(Obj_567648 *p)
{
    Unit_567648 *u = p->unit;
    u128 dir;

    if (monkeyBody_canThrowGadget(u) == 0)
        return;
    dir = p->dir;
    if (emptyName(dir))
        dir = u->body->dir;
    MonkeyGadget_showDrop(u->f34);
    monkeyBody_throwGadgetTo(u, Tmp_567648(normalize_567648((v4sf)dir)).v);
}
