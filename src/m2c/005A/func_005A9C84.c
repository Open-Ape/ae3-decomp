#include "common.h"
#include "m2c_ee_packed.h"

/* Next state: a function and an adjustment, as stored at D_00710948. */
typedef struct {
    void *fn;
    s32 delta;
} Handler;

typedef struct {
    u8 pad0[0x200];
    f32 f200;
    f32 f204;
    u8 pad208[8];
    s128 v210;
    s128 v220;
    s128 v230;
    f32 f240;
    f32 f244;
    u8 pad248[4];
    f32 f24C;
    f32 f250;
    f32 f254;
    u8 pad258[0x48C - 0x258];
    s32 flags;
    u8 pad490[0x840 - 0x490];
    s32 pose;
} Body;

typedef struct {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[0x2C - 0x24];
    Handler next;
    s32 timer;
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

s128 func_0047DACC(s128, f32);
f32 func_0044C3A8(s128);
void func_00350FA8(Name *, const char *);
void *func_00344DA0(Body *);
Node *func_0031AF8C(void *, Name *, s32, f32);
void func_00344FF8(Body *, s32);
s32 func_00351218(Self *);
extern f32 D_00635484;
extern const Handler D_00710948;

/* matching device: ppacw pair packing of a float vector, x and y first. */
static inline s128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* Prick state entry: resets the body vectors, restarts the timer, plays the prick damage motion, then hands over
 * to the next state. */
s32 func_005A9C84(Self *self)
{
    Body *body = self->body;
    f32 zero = 0.0f;
    s128 still;
    Name name;
    f32 r;

    body->flags = 0x1330;
    still = Vec4(zero, zero, zero, zero);
    body->pose = 0x25;
    body->v220 = body->v230 = body->v210 = func_0047DACC(still, zero);
    body->f200 = body->f204 = zero;
    r = func_0044C3A8(still);
    body->f250 = body->f254 = body->f24C = r;
    body->f240 = body->f244 = zero;
    self->timer = D_00635484 * 10.4999981f * 0.016666666f;
    func_00350FA8(&name, "dmg_s_prick");
    func_0031AF8C(func_00344DA0(body), &name, 0, 1.0f)->part->enabled = 1;
    func_00344FF8(body, 8);
    self->next = D_00710948;
    return func_00351218(self);
}
