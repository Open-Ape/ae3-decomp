#include "common.h"
#include "m2c_ee_packed.h"

namespace {
/* Layout inferred from the animation, facing and sound calls. */
typedef float Vec __attribute__((vector_size(16)));
struct Actor {
    u8 pad[0xE0];
    s128 facing;
    u8 gap[0x3D0 - 0xF0];
    u8 sound[4];
    u8 gap3D4[0x48C - 0x3D4];
    s32 flags;
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 gap[8];
    void *target;
    u8 gap30[12];
    const char *clip;
    u8 fired, clearFlag;
    s32 kind;
    f32 scale;
};
struct Name { s128 data[3]; };
struct Part { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Part *part; };
struct Query { s32 type; f32 range; s32 flags; };

/* matching device: enable VU0 and pack the four local coordinates in one register. */
static inline Vec launchPoint(Vec *m)
{
    Vec p = (Vec)m2c_ee_vec4_bits(1.0f, 13.0f, 9.0f, 1.0f);
    Vec v = __builtin_mips5900_vmulbc(15, m[0], p, 1, m[0]);
    v = __builtin_mips5900_vmaddbc(15, v, m[1], p, 2, m[1]);
    v = __builtin_mips5900_vmaddbc(15, v, m[2], p, 4, m[2]);
    return __builtin_mips5900_vmaddbc(15, v, m[3], p, 8, m[3]);
}
}

extern "C" {
f32 func_00344DC4(Actor *);
Vec *func_00344E88(Actor *);
s32 func_0034C7F0(void *, Vec, s128, s32, f32, f32);
s32 func_00350FA8(Name *, const char *);
void *func_00344DA0(Actor *);
Node *func_0031AF8C(void *, Name *, s32, f32);
f32 func_0057F64C(f32);
void func_003452F8(Actor *, s128, f32 (*)(f32), f32, f32);
void func_00349B50(void *, const char *);
s32 func_0033F41C(Actor *, Query *);
extern const char D_0070A110[], D_0070A120[];

s32 func_00582F40(Action *self)
{
    Actor *actor = self->actor;
    if (!self->fired && func_00344DC4(actor) >= 16.0f) {
        /* matching device: reuse s3 across both flag writes and the intervening calls. */
        register s32 one asm("s3") = 1;
        Vec point = launchPoint(func_00344E88(actor));
        func_0034C7F0(self->target, point, actor->facing, self->kind, 50.0f, self->scale);
        if (self->clip) {
            Name name;
            func_00350FA8(&name, self->clip);
            func_0031AF8C(func_00344DA0(actor), &name, 0, 1.0f)->part->enabled = one;
        }
        /* matching device: keep the second flag write dependent on the saved register. */
        asm("" : "+r"(one));
        func_003452F8(actor, actor->facing, func_0057F64C, -5.0f, 0.3f);
        func_00349B50(actor->sound, D_0070A110);
        func_00349B50(actor->sound, D_0070A120);
        if (self->clearFlag)
            actor->flags &= ~0x40;
        self->fired = one;
    }
    Query query;
    query.type = 0x3D;
    query.range = 50.0f;
    query.flags = 0x10;
    return func_0033F41C(actor, &query);
}
}
