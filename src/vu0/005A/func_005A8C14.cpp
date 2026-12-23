/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

/* The two words at D_007107C8 look like a handler and its receiver adjustment. */
typedef struct { s32 fn; s32 delta; } Handler;

typedef struct {
    u8 pad0[0xE0];
    v4sf vE0;
    u8 padF0[0x200 - 0xF0];
    f32 f200;
    f32 f204;
    u8 pad208[8];
    v4sf v210;
    v4sf v220;
    v4sf v230;
    f32 f240;
    f32 f244;
    u8 pad248[4];
    f32 f24C;
    f32 f250;
    f32 f254;
    u8 pad258[0x2E8 - 0x258];
    u8 effect[0x3D0 - 0x2E8];
    u8 sound[0x48C - 0x3D0];
    s32 f48C;
    u8 pad490[0x840 - 0x490];
    s32 f840;
    u8 pad844[0x8B8 - 0x844];
    s32 f8B8;
    f32 f8BC;
    f32 f8C0;
} Body;

typedef struct {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[0x2C - 0x24];
    Handler next;
    bool strong;
} Self;

typedef struct { u8 pad0[0x40]; s32 enabled; } Part;
typedef struct { u8 pad0[0x140]; Part *part; } Node;
struct Params { f32 start, end, rate; };
struct Name { s128 key[2]; Params params; };

static inline v4sf SetY(v4sf v, f32 y)
{
    v4si low;
    /* matching device: insert Y while retaining the low word of the input. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (v4sf)__builtin_mips5900_pcpyld(hi, (v2di)low);
}
static inline v4sf Scale(v4sf v, f32 s) { return __builtin_mips5900_vmulf(15, v, s, v); }
static inline v4sf Add(v4sf a, v4sf b) { return __builtin_mips5900_vadd(15, a, b, a); }

extern "C" {
void func_0031AE0C(Params *, f32, f32, f32);
s32 func_00350F54(s32, s32, void *);
void *func_00344DA0(Body *);
Node *func_0031AF8C(void *, Name *, s32, f32);
s32 func_00351218(Self *);
void func_00344798(Body *);
v4sf func_0047DACC(v4sf, f32);
f32 func_0044C3A8(v4sf);
void func_0033E2AC(Body *, s32);
void func_00332428(void *, s32);
void func_003497A8(void *, s32);
extern const char D_007107D0[];
extern const Handler D_007107C8;
}

/* Set up the knockback state: launch velocity, animation and, for the weak form, effect and sound. */
extern "C" s32 func_005A8C14(Self *self)
{
    Name name;
    Params params;
    Body *body = self->body;
    body->f48C = 0x1040;
    body->f840 = 27;
    func_00344798(body);
    body->f8B8 = 3;
    body->f8C0 = 1.0f;
    body->f8BC = 0.4f;

    f32 scale = 0.5f;
    f32 height = 72.0f;
    if (self->strong) {
        scale = 0.75f;
        height = 64.0f;
    }
    v4sf motion = SetY(body->v210, body->f24C);
    v4sf v = Add(Scale(body->vE0, -0.3f), Scale(motion, scale));
    v = SetY(v, height);
    body->v220 = body->v230 = body->v210 = func_0047DACC(v, 0.0f);
    body->f200 = body->f204 = 0.0f;
    f32 speed = func_0044C3A8(v);
    body->f250 = body->f254 = body->f24C = speed;
    body->f240 = body->f244 = 0.0f;
    func_0033E2AC(body, 12);

    f32 end = self->strong ? 8.0f : 10.0f;
    f32 rate = 1.0f;
    func_0031AE0C(&params, rate, 0.0f, end);
    func_00350F54((s32)&name, (s32)D_007107D0, &params);
    Node *node = func_0031AF8C(func_00344DA0(body), &name, 2, rate);
    node->part->enabled = 1;
    if (!self->strong) {
        func_00332428(body->effect, 11);
        func_003497A8(body->sound, 23);
    }
    s32 fn = D_007107C8.fn;
    s32 delta = D_007107C8.delta;
    self->next.fn = fn;
    self->next.delta = delta;
    return func_00351218(self);
}
