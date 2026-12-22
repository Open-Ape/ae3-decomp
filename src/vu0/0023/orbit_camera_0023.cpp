#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations; vf0 is the constant (0, 0, 0, 1). */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
register v4sf unit asm("vf0");

#define PI 3.1415927f
#define TAU 6.2831855f

struct Lane;
struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
    Lane operator[](s32 i);
};
struct Matrix {
    Vec4 row[4];
    Matrix();
};

/* Layouts inferred from the calls and the field accesses. */
struct Event {
    virtual ~Event();
};
struct Buttons {
    u32 held, pressed;
    f32 leftX, leftY, rightX, rightY;
};
struct Pad {
    u8 pad0[0x18];
    Buttons buttons;         /* 0x18 */
};
struct RayHit {
    Vec4 pos;
    u8 pad10[0x1C];
    u8 hit;                  /* 0x2C */
};
struct OrbitCamera {
    u8 pad0[0x740];
    Vec4 eye;                /* 0x740 */
    Vec4 target;             /* 0x750 */
    u8 pad760[0x1D0];
    Vec4 leaders[2];         /* 0x930 */
    u8 pad950[8];
    s32 active[5];           /* 0x958 */
    u8 pad96C[4];
    Vec4 others[5];          /* 0x970 */
    u8 pad9C0[0xB4];
    f32 yaw;                 /* 0xA74 */
    f32 distance;            /* 0xA78 */
    u8 padA7C[4];
    Vec4 look;               /* 0xA80: extra pitch and yaw from the pad */

    void turn(s32 axis, f32 by);
};

extern "C" {
extern s32 D_00635470;
extern Pad D_006496F8;
extern void *D_0064943C;
s32 func_0025B1E0(Event *);
s32 func_00370660(f32);
u128 func_0044BD3C(f32, f32, f32, f32);
u128 func_0044BD80(u128, s32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_0028FFB0(RayHit *, u128, u128, s32, f32, s32, s32);
void func_002540E4(void *, u128, u128, u128, f32);
void func_00254560(void *, s32);
void func_00233E4C(OrbitCamera *, Event *);
}

/* A reference to one lane of a vector. */
struct Lane {
    Vec4 *const vector;
    const s32 index;
    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    operator f32() const
    {
        u128 t;
        /* matching device: the lane is shifted down with the quadword funnel shift after the padding nops. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
        f32 f;
        /* matching device: read the low word as a scalar. */
        asm("sll %0,%1,0" : "=r"(f) : "r"(t));
        return f;
    }
    void operator=(f32 value) { vector->q = func_0044BD80(vector->q, index, value); }
};
inline Lane Vec4::operator[](s32 i) { return Lane(this, i); }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack the float bits without a conversion. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

static inline f32 Abs(f32 v)
{
    f32 r;
    /* matching device: abs.s helper. */
    asm("abs.s %0,%1" : "=f"(r) : "f"(v));
    return r;
}

static inline v4sf Vf(u128 a) { return (v4sf)a; }
static inline v4sf Add(v4sf a, v4sf b)
{
    v4sf t = __builtin_mips5900_vadd(15, a, b, t);
    return t;
}
static inline u128 Offset(const Vec4 &v, f32 y)
{
    v4sf t = __builtin_mips5900_vadd(15, Vf(v.q), Vf(MakeVec4(0.0f, y, 0.0f, 0.0f)), t);
    return (u128)t;
}
static inline v4sf Transform(const Matrix &m, v4sf v)
{
    v4sf a = __builtin_mips5900_vmulbc(15, Vf(m.row[0].q), v, 1, v);
    a = __builtin_mips5900_vmaddbc(15, a, Vf(m.row[1].q), v, 2, v);
    a = __builtin_mips5900_vmaddbc(15, a, Vf(m.row[2].q), v, 4, v);
    return __builtin_mips5900_vmaddbc(15, a, Vf(m.row[3].q), v, 8, v);
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f), r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = func_0044BD3C(s, 0.0f, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0].q = r0;
    m.row[1].q = r1;
    m.row[2].q = r2;
    m.row[3].q = r3;
    return Matrix(m);
}

static inline Matrix RotX(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = MakeVec4(1.0f, 0.0f, 0.0f, 0.0f), r1 = func_0044BD3C(0.0f, c, s, 0.0f),
         r2 = func_0044BD3C(0.0f, -s, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0].q = r0;
    m.row[1].q = r1;
    m.row[2].q = r2;
    m.row[3].q = r3;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

/* Turns the look angles by the given amount and wraps them to one full turn. */
inline void OrbitCamera::turn(s32 axis, f32 by)
{
    look[axis] = look[axis] + by;
    if (look[axis] >= PI) look[axis] = look[axis] - TAU;
    if (look[axis] <= -PI) look[axis] = look[axis] + TAU;
}

/* Circles the camera around the middle of the tracked points and keeps it above the ground. */
extern "C" void func_00233E4C(OrbitCamera *self, Event *event)
{
    if (D_00635470 == 0) {
        Pad *pad = &D_006496F8;
        self->distance += pad->buttons.leftY;
        self->turn(1, pad->buttons.leftX * 0.013089969f);
        self->turn(0, pad->buttons.rightY * 0.013089969f);
        self->turn(1, pad->buttons.rightX * 0.013089969f);
        Buttons last = pad->buttons;
    }

    switch (func_0025B1E0(event)) {
    case 0:
        break;
    case 1:
        self->yaw += TAU / (f32)func_00370660(30.0f);
        if (self->yaw >= PI) self->yaw -= TAU;
        if (self->yaw <= -PI) self->yaw += TAU;
        break;
    case 2:
        delete event;
        return;
    }

    Vec4 middle(MakeVec4(0.0f, 0.0f, 0.0f, 0.0f));
    for (s32 i = 0; i < 2; i++) {
        v4sf sum = Add(Vf(middle.q), Vf(self->leaders[i].q));
        middle.q = (u128)sum;
    }
    v4sf total = Vf(middle.q);
    f32 weight = 2.0f;
    for (s32 i = 0; i < 5; i++) {
        if (self->active[i]) {
            total = Add(total, Vf(self->others[i].q));
            weight += 1.0f;
        }
    }
    v4sf average = __builtin_mips5900_vmulf(15, total, 1.0f / weight, average);
    middle.q = (u128)average;

    Matrix rot;
    rot = RotY(self->look[1] + self->yaw + func_0036DA14(self->yaw + PI) * 0.7853982f);
    f32 tilt = Abs(func_0036DA14(self->yaw)) * -0.3926991f;
    rot = rot * RotX(self->look[0] + tilt);

    f32 rise = Abs(func_0036DA14(self->yaw)) * 10.0f + 20.0f;
    v4sf target = Vf(middle.q);
    target = Add(target, Vf(MakeVec4(0.0f, rise, 0.0f, 0.0f)));
    self->target.q = (u128)target;
    f32 back = self->distance + Abs(func_0036DA14(self->yaw)) * 40.0f;
    v4sf place = Add(target, Transform(rot, Vf(MakeVec4(0.0f, 0.0f, back, 0.0f))));
    self->eye.q = (u128)place;

    /* The ground repeats every 512 units along X and Z. */
    Vec4 eye((u128)place);
    for (s32 i = 0; i < 3; i += 2) {
        if (eye[i] < -256.0f) eye[i] = eye[i] + 512.0f;
        else if (eye[i] > 256.0f) eye[i] = eye[i] - 512.0f;
    }

    RayHit below;
    func_0028FFB0(&below, Offset(eye, -1.0f), Offset(eye, -1000.0f), 0, 0.0f, 0, 0);
    if (!below.hit) {
        RayHit above;
        func_0028FFB0(&above, Offset(eye, 1000.0f), Offset(eye, -1000.0f), 0, 0.0f, 0, 0);
        if (above.hit) {
            eye = above.pos;
            self->eye[1] = eye[1] + 1.0f;
        }
    }

    void *view = D_0064943C;
    v4sf y = __builtin_mips5900_vsub(13, unit, unit, y);
    y = __builtin_mips5900_vaddbc(2, unit, unit, 8, y);
    v4sf up = __builtin_mips5900_vsub(15, unit, unit, up);
    up = __builtin_mips5900_vsub(15, up, y, up);
    func_002540E4(view, self->eye.q, self->target.q, (u128)up, 0.0f);
    func_00254560(view, 1);
}
