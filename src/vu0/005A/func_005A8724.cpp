/* matching device: -mvu0-use-vf1-vf31 enables the vector scale. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

/* The two words at D_00710740 look like a handler and its receiver adjustment. */
typedef struct {
    s32 fn;
    s32 delta;
} Handler;

typedef struct {
    u8 pad0[0x128];
    f32 f128;
    f32 f12C;
    u8 pad130[8];
    f32 f138;
    f32 f13C;
    f32 f140;
    u8 pad144[0x200 - 0x144];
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
    u8 sound[0x84C - 0x3D0];
    s32 f84C;
} Body;

typedef struct {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[0x2C - 0x24];
    Handler next;
    s32 arg;
    u8 hit;
    u8 strong;
} Self;

typedef struct {
    u8 pad0[0x40];
    s32 enabled;
} Part;

typedef struct {
    u8 pad0[0x140];
    Part *part;
} Node;

/* A bone name as built by func_00350FA8. */
typedef struct {
    u8 data[0x30];
} Name;

typedef struct Random Random;

/* Replace Y, preserving X and the upper pair. */
static inline v4sf SetY(v4sf v, f32 y)
{
    v4si low;
    /* matching device: insert Y while retaining the low word of the input. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (v4sf)__builtin_mips5900_pcpyld(hi, (v2di)low);
}

extern "C" {
/* The packed Y replacement takes and returns the entire vector. */
v4sf func_0047DACC(v4sf, f32);
f32 func_0044C3A8(v4sf);
void func_00332428(void *, s32);
void func_00349B50(void *, const char *);
void func_00348C24(s32, s32);
void func_0020C0F8(f32, f32, f32, f32);
struct State *func_0033E0CC(Body *, u8, s32);
s32 func_00350FA8(s32, s32);
f32 func_0036F548(void *, f32, f32);
void *func_00344DA0(Body *);
Node *func_0031AF8C(void *, Name *, s32, f32);
s32 func_00351218(Self *);
extern Random D_00698E48;
extern const Handler D_00710740;
extern const char D_00710748[]; /* "COM2_Landing_M" */
extern const char D_00710758[]; /* "dmg_s_midf3" */
}

/* Reset movement, play the landing sound and hand off to the hit or recovery state. */
extern "C" s32 func_005A8724(Self *self)
{
    Body *body = self->body;
    f32 zero = 0.0f;
    Name name;
    Node *node;
    f32 speed;
    f32 r;

    body->f13C = body->f140 = body->f138 = zero;
    body->f128 = body->f12C = zero;
    func_00332428(body->effect, 9);
    func_00349B50(body->sound, D_00710748);
    func_00348C24((s32)body->sound, 4);
    func_0020C0F8(0.2f, 2.0f, 0.4f, zero);
    if (self->hit) {
        return (s32)func_0033E0CC(body, 0, self->arg);
    }
    func_00350FA8((s32)&name, (s32)D_00710758);
    speed = func_0036F548(&D_00698E48, 1.0f, 1.5f);
    if (self->strong)
        speed += 1.1f;
    node = func_0031AF8C(func_00344DA0(body), &name, 0, speed);
    v4sf v = SetY(body->v210, body->f24C);
    v = __builtin_mips5900_vmulf(15, v, 0.5f, v);
    v = SetY(v, 50.0f);
    node->part->enabled = 1;
    body->v220 = body->v230 = body->v210 = func_0047DACC(v, zero);
    body->f200 = body->f204 = zero;
    r = func_0044C3A8(v);
    s32 first = D_00710740.fn;
    s32 second = D_00710740.delta;

    /* matching device: reuse the handler address register for the status. */
    register s32 status asm("t7") = 10;
    body->f250 = body->f254 = body->f24C = r;
    body->f240 = body->f244 = zero;
    /* matching device: prepare the state argument before the status store. */
    register Self *arg asm("a0") = self;
    /* matching device: update the body status before publishing the next handler. */
    __asm__("sw %1,%0" : "=m"(body->f84C) : "r"(status), "r"(arg));
    self->next.fn = first;
    self->next.delta = second;
    return func_00351218(arg);
}
