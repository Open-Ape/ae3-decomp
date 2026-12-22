/* Fires the character weapon when its delay runs out: picks the hand, aims at the first target in sight, spawns the
   shot and restarts the delay. Field names are inferred.
   matching device: -mvu0-use-vf1-vf31 enables the VU0 registers. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
/* matching device: vf0.w supplies the numerator of the reciprocal square root. */
register Vec unit asm("vf0");

static inline s32 Equal(u128 a, u128 b)
{
    Words bits = __builtin_mips5900_pceqw((Words)a, (Words)b);
    s32 result;
    /* matching device: reduce the four lane masks to a single result. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(bits));
    return result;
}

static inline u128 Direction(u128 to, u128 from)
{
    Vec d, r;
    d = __builtin_mips5900_vsub(15, (Vec)to, (Vec)from, d);
    r = __builtin_mips5900_vmul(15, d, d, r);
    r = __builtin_mips5900_vaddbc(11, r, r, 2, r);
    r = __builtin_mips5900_vaddbc(15, r, r, 4, r);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, r, 1));
    d = __builtin_mips5900_vmulf(15, d, inv, d);
    return (u128)d;
}

struct Stage;
struct Part { u8 pad0[8]; void *glow; };
struct Slot { u8 pad0[4]; Part *part; };
struct Body {
    u8 pad0[0x2E4];
    Slot *slot;
    u8 pad2E8[0x48C - 0x2E8];
    s32 flags;
    u8 pad490[0x8B8 - 0x490];
    s32 turnMode;
    f32 turnRate;
};
struct Target { u8 pad0[0x20]; u128 position; };
struct Sight { u8 pad0[8]; s32 targets; };
struct Weapon {
    u8 pad0[0x48];
    Sight sight;
    u8 pad54[0xA0 - 0x54];
    u128 direction;
    u8 padB0[0x14];
    s32 hand;
    u8 alternate;
    u8 padC9[7];
    s32 delay;
};
struct Motion { u8 pad0[0x10]; u128 name; };
struct State {
    u8 pad0[0x20];
    Body *body;
    Motion *motion;
    u8 pad28[0x10];
    Weapon *weapon;
};
struct Global { u8 pad0[0xF0]; u128 muzzles[2]; };

extern "C" {
extern const u128 D_0070A1C0;   /* "LyingShoot" */
extern Global *D_0069712C;
extern f32 D_00635484;
s32 func_003439A0(Body *, s32);
s32 func_00350970();
void func_00326D70(Weapon *, void *, s32, s32, u8, f32, f32);
Target *func_00352DA4(void *, s32);
void func_003460EC(Body *, u128);
s32 func_00343800(Body *);
void func_00584BE8(State *, const u128 *, u128);
const Stage *func_00326464();
void func_002464B0(void *, const Stage *, f32, f32);
void func_00326CF0(Weapon *);
}

extern "C" void func_00326FB8(State *self)
{
    Body *body = self->body;
    if ((!(body->flags & 0x1000) || Equal(self->motion->name, D_0070A1C0)) && func_003439A0(body, 4)) {
        Weapon *weapon = self->weapon;
        if (--weapon->delay == 0) {
            if (func_00350970() == 0 && weapon->alternate)
                weapon->hand ^= 1;
            func_00326D70(self->weapon, &self->weapon->sight, 4, 2, 1, 95.0f, 300.0f);
            u128 direction = self->weapon->direction;
            const u128 *muzzle = &D_0069712C->muzzles[self->weapon->hand];
            u128 from = *muzzle;
            Sight *sight = &self->weapon->sight;
            s32 targets = self->weapon->sight.targets;
            if (targets > 0) {
                Target *target = func_00352DA4(sight, 1);
                if (target) {
                    u128 to = target->position;
                    direction = Direction(to, from);
                    func_003460EC(body, to);
                    body->turnMode = 3;
                    body->turnRate = func_00343800(body) ? 2.0f : 0.7f;
                }
            }
            func_00584BE8(self, muzzle, direction);
            void *glow = self->body->slot->part->glow;
            func_002464B0(glow, func_00326464(), 1.0f, 1.0f);
            self->weapon->delay = (s32)(D_00635484 * 8.499998f * 0.016666666f);
        }
    } else {
        func_00326CF0(self->weapon);
    }
}
