#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
typedef float Vec __attribute__((vector_size(16)));

/* matching device: -fno-optimize-sibling-calls keeps the calls on both exit paths. */

/* The next state stores a function and an adjustment at D_00710CC0. */
struct Handler {
    void *fn;
    s32 delta;
};

struct Body {
    u8 pad0[0x20];
    s128 pos;
    u8 pad30[0x5C - 0x30];
    f32 yaw;
    u8 pad60[0xD0 - 0x60];
    s128 velocity;
    u8 padE0[0x240 - 0xE0];
    f32 f240;
    f32 f244;
    u8 pad248[4];
    f32 f24C;
    f32 f250;
    f32 f254;
    u8 pad258[0x84C - 0x258];
    s32 alive;
};

struct Self {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[0x2A - 0x24];
    u8 hidden;
    u8 pad2B;
    Handler next;
    u8 pad34[4];
    s64 serial;
    s128 point;
    f32 speed;
    u8 pad54[0x6D - 0x54];
    u8 active;
};

/* The effect gets its own table and owner after base initialization. */
struct Effect {
    const void *vt;
    u8 pad4[0x60 - 4];
    Body *owner;
    u8 pad64[0x70 - 0x64];
};

struct Settings {
    u8 pad0[0x28];
    f32 size;
};
struct Game {
    u8 pad0[0xF0];
    Settings *settings;
};

extern "C" {
s128 func_0047DACC(s128, f32);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_0035179C(Effect *, Body *, s64, s32, s128 *, s128 *, f32);
void func_0031C314(void *, Effect *);
void func_00351218(Self *);
void func_005AC120(Self *);
extern Game *D_00697CF4;
extern void *D_00697CF8;
extern const u8 D_006B36C0[];
extern const Handler D_00710CC0;
}

/* matching device: ppacw pair packing of a float vector, z and w first. */
static inline s128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    return m2c_ee_vec4_bits(x, y, z, w);
}

/* matching device: emit max.s followed by min.s. */
static inline f32 Clamp(f32 value, f32 limit)
{
    return (value >? -limit) <? limit;
}

/* Update the turn angle and spawn an effect when speed is nonzero. */
extern "C" void func_005ABCE8(Self *self)
{
    Body *body = self->body;

    if (body->alive == 0) {
        __builtin_memcpy(&self->next, &D_00710CC0, sizeof(Handler));
        func_00351218(self);
        return;
    }
    f32 speed = 6.0f;
    f32 turn = -24.0f;
    if (self->active && !self->hidden) {
        speed = turn = 0.0f;
        body->velocity = Vec4(0.0f, -5.0f, 0.0f, 0.0f);
        body->f240 = body->f244 = body->f250 = body->f254 = body->f24C = turn;
    }
    if (speed != 0.0f) {
        s128 *point = &self->point;
        s128 dir = func_0047DACC(body->pos, body->yaw);
        s128 zero = func_0044BD3C(0.0f, 0.0f, 0.0f, 0.0f);
        *point = (s128)__builtin_mips5900_vadd(15, (Vec)dir, (Vec)zero, (Vec)dir);
        self->speed = speed;
        f32 size = D_00697CF4->settings->size;
        Effect *effect = (Effect *)::operator new(sizeof(Effect));
        func_0035179C(effect, body, self->serial, 0, point, point, size);
        effect->vt = D_006B36C0;
        effect->owner = body;
        func_0031C314(D_00697CF8, effect);
    }
    body->f240 = 0.0f;
    f32 yaw = Clamp(body->f24C + turn, 360.0f);
    /* matching device: finish both clamps before storing the second reset. */
    __asm__("" : "+f"(yaw) : : "memory");
    body->f250 = body->f254 = body->f24C = yaw;
    body->f244 = 0.0f;
    func_005AC120(self);
}
