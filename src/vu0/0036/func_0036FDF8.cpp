/* Interactive test of the curve helpers, inferred from the calls. One button switches the editing on, another steps
   through four control points and the parameter, and both sticks move the selected one. The curve and its tangent at
   the parameter are drawn each frame. func_0036F6DC sets the control points, func_0036FC28 draws the curve,
   func_0036F83C and func_0036F8C8 evaluate the point and the tangent. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

struct DbgDraw;
extern "C" void func_002478EC(DbgDraw *) throw();

/* The first draw initializes the shared context through func_002478EC (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { func_002478EC(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

static inline v4si pack(f32 high, f32 low)
{
    v4si pair;
    /* matching device: pack two scalar lanes without a memory round trip. */
    __asm__("ppacw %0,%1,%2" : "=r"(pair) : "r"(high), "r"(low));
    return pair;
}

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy = pack(y, x), zw = pack(w, z);
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Vec {
    v4sf v;
    Vec() {}
};

static inline v4sf add(v4sf a, v4sf b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

struct Matrix;
struct Curve;

extern "C" {
void func_00441F40(Matrix *) throw();
void func_0036F6DC(Curve *, v4si, v4si, v4si, v4si, s32) throw();
void func_0036FC28(Curve *) throw();
v4si func_0036F83C(Curve *) throw();
v4si func_0036F8C8(Curve *) throw();
void func_00247A9C(DbgDraw *, v4sf, v4si, v4sf, v4si) throw();
}

struct Matrix {
    v4si row[4];
    Matrix() { func_00441F40(this); }
};

struct Curve {
    Matrix points, basis;
    v4si point, tangent;
    void *coeff;
    f32 t;
    s32 valid;
    s32 closed;

    Curve(v4si a, v4si b, v4si c, v4si d, s32 loop) { func_0036F6DC(this, a, b, c, d, loop); }
    static u8 Bit(s32 x)
    {
        s32 v = x & 1;
        __asm__("" : "+r"(v)); /* matching device: opaque bool */
        return v;
    }
    void SetT(f32 value)
    {
        valid = 0;
        t = value;
    }
    v4si Point() { return Bit(valid) ? point : func_0036F83C(this); }
    v4si Tangent() { return (valid & 2) ? tangent : func_0036F8C8(this); }
};

/* Buttons and both sticks. */
struct Pad {
    s32 held, pressed;
    f32 leftX, leftY, rightX, rightY;
};

extern "C" {
extern const Pad D_006496F8;
extern bool D_00699810;
extern f32 D_00699814;
extern s8 D_00744FD0; /* guard of the points */
/* The five points of the test; the second to fourth are also read by their own names. */
extern v4si D_00744FE0[5], D_00744FF0, D_00745000, D_00745010;
extern s32 D_00745030;
}

static inline void Line(DbgDraw &d, const v4sf &a, const v4sf &b, v4si color)
{
    v4sf to = b;
    v4sf from = a;
    func_00247A9C(&d, from, color, to, color);
}

extern "C" void func_0036FDF8()
{
    if (!D_00744FD0) {
        f32 side = 20.0f, none = 0.0f;
        /* matching device: keep the larger constant in t3, below the shared pairs. */
        register f32 reach asm("t3");
        v4si low = pack(side, side), depth = pack(none, side);
        D_00744FE0[0] = __builtin_mips5900_ppacw(depth, low);
        reach = 50.0f;
        v4si right, distant;
        /* matching device: pack straight from the pinned constant. */
        __asm__("ppacw %0,%1,%2" : "=r"(right) : "r"(side), "r"(reach));
        D_00744FE0[1] = __builtin_mips5900_ppacw(depth, right);
        /* matching device: pack straight from the pinned constant. */
        __asm__("ppacw %0,%1,%2" : "=r"(distant) : "r"(none), "r"(reach));
        D_00744FE0[2] = __builtin_mips5900_ppacw(distant, low);
        D_00744FE0[3] = __builtin_mips5900_ppacw(distant, pack(side, -20.0f));
        v4si empty = pack(none, none);
        D_00744FE0[4] = __builtin_mips5900_ppacw(empty, empty);
        /* matching device: a volatile guard store keeps its place among the point stores. */
        *(volatile s8 *)&D_00744FD0 = 1;
    }

    Curve curve(D_00744FE0[0], D_00744FF0, D_00745000, D_00745010, 0);
    func_0036FC28(&curve);

    Pad pad = D_006496F8;
    if (pad.pressed & 0x40)
        D_00699810 = !D_00699810;
    /* matching device: end the block here, so that the address of the points is formed again below. */
    while (0) {}
    if (D_00699810) {
        if (pad.pressed & 0x1000) {
            s32 next = D_00745030 + 1;
            if (next >= 5)
                next = 0;
            D_00745030 = next;
        }
        /* The points are stored as packed integers, so the store cannot alias the pad copy. */
        s128 *selected = (s128 *)&D_00744FE0[D_00745030];
        v4sf step = (v4sf)Vec4(pad.leftX + pad.rightX, -pad.rightY, pad.leftY, 0.0f);
        v4sf moved = add((v4sf)*selected, step);
        *selected = (s128)moved;
        if (D_00745030 == 4) {
            /* Point 4 stands for the curve parameter, limited to 0..1. */
            f32 t = 0.0f;
            t = t >? D_00699814 - pad.leftY * 0.01f;
            D_00699814 = t;
            if (t >= 1.0f)
                D_00699814 = 1.0f;
        }
    }
    curve.SetT(D_00699814);

    /* The point and the tangent at the parameter. */
    Vec pt[2];
    pt[0].v = (v4sf)curve.Point();
    pt[1].v = (v4sf)curve.Tangent();
    DbgDraw &d = GetD_0072C6E0();
    Line(d, pt[0].v, add(pt[0].v, pt[1].v), Vec4(0.0f, 0.0f, 1.0f, 1.0f));
}
