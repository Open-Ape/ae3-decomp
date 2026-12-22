/* matching device: -mvu0-use-vf1-vf31 enables the scaled end point.
   -fno-optimize-sibling-calls keeps the cases on the same exit. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

struct Point;

/* The selector keeps the vector address and its lane number on the stack. */
struct Lane {
    Point *const p;
    const s32 index;
    Lane(Point *p, s32 i) : p(p), index(i) {}
    operator f32() const;
};

struct Point {
    s128 q;
    Point(s128 v) : q(v) {}
    Lane operator[](s32 i) { return Lane(this, i); }
};

inline Lane::operator f32() const
{
    s128 shifted;
    f32 value;
    /* matching device: shift the requested word down after the three EE delay slots. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(index * 4), "r"(p->q));
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(shifted));
    return value;
}

struct Effect { u8 data[0xE0]; };
struct Model { u8 pad[0x30]; u8 visible; };

/* W of the point is the fraction of the segment before the contact. */
struct Hit {
    s128 point, normal;
    s32 word20, word24, word28;
    u8 found;
};

/* Layout inferred from the state dispatch, the segment query and the four effects. */
struct Beam {
    u8 pad00[0x60];
    s32 step;
    u8 pad64[8];
    f32 timer;
    u8 pad70[8];
    u8 disabled;
    u8 pad79[0x63];
    Model *model;
    u8 padE0[0x10];
    Vec position, direction;
    u8 pad110[0x10];
    f32 dt, length, scale;
    u8 pad12C[0x14];
    Effect muzzle, tip, flash, impact;
    u8 pad4C0[0xE0];
    u8 contact;

    s32 activeStep() const
    {
        s32 state = -1;
        if (!disabled && !(timer > 0.0f))
            state = step;
        return state;
    }
};

extern "C" {
void func_00104470(Beam *, s32);
f32 func_001044B8(Beam *, s32);
void func_00103DD8(Beam *);
void func_0020AF68(Beam *);
void func_0010CD14(Effect *);
void func_0010CD9C(Effect *);
void func_0010D0BC(Effect *, s128);
void func_0010D098(Effect *, f32);
void func_0029023C(Hit *, s128, s128, s32, s32, s32);
}

/* matching device: single-instruction maximum. */
static inline f32 Max(f32 a, f32 b)
{
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline s128 end(Beam *p)
{
    Vec dir = p->direction;
    Vec pos = p->position;
    Vec delta = __builtin_mips5900_vmulf(15, dir, p->length, dir);
    return (s128)__builtin_mips5900_vadd(15, pos, delta, pos);
}

static inline void touch(Beam *p, const Hit &hit)
{
    Point point(hit.point);
    p->length *= point[3];
    if (!p->contact) {
        p->contact = 1;
        func_0010CD9C(&p->tip);
        func_0010CD14(&p->impact);
    }
    func_0010D0BC(&p->impact, hit.normal);
}

extern "C" void func_00486F0C(Beam *p)
{
    Hit hit;
    switch (p->activeStep()) {
    case 0:
        func_00104470(p, 1);
        func_0010CD14(&p->muzzle);
        p->contact = 0;
        p->timer = 1.2f;
        p->length = 10.0f;
        break;
    case 1:
        p->model->visible = 1;
        func_0010CD14(&p->flash);
        func_0010CD14(&p->tip);
        func_00104470(p, 1);
        break;
    case 2:
        p->length += p->dt * 8000.0f;
        func_0029023C(&hit, (s128)p->position, end(p), 0, 0, 0);
        if (hit.found)
            touch(p, hit);
        break;
    case 3:
        p->length += p->dt * 800.0f;
        func_0029023C(&hit, (s128)p->position, end(p), 0, 0, 0);
        if (hit.found)
            touch(p, hit);
        if (func_001044B8(p, 1) > 1.0f)
            func_00104470(p, 1);
        break;
    case 4: {
        p->scale -= p->dt * 0.5f;
        func_0029023C(&hit, (s128)p->position, end(p), 0, 0, 0);
        if (hit.found) {
            Point point(hit.point);
            p->length *= point[3];
            func_0010D0BC(&p->impact, hit.normal);
        }
        f32 scale = Max(p->scale, 0.2f);
        func_0010D098(&p->muzzle, scale);
        func_0010D098(&p->tip, scale);
        func_0010D098(&p->flash, scale);
        func_0010D098(&p->impact, scale);
        if (p->scale <= 0.0f) {
            func_0010CD9C(&p->muzzle);
            func_0010CD9C(&p->tip);
            func_0010CD9C(&p->flash);
            func_0010CD9C(&p->impact);
            p->scale = 0.0f;
            func_00103DD8(p);
            func_0020AF68(p);
        }
        break;
    }
    }
}
