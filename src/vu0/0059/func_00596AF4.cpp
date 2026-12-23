#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

struct Handler { s32 fn, delta; };
struct Clip { s128 data[3]; };
struct Part { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Part *part; };
struct Body {
    u8 pad0[0x200];
    f32 f200, f204;
    u8 pad208[8];
    v4sf v210, v220, v230;
    f32 f240, f244;
    u8 pad248[4];
    f32 f24C, f250, f254;
};
struct Target {
    u8 pad[0x200];
    u8 data[0x40];
    f32 time, length;
    f32 (*curve)(f32);
    f32 start, end, value;
};
struct Link { u8 pad[0x38]; Target *target; };
struct Self {
    u8 pad[0x20];
    Body *body;
    u8 pad24[8];
    Link *link;
    Handler next;
};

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
extern const char D_0070D350[];
extern const Handler D_0070D5E8;
extern f32 D_00635488;
v4sf func_0047DACC(v4sf, f32);
f32 func_0044C3A8(v4sf);
void func_00350FA8(Clip *, const char *);
void *func_00344DA0(Body *);
Node *func_0031AF8C(void *, Clip *, s32, f32);
f32 func_0057F64C(f32);
void func_003319A4(void *, s128, f32 (*)(f32), f32);
s32 func_00351218(Self *);

s32 func_00596AF4(Self *self)
{
    Body *body = self->body;
    f32 zero = 0.0f;
    Clip clip;
    func_00350FA8(&clip, D_0070D350);
    Node *node = func_0031AF8C(func_00344DA0(body), &clip, 5, 1.0f);
    v4sf v = SetY(body->v210, body->f24C);
    v = __builtin_mips5900_vmulf(15, v, 0.7f, v);
    v = SetY(v, -12.0f);
    node->part->enabled = 1;
    body->v220 = body->v230 = body->v210 = func_0047DACC(v, zero);
    body->f200 = body->f204 = zero;
    f32 r = func_0044C3A8(v);
    Target *target = self->link->target;
    body->f250 = body->f254 = body->f24C = r;
    body->f240 = body->f244 = zero;
    func_003319A4(target->data, 0, func_0057F64C, D_00635488 * 20.0f);
    f32 length = D_00635488 * 20.0f;
    target->time = zero;
    f32 time;
    self->next.fn = D_0070D5E8.fn;
    self->next.delta = D_0070D5E8.delta;
    target->start = 1.5f;
    target->value = zero;
    target->curve = func_0057F64C;
    target->length = length;
    /* matching device: the unused memory operand keeps the first store to time. */
    __asm__("min.s %0,%1,%2" : "=f"(time) : "f"(zero), "f"(length), "m"(target->time));
    target->time = time;
    target->end = 1.5f;
    return func_00351218(self);
}
}
