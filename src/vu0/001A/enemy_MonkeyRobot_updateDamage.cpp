/* matching device: -mvu0-use-vf1-vf31 for the vector arithmetic. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant one for the reciprocal root. */
register Vec unit asm("vf0");

/* matching device: vector halves keep the name copy ahead of the model load. */
struct Name { Vec lo, hi; };
struct Matrix { s128 x, y, z, pos; };
struct Hit { u8 pad[0x2C]; bool active; u8 gap[3]; };

/* Layouts inferred from the blocked-path check and the reset. */
struct Model { u8 pad[0x40]; Vec position; };
struct Actor {
    u8 pad0[0x38];
    Model *model;
    u8 pad3C[4];
    Vec position, previous;
    u8 pad60[0x4B4 - 0x60];
    u8 steps[0x790 - 0x4B4];
    Vec goal;
    u8 pad7A0[0x14];
    f32 delay;
};

extern "C" {
extern f32 game_pictureTime;
extern const Name D_006D41D0, D_007347A0;
/* matching device: without const, the store into the argument waits for the second half of the name. */
extern Name D_006D41F0;
s32 enemy_ActionMachine_dispatch(void *, s32);
s32 cameras_shake(f32, f32, f32, f32);
void Puppet_setOptions(Model *, const Name *, s32, s32);
Matrix Puppet_markMatrixByName(Model *, const Name &);
Hit LineHit_construct(Vec, Vec, s32, s32, s32);
s32 sound_playAt(const Name &, Vec, s32, s32, s32, s32, s32, f32);
void sound_setPitch(s32, s32);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec v, f32 k)
{
    Vec result = __builtin_mips5900_vmulf(15, v, k, v);
    return result;
}

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

/* Bursts through a wall ahead while the delay runs, then returns to the idle clip. */
extern "C" s32 enemy_MonkeyRobot_updateDamage(Actor *self)
{
    if (self->delay != 0.0f) {
        self->delay -= game_pictureTime;
        Vec from = (Vec)Puppet_markMatrixByName(self->model, Name(D_006D41D0)).pos;
        Hit hit = LineHit_construct(from, add(from, scale(normalized(sub(self->position, self->previous)), 50.0f)), 0, 0, 0);
        if (hit.active) {
            cameras_shake(1.0f, 8.0f, 0.75f, 0.0f);
            sound_setPitch(sound_playAt(Name(D_006D41F0), self->model->position, 64, 64, 0, 0, 0, 1.0f), 0xE00);
            self->goal = sub(self->model->position, scale(normalized(sub(self->position, self->previous)), 50.0f));
            enemy_ActionMachine_dispatch(self->steps, 3);
            Puppet_setOptions(self->model, &D_007347A0, 0, 0);
            self->delay = 0.0f;
        }
    }
    if (self->delay < 0.0f) {
        Puppet_setOptions(self->model, &D_007347A0, 0, 0);
        self->delay = 0.0f;
    }
    return 0;
}
