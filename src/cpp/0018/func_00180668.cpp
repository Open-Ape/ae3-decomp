#include "m2c_ee_packed.h"

/* Layout inferred from the copy size, scale and frame limit. */
struct Pose {
    u128 rows[27];
    f32 scale;
    u8 pad[0x18];
    s16 frames;
    u8 gap[2];
};
struct Owner {
    Pose pose;
    struct Source { u8 pad[12]; s32 id; } *source;
    u8 pad[8];
    u8 active;
};

extern "C" {
extern f32 D_00635488;
void func_001853A4(Pose *, s128);
void func_00185328(Pose *);
void func_0018544C(Pose *, f32);
void func_001858E4(Pose *, Pose *, s32, s32, s32);
void func_00185734(Pose *, Pose *);
}

extern "C" void func_00180668(Owner *self)
{
    if (self->active && self->pose.frames < 30) {
        f32 drop = D_00635488 * 3.92f;
        Pose pose = self->pose;

        func_001853A4(&pose, m2c_ee_vec4_bits(0.0f, -drop, 0.0f, 1.0f));
        func_00185328(&pose);
        f32 step = 0.26f / pose.scale;
        for (s32 i = 2; i >= 0; --i)
            func_0018544C(&pose, step);
        func_001858E4(&pose, &self->pose, 1, self->source->id, 0);
        func_00185734(&self->pose, &pose);
    }
}
