#include "common.h"
#include "m2c_ee_packed.h"

/* Next state: a function and an adjustment, as stored at D_00710C90. */
typedef struct {
    void *fn;
    s32 delta;
} Handler;

typedef struct {
    u8 pad0[0x160];
    u8 angle[0x240 - 0x160];
    f32 f240;
    f32 f244;
    u8 pad248[4];
    f32 f24C;
    f32 f250;
    f32 f254;
    u8 pad258[8];
    s128 color;
    u8 pad270[0x3D0 - 0x270];
    u8 sound[0x48C - 0x3D0];
    s32 flags;
} Body;

typedef struct {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[0x2A - 0x24];
    u8 hidden;
    u8 pad2B;
    Handler next;
    u8 pad34[4];
    s64 serial;
    u8 pad40[0x60 - 0x40];
    s32 timer;
    s32 blink;
    f32 heading;
    u8 pad6C;
    u8 active;
} Self;

f32 func_003320BC(void *, f32, f32, f32);
void func_00349B50(void *, const void *);
s32 func_00350970(void);
s32 func_00351218(Self *);
s32 func_005AC120(Self *);
extern f32 D_00635484;
extern s64 D_006A2F28;
extern u8 D_00710C38[];
extern const Handler D_00710C90;

/* matching device: ppacw pair packing of a float vector, x and y first. */
static inline s128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* One state tick: wraps the heading, picks the body color, counts down the blink and state timers and switches to
 * the next state when the state timer runs out. */
s32 func_005ABA1C(Self *self)
{
    Body *body = self->body;

    func_003320BC(body->angle, self->heading, -3.1415927f, 3.1415927f);
    body->color = func_00350970() == 0 ? Vec4(0.0f, 7.0f, 1.0f, 0.0f) : Vec4(0.0f, 6.0f, 6.0f, 0.0f);
    if (self->active && !self->hidden) {
        body->f240 = body->f244 = body->f250 = body->f254 = body->f24C = 0.0f;
    }
    if (--self->blink == 0) {
        s64 serial = D_006A2F28++;
        self->serial = serial;
        self->blink = D_00635484 * 12.499998f * 0.016666666f;
        body->flags &= ~0x2000;
        func_00349B50(body->sound, D_00710C38);
    }
    if (--self->timer == 0) {
        self->next = D_00710C90;
        return func_00351218(self);
    } else {
        return func_005AC120(self);
    }
}
