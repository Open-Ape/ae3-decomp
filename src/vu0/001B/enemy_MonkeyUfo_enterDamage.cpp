/* matching device: -mvu0-use-vf1-vf31 for the vector arithmetic. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant one for the reciprocal root. */
register Vec unit asm("vf0");

/* Layouts inferred from the reset sequence and the neighbouring state functions. */
struct Handler { const void *vt; };
struct Body { u8 pad[0x40]; s128 position; };
struct Weapon {
    struct Methods { void *unk0, *unk4; s32 (*kind)(Weapon *); } *vt;
};
struct Mover {
    u8 pad0[0x5C];
    s32 mode;
    f32 unk60, unk64;
    bool unk68, unk69, unk6A, unk6B;
    f32 unk6C;
    u8 pad70[8];
    Handler *handler;
    u8 pad7C[8];
    u8 steps[0x20];
};
struct Actor {
    u8 pad0[0x24];
    Body *body;
    u8 pad28[0x310 - 0x28];
    s128 facing;
    u8 pad320[0x3E0 - 0x320];
    Mover mover;
    u8 pad484[0x5A8 - 0x484];
    Handler *handler5A8;
    u8 steps5AC[0x40];
    Handler *handler5EC;
    u8 pad5F0[8];
    u8 steps5F8[0x58];
    Handler *handler650;
    u8 steps654[0x18];
    Weapon *weapon;
    u8 pad670[0x6D0 - 0x670];
    Vec target;
    u8 pad6E0[0xBE8 - 0x6E0];
    bool unkBE8;
};

extern const void *enemy_MonkeyUfo_DamageMoveContinuation_vtable;
extern s8 D_00735120;
extern Handler D_00735128;
extern "C" {
s32 enemy_ActionMachine_dispatch(void *, s32);
void enemy_Move_begin(Mover *, f32, f32, f32);
}

static inline Vec Normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, q, d);
}

static inline s128 WithY(s128 v, f32 y)
{
    s128 low;
    /* matching device: insert Y next to the unchanged X lane. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}

/* Aims 100 units ahead on the ground plane, resets every sub-state and starts the first one. */
extern "C" s32 enemy_MonkeyUfo_enterDamage(Actor *self)
{
    if (!D_00735120) {
        /* matching device: set the guard before the handler, as the static initializer does. */
        *(volatile s8 *)&D_00735120 = 1;
        D_00735128.vt = &enemy_MonkeyUfo_DamageMoveContinuation_vtable;
    }

    self->unkBE8 = false;
    Body *body = self->body;
    Vec position = (Vec)body->position;
#ifdef VERSION_SCPS_15096
    /* The Japanese version aims along the facing as it is, not flattened onto the ground plane. */
    Vec ahead = __builtin_mips5900_vmulf(15, (Vec)self->facing, 100.0f, ahead);
#else
    Vec ahead = Normalize((Vec)WithY(self->facing, 0.0f));
    ahead = __builtin_mips5900_vmulf(15, ahead, 100.0f, ahead);
#endif
    self->target = __builtin_mips5900_vadd(15, position, ahead, position);

    self->mover.handler = 0;
    enemy_ActionMachine_dispatch(self->mover.steps, 1);
    self->handler650 = 0;
    enemy_ActionMachine_dispatch(self->steps654, 1);
    self->handler5EC = 0;
    enemy_ActionMachine_dispatch(self->steps5F8, 1);
    self->handler5A8 = 0;
    enemy_ActionMachine_dispatch(self->steps5AC, 1);

    Mover *mover = &self->mover;
    self->mover.mode = 2;
    self->mover.unk69 = false;
    enemy_Move_begin(mover, 100.0f, 0.0f, 0.0f);

    Weapon *weapon = self->weapon;
    /* matching device: read the weapon pointer again for the call argument. */
    asm("" : "=m"(self->weapon));
    Weapon *target = self->weapon;
    /* matching device: finish the second read before the method table load. */
    asm("" : "+r"(weapon) : "r"(target));
    self->mover.unk60 = 0.0f;
    self->mover.unk6C = 0.0f;
    mover->unk64 = weapon->vt->kind(target) == 2 ? 0.5f : 1.0f;
    self->mover.unk68 = false;
    self->mover.unk6B = false;
    self->mover.handler = &D_00735128;
    enemy_ActionMachine_dispatch(self->mover.steps, 3);
    return 0;
}
