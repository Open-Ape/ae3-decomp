/* matching device: -mno-check-zero-division and -mvu0-use-vf1-vf31 for the vertical segments and wraparound at the third edge. */
#include "m2c_ee_packed.h"

struct DbgDraw;
extern "C" void func_002478EC(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by func_002478EC on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { func_002478EC(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

static inline s128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline f32 GetY(s128 v)
{
    f32 f;
    /* matching device: extract Y after rotating it to the low word. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(m2c_ee_prot3w(v)));
    return f;
}

static inline s128 SetY(s128 v, f32 y)
{
    s128 t;
    /* matching device: insert the new Y while retaining the original X. */
    __asm__("pextlw %0,%1,%2" : "=r"(t) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), t);
}

typedef float Vec __attribute__((vector_size(16)));
struct Mesh;

/* The three normals and edge indices are inferred from the plane and line draws. */
struct WalkerTriangle {
    s128 position;
    s128 normal[3];
    s32 neighbour[3];
    u8 pad4C[0xC4];
    s128 base[3];
    Mesh *mesh;
};

extern "C" {
void func_00185F9C(const s128 *normal, const s128 *, const s128 &color, u8, f32);
s128 func_0021B458(Mesh *, s32) throw();
void func_00248AF4(DbgDraw *, s32) throw();
void func_00248B10(DbgDraw *, s32) throw();
void func_00247A9C(DbgDraw *, s128, s128, s128, s128) throw();
}

extern "C" void func_00186C1C(WalkerTriangle *tri)
{
    if (tri->mesh == 0)
        return;
    for (s32 i = 0; i < 3; i++)
        func_00185F9C(&tri->normal[i], &tri->position, Vec4(1.0f, 0.0f, 0.0f, 1.0f), 1, 10.0f);
    DbgDraw &d = GetD_0072C6E0();
    func_00248AF4(&d, 1);
    func_00248B10(&d, 1);
    for (s32 i = 0; i < 3;) {
        f32 lift = 1.0f;
        f32 zero = 0.0f;
        s32 next = i + 1;
        s32 j = next % 3;
        s128 base = tri->base[i];
        base = SetY(base, GetY(func_0021B458(tri->mesh, j)));
        s128 green = Vec4(zero, lift, zero, lift);
        Vec delta = (Vec)Vec4(zero, 10.0f, zero, zero);
        Vec end = __builtin_mips5900_vadd(15, (Vec)base, delta, delta);
        func_00247A9C(&d, base, green, (s128)end, green);

        s128 a = func_0021B458(tri->mesh, i);
        a = SetY(a, GetY(a) + lift);
        s128 b = func_0021B458(tri->mesh, j);
        b = SetY(b, GetY(b) + lift);
        // Draw a red edge when there is no neighbour.
        s128 color;
        if (tri->neighbour[i] < 0)
            color = Vec4(lift, zero, zero, lift);
        else
            color = Vec4(zero, zero, zero, lift);
        func_00247A9C(&d, a, color, b, color);
        i = next;
    }
}
