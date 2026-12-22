#include "common.h"

/* Layout inferred from the two timing fields and the three successive name lookups. */
struct Body {
    u8 pad[0x3D0];
    u8 effect[0x480];
    bool flag;
    u8 gap[0x67];
    s32 mode;
};
struct Action {
    u8 pad[32];
    Body *body;
    u8 gap[0x144];
    s32 time, total;
    bool alt;
};
struct Entry { u8 pad[0x40]; s32 flag; };
struct Target { u8 pad[0x140]; Entry *entry; };
struct Name { u8 data[48]; };
extern "C" {
extern f32 D_00635484;
extern u8 D_00698E48[], D_00709A50[], D_00709A60[], D_00709A70[], D_00709A80[];
s32 func_00350FA8(s32, s32);
Target *func_00344DA0(Body *);
Target *func_0031AF8C(Target *, Name *, s32, f32);
void func_003497A8(void *, s32);
f32 func_0036F4D4(void *);

void func_00580960(Action *self)
{
    Name first, second, third, last;
    Body *body = self->body;
    body->flag = false;
    s32 ticks = 20;
    if (!self->alt)
        ticks = 8;
    body->mode = 3;
    self->total = (s32)(D_00635484 * 60.499996f * 0.016666666f);
    self->time = (s32)((ticks + 0.499999f) * D_00635484 * 0.016666666f);
    s32 kind;
    if (self->alt) {
        Name *b = &second;
        Name *c = &third;
        func_00350FA8((s32)&first, (s32)D_00709A50);
        func_00350FA8((s32)b, (s32)D_00709A60);
        func_00350FA8((s32)c, (s32)D_00709A70);
        Target *p = func_0031AF8C(func_00344DA0(body), &first, 3, 1.0f);
        p->entry->flag = 1;
        Target *next = func_0031AF8C(p, b, 0, 1.0f);
        next->entry->flag = 1;
        p = func_0031AF8C(next, c, 0, 1.0f);
        p->entry->flag = 1;
#ifdef VERSION_SCPS_15096
        func_003497A8(body->effect, 41);
#else
        func_003497A8(body->effect, 42);
#endif
    } else {
        Name *d = &last;
        func_00350FA8((s32)d, (s32)D_00709A80);
        func_0031AF8C(func_00344DA0(body), d, 3, 1.0f)->entry->flag = 1;
#ifdef VERSION_SCPS_15096
        kind = func_0036F4D4(D_00698E48) < 0.7f ? 42 : 43;
#else
        kind = func_0036F4D4(D_00698E48) < 0.7f ? 43 : 44;
#endif
        func_003497A8(body->effect, kind);
    }
}
}
