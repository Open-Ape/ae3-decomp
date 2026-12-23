#include "common.h"
#include "m2c_ee_packed.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

/* Next state: a function and an adjustment, as stored at D_0070FC78. */
typedef struct {
    void *fn;
    s32 delta;
} Handler;

typedef struct {
    u8 pad0[4];
    void *model;
    u8 pad8[8];
    f32 f10;
    f32 f14;
    u8 pad18[8];
    v4sf v20;
    v4sf v30;
    v4sf v40;
    f32 f50;
    f32 f54;
    u8 pad58[4];
    f32 f5C;
    f32 f60;
    f32 f64;
    u8 pad68[0x476 - 0x68];
    u8 f476;
    u8 f477;
    u8 pad478[0x48C - 0x478];
    s32 flags;
} Body;

typedef struct {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[0x2C - 0x24];
    Handler next;
    u8 pad34[0x38 - 0x34];
    s32 timer[4];
} Self;

/* matching device: pextlw puts y into lane 1 of the vector, as the EE vector set does. */
static inline v4sf SetY(v4sf v, f32 y)
{
    v4si low;
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (v4sf)__builtin_mips5900_pcpyld(hi, (v2di)low);
}

/* matching device: ppacw pair packing of a float vector, x and y first. */
static inline v4sf Vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return (v4sf)m2c_ee_ppacw(zw, xy);
}

v4sf func_0047DACC(v4sf, f32);
f32 func_0044C3A8(v4sf);
void func_00323938(void *, s32);
void func_001656F4(s32);
s32 func_00351218(Self *);
extern f32 D_00635484;
extern const Handler D_0070FC78;

/* State entry: lifts the body speed by 10 and resets the body vectors, restarts the model, sets four timers, then
 * hands over to the next state. */
s32 func_005A3F04(Self *self)
{
    Body *body = self->body;
    f32 zero = 0.0f;
    v4sf v;
    f32 r;
    void *model;

    v = SetY(body->v20, body->f5C);
    v = __builtin_mips5900_vadd(15, v, Vec4(zero, 10.0f, zero, zero), v);
    body->flags = 0x1320;
    body->v30 = body->v40 = body->v20 = func_0047DACC(v, zero);
    body->f10 = body->f14 = zero;
    r = func_0044C3A8(v);
    model = body->model;
    body->f60 = body->f64 = body->f5C = r;
    body->f50 = body->f54 = zero;
    body->f476 = 1;
    body->f477 = 0;
    func_00323938(model, 0);
    self->timer[0] = D_00635484 * 20.499998f * 0.016666666f;
    self->timer[1] = D_00635484 * 38.499996f * 0.016666666f;
    self->timer[2] = D_00635484 * 70.49999f * 0.016666666f;
    self->timer[3] = D_00635484 * 90.49999f * 0.016666666f;
    func_001656F4(0);
    self->next = D_0070FC78;
    return func_00351218(self);
}
