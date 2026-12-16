#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

/* matching device: pack scalar pairs with EE ppacw */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

extern "C" {
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0044C39C(v4sf);
f32 func_0044C3A8(v4sf);
f32 func_0044C3B8(v4sf);
s128 func_0044C3C8(s128, f32);
v4sf func_0044C3DC(v4sf, v4sf);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
Matrix *func_00359E74(Matrix *, u128);
}

static inline u128 AxisAngle(u128 axis, f32 rad)
{
    f32 half = rad * 0.5f;
    f32 sn = func_0036DA14(half);
    v4sf xyz = F(axis);
    u128 scaled = Q(__builtin_mips5900_vmulf(15, xyz, sn, xyz));
    return func_0044C3C8(scaled, func_0036DBF4(half));
}

static inline u128 Euler(u128 angle)
{
    u128 axis = Q((v4si)func_0044BD3C(1.0f,0.0f,0.0f,0.0f));
    u128 x = AxisAngle(axis, func_0044C39C(F(angle)));
    axis = Q((v4si)func_0044BD3C(0.0f,1.0f,0.0f,0.0f));
    u128 y = AxisAngle(axis, func_0044C3A8(F(angle)));
    axis = Q((v4si)func_0044BD3C(0.0f,0.0f,1.0f,0.0f));
    u128 z = AxisAngle(axis, func_0044C3B8(F(angle)));
    return Q(func_0044C3DC(func_0044C3DC(F(z), F(y)), F(x)));
}

static inline Matrix Rotation(u128 q)
{
    Matrix tmp;
    return *func_00359E74(&tmp, q);
}

static inline f32 reduce_period(f32 value, f32 period) {
    f32 q = value / period;
    /* matching device: convert using the EE rounding mode */
    __asm__("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(q));
    return value - q * period;
}

static inline f32 wrap_angle(f32 angle) {
    if (angle < 0.0f) {
        return reduce_period(angle - 3.1415927f, 6.2831855f) + 3.1415927f;
    }
    return reduce_period(angle + 3.1415927f, 6.2831855f) - 3.1415927f;
}

struct Yaw { f32 angle; void wrap() { angle = wrap_angle(angle); } };
struct Fn {};
struct iterator { void **p; };
struct Obj {
    u8 pad[0x160];
    iterator first,last;
    u32 field;
    s32 *left, *right;
    s32 pad2;
    Yaw yaw;
    u8 gap[0xC];
    void **a;
    s32 pad3;
    void **b;
    u8 gap2[0xC];
    f32 speed;
    v4sf offset;
    v4sf angles;
    v4sf delta;
    u128 scale;
};
extern "C" {
void func_00378728(void **);
f32 func_00377CB8(f32);
void func_005E1250(Obj *);
void func_005E13EC(Obj *);
s32 func_0037EE30(s32 *,Matrix *,s32);
Fn func_005DFC8C(iterator,iterator,Fn);
}

extern "C" void func_005E091C(Obj *self)
{
    func_00378728(self->b);
    func_00378728(self->a);
    self->angles = __builtin_mips5900_vadd(15,self->angles,self->delta,self->angles);
    f32 x = func_00377CB8(func_0044C39C(self->angles));
    f32 y = func_00377CB8(func_0044C3A8(self->angles));
    f32 z = func_00377CB8(func_0044C3B8(self->angles));
    self->angles = (v4sf)func_0044BD3C(x, y, z, 0.0f);
    u128 scale = self->scale;
    f32 sx = func_0036DBF4(func_0044C39C(self->angles));
    f32 sy = func_0036DA14(func_0044C3A8(self->angles));
    f32 sz = func_0036DBF4(func_0044C3B8(self->angles));
    v4sf v = (v4sf)func_0044BD3C(sx, sy, sz, 0.0f);
    /* matching device: use the direction register for the VU product */
    v4sf dir = v;
    v4sf factor = F(scale);
    asm("vmul.xyzw %0,%1,%0" : "+j"(dir) : "j"(factor));
    self->offset = dir;
    func_005E1250(self);
    self->yaw.angle += self->speed;
    self->yaw.wrap();
    func_005E13EC(self);
    Matrix m = Rotation(Euler(MakeVec4(0.0f,self->yaw.angle,0.0f,0.0f)));
    func_0037EE30(self->left,&m,1);
    func_0037EE30(self->right,&m,1);
    iterator last = self->last;
    iterator first = self->first;
    func_005DFC8C(first,last,Fn());
}
