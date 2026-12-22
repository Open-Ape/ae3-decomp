#include "common.h"
#include "m2c_ee_packed.h"

struct Body {
    u8 pad0[0x144];
    f32 current, duration;
    f32 (*curve)(f32);
    s32 active;
    f32 start, from, to;
    u8 pad160[0x260 - 0x160];
    s128 offset;
};

struct Self {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[0xC0 - 0x24];
    s128 target;
    u8 padD0[0x16C - 0xD0];
    bool flag16C, flag16D, flag16E, flag16F, stopped;
    s32 timer;
    f32 elapsed;
};

struct Part {
    u8 pad[0x40];
    s32 enabled;
};
struct Node {
    u8 pad[0x140];
    Part *part;
};
/* Offsets follow the three scalar stores and the two quadwords of name data. */
struct Range { f32 start, end, rate; };
struct Name { s128 key[2]; Range params; };

extern "C" {
void func_00345570(Body *, f32);
/* matching device: the definition takes a vector and an s32 mode; here the mode is a curve function. */
void func_003452F8(Body *, s128, f32 (*)(f32), f32, f32);
void func_0031AE0C(Range *, f32, f32, f32);
s32 func_00350F54(s32, s32, void *);
void *func_00344DA0(Body *);
/* matching device: the definition returns the player itself; only its part field is used here. */
Node *func_0031AF8C(void *, Name *, s32, f32);
f32 func_00345160(Body *);
f32 func_0057F644(f32);
f32 func_0057F64C(f32);
extern const char D_0070B8E8[];
}

/* matching device: preserve min.s with two constant operands. */
static inline f32 Min(f32 a, f32 b)
{
    f32 r;
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

extern "C" void func_0058BCD8(Self *self)
{
    f32 zero = 0.0f;
    f32 speed = 2.0f;
    Body *body = self->body;
    Name name;
    Range range;
    Range *params = &range;
    func_00345570(body, speed);
    func_003452F8(body, self->target, func_0057F64C, 3.0f, 0.3f);
    func_0031AE0C(params, 1.0f, speed, 40.0f);
    func_00350F54((s32)&name, (s32)D_0070B8E8, params);
    Node *node = func_0031AF8C(func_00344DA0(body), &name, 0, 2.5f);
    f32 angle = -2.2689276f;
    body->start = angle;
    body->duration = 0.35f;
    /* matching device: the restricted pointer lets the part store move between the body stores. */
    Part *__restrict part = node->part;
    body->current = zero;
    /* matching device: assemble the four lanes with ppacw. */
    s128 zw = m2c_ee_ppacw_bits(zero, -1.5f);
    body->to = 0.8726645f;
    f32 start = Min(zero, 0.35f);
    part->enabled = 1;
    body->from = angle;
    body->curve = func_0057F644;
    body->current = start;
    s128 xy = m2c_ee_ppacw_bits(zero, zero);
    body->active = 1;
    body->offset = m2c_ee_ppacw(zw, xy);
    self->stopped = func_00345160(body) == zero;
    self->elapsed = zero;
    self->flag16D = false;
    self->flag16C = false;
    self->flag16E = false;
    self->flag16F = false;
    self->timer = 0;
}
