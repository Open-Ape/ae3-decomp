#include "common.h"
#include "m2c_ee_packed.h"

/* Next state: a function and an adjustment, as stored at D_00710CA8. */
typedef struct {
    void *fn;
    s32 delta;
} Handler;

typedef struct {
    u8 pad0[0x160];
    f32 f160;
    f32 f164;
    u8 pad168[8];
    f32 f170;
    f32 f174;
    f32 f178;
    u8 pad17C[0x200 - 0x17C];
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
    u8 pad258[8];
    s128 color;
    u8 pad270[0x48C - 0x270];
    s32 flags;
} Body;

typedef struct {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[0x2C - 0x24];
    Handler next;
    u8 pad34[4];
    s64 serial;
    u8 pad40[0x60 - 0x40];
    s32 timer;
} Self;

s128 func_0047DACC(s128, f32);
f32 func_0044C3A8(s128);
s32 func_00350970(void);
s32 func_00351218(Self *);
extern f32 D_00635484;
extern s64 D_006A2F28;
extern const Handler D_00710CA8;

/* matching device: ppacw pair packing of a float vector, x and y first. */
static inline s128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* State entry: resets the body vectors, restarts the blink timer and, in the second mode, sets the tilt and color,
 * then hands over to the next state. */
s32 func_005ABB94(Self *self)
{
    Body *body = self->body;
    f32 zero = 0.0f;
    s128 dir = Vec4(zero, -18.0f, zero, zero);
    f32 r;

    body->v220 = body->v230 = body->v210 = func_0047DACC(dir, zero);
    body->f200 = body->f204 = zero;
    r = func_0044C3A8(dir);
    body->flags &= ~0x2000;
    body->f250 = body->f254 = body->f24C = r;
    body->f240 = body->f244 = zero;
    {
        s64 serial = D_006A2F28++;
        self->serial = serial;
    }
    self->timer = D_00635484 * 5.49999857f * 0.016666666f;
    if (func_00350970() == 1) {
        body->f174 = body->f178 = body->f170 = -0.17453291f;
        body->f160 = body->f164 = zero;
        body->color = Vec4(zero, 3.0f, 4.0f, zero);
    }
    self->next = D_00710CA8;
    return func_00351218(self);
}
