/* Draw the shadow volume's box: project its eight corners once, then queue the six faces, optionally only those
   that turn towards or away from the view. */
/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

static inline f32 low(u128 v)
{
    f32 f;
    /* matching device: extract the low word without converting its float bits. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

struct Vec4 { u128 v; };

static inline Vec4 vec4(f32 x, f32 y, f32 z, f32 w)
{
    Vec4 r;
    r.v = m2c_ee_vec4_bits(x, y, z, w);
    return r;
}

static inline Vec4 corner(f32 x, f32 y, f32 z) { return vec4(x, y, z, 1.0f); }

struct Matrix {
    u128 x, y, z, w;
    Matrix();
};

extern "C" {
extern const Matrix D_0064AE20, D_0064AEA0;
extern const s32 D_006EE290[6][4];
extern s8 D_0073FC40;
extern Vec4 corners[8];
void func_00441F40(Matrix *);
void func_00287F0C(Vec4 *, const Matrix *, const Vec4 *);
/* matching device: the definition takes plain words; the pointers are passed with their real types. */
void *func_003B2448(void *, const Matrix *, s32, s32, const Vec4 *, const Vec4 *, s32);
void *func_002880B8(void *packet, s32 side, s32 alpha);
}

inline Matrix::Matrix() { func_00441F40(this); }

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return low((u128)d);
}

static inline void put(Vec4 *p, const Vec4 &v) { p->v = v.v; }

/* matching device: give the guard byte of the static table its address name. */
asm("D_0073FC40 = _ZGVZ13func_002880B8E7corners");

void *func_002880B8(void *packet, s32 side, s32 alpha)
{
    f32 top = 1.5f, low = -1.2f, high = 1.2f;
    /* matching device: the label gives the table its address name. */
    static const Vec4 corners[8] asm("D_0073FC50") = {
        corner(low, low, low), corner(high, low, low), corner(low, top, low), corner(high, top, low),
        corner(low, low, high), corner(high, low, high), corner(low, top, high), corner(high, top, high),
    };
    Vec4 projected[8];
    Vec4 face[4], screen[4];

    Matrix view;
    view = D_0064AE20;
    for (s32 i = 0; i < 8; i++)
        func_00287F0C(&projected[i], &view, &corners[i]);

    for (s32 i = 0; i < 6; i++) {
        for (s32 j = 0; j < 4; j++) {
            /* matching device: read both corners before either copy, with the table offset added first. */
            s32 k = D_006EE290[i][j];
            u128 local = corners[k].v;
            u128 drawn = ((Vec4 *)((k << 4) + (u32)projected))->v;
            face[j].v = local;
            screen[j].v = drawn;
        }
        Vec origin = (Vec)screen[0].v;
        Vec a = sub(origin, (Vec)screen[1].v);
        Vec b = sub(origin, (Vec)screen[2].v);
        f32 facing = dot(cross(a, b), (Vec)m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 0.0f));
        switch (side) {
        case 0:
            break;
        case 1:
            if (facing < 0.0f)
                continue;
            break;
        case 2:
            if (facing > 0.0f)
                continue;
            break;
        }
        Vec4 color = vec4(1.0f, 1.0f, 1.0f, alpha * (1.0f / 127.0f));
        packet = func_003B2448(packet, &D_0064AEA0, 4, 0, &color, face, 0);
    }
    return packet;
}
