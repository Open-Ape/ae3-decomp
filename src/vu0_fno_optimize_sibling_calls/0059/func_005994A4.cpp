#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector add. */
/* matching device: -fno-optimize-sibling-calls keeps the shared epilogue. */
typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the timer, the state transition and the effect constructor. */
struct Handler {
    void *fn;
    s32 delta;
};

struct Body {
    u8 pad0[0x20];
    s128 pos;
    u8 pad30[0x5C - 0x30];
    f32 yaw;
    u8 pad60[0x240 - 0x60];
    s32 f240;
    s32 f244;
    u8 pad248[4];
    f32 f24C;
    f32 f250;
    f32 f254;
};

struct Self {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[0x2A - 0x24];
    u8 hidden;
    u8 pad2B;
    Handler next;
    s32 arg;
    u8 pad38[8];
    s32 timer;
    f32 size;
    u8 pad48[8];
    s128 point;
    f32 speed;
    u8 pad64[0x78 - 0x64];
    s64 serial;
};

struct Effect {
    const void *vt;
    u8 pad4[0x60 - 4];
    Body *owner;
    u8 pad64[0x70 - 0x64];
};

extern "C" {
void *func_00334344(Body *, s32);
void func_00351324(Self *, void *);
void func_005998A4(Self *, f32);
s128 func_0047DACC(s128, f32);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_0035179C(Effect *, Body *, s64, s32, s128 *, s128 *, f32);
void func_0031C314(void *, Effect *);
void func_00351218(Self *);
void func_005996F4(Self *);
extern void *D_00697CF8;
extern const u8 D_006B2D40[];
extern const Handler D_0070E550;
}

extern "C" void func_005994A4(Self *self)
{
    f32 scale = 1.0f;
    Body *body = self->body;
    if (--self->timer == 0) {
        func_00351324(self, func_00334344(body, self->arg));
    } else if (self->timer > 0) {
        body->f244 = body->f240 = 0;
        body->f250 = body->f254 = body->f24C = 12.0f;
        scale = 0.4f;
    } else if (self->hidden) {
        __builtin_memcpy(&self->next, &D_0070E550, sizeof(Handler));
        func_00351218(self);
        return;
    }

    func_005998A4(self, scale);
    Body *owner = self->body;
    s128 *point = &self->point;
    s128 dir = func_0047DACC(owner->pos, owner->yaw);
    s128 height = func_0044BD3C(0.0f, 20.0f, 0.0f, 0.0f);
    *point = (s128)__builtin_mips5900_vadd(15, (Vec)dir, (Vec)height, (Vec)dir);
    self->speed = 6.0f;

    Effect *effect = (Effect *)::operator new(sizeof(Effect));
    f32 size = self->size;
    /* matching device: stage the constructor owner in a1 after loading the size. */
    register Body *ownerArg asm("a1") = owner;
    __asm__("" : "+r"(ownerArg));
    func_0035179C(effect, ownerArg, self->serial, 0, point, point, size);
    void *manager = D_00697CF8;
    effect->vt = D_006B2D40;
    effect->owner = owner;
    func_0031C314(manager, effect);
    func_005996F4(self);
}
