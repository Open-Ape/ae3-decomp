#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector calculations. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register v4sf unit asm("vf0");

struct Matrix { s128 row[4]; };

/* Compare four packed words and reduce the mask to a single flag. */
static inline s32 equalBits(s128 a, s128 b)
{
    v4si mask = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    s128 packed = (s128)__builtin_mips5900_ppach((v8hi)(s128)0, (v8hi)mask);
    s32 equal;
    /* matching device: reduce the inverted 64-bit mask to a 32-bit flag. */
    asm("sltiu %0,%1,1" : "=r"(equal) : "r"(~(u64)packed));
    return equal;
}

/* The same test for the first half of a name; the result stays in t6. */
static inline s32 equalFirst(s128 a, s128 b)
{
    v4si mask = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    s128 packed = (s128)__builtin_mips5900_ppach((v8hi)(s128)0, (v8hi)mask);
    /* matching device: read the 64-bit flag through its low word, so the zero test stays a value. */
    register s64 wide asm("t6") = ~(u64)packed == 0;
    register s32 flag asm("t6");
    return flag;
}

struct Name { s128 lo, hi; };

struct Text { char data[64]; };

struct Camera {
    u8 pad00[0x10];
    Name name;
    s128 position;
    u8 pad40[0x40];
    f32 angle;
};

extern "C" {
extern s32 D_00649714;
extern s32 D_00647938;
extern const char D_006DFD80[];
extern const Name D_006DFD60;
extern Name D_00772120;
extern s8 D_0072D3C0;
void func_0020A284(s32);
Camera *func_0020BA94();
v4sf func_0020BC18();
v4sf func_0020BC24();
f32 func_0020A174(f32, f32);
void func_00441F40(Matrix *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s128 func_0044BD3C(f32, f32, f32, f32);
void *func_0015BDE0();
void *func_0015BA58(void *, s32);
void func_0015BE88(void *, s32, s32);
void func_0015BE30(void *, const char *, ...);
Text func_003596C0(s128, s32);
}

static inline s128 makeVec(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pack each pair of lanes before joining them. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

static inline f32 low(s128 v)
{
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 getX(s128 v) { return low(v); }
static inline f32 getY(s128 v) { return low((s128)__builtin_mips5900_prot3w((v4si)v)); }
static inline f32 getZ(s128 v) { return low((s128)__builtin_mips5900_pcpyud((v2di)v, (v2di)(s128)0)); }

static inline s128 withW(s128 v, f32 w)
{
    s128 t;
    /* matching device: set W while preserving the first three lanes. */
    asm("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    return (s128)__builtin_mips5900_pcpyld((v2di)__builtin_mips5900_prot3w((v4si)t), (v2di)v);
}

static inline v4sf squares(v4sf d)
{
    v4sf n;
    n = __builtin_mips5900_vmul(15, d, d, n);
    n = __builtin_mips5900_vaddbc(11, n, n, 2, n);
    n = __builtin_mips5900_vaddbc(15, n, n, 4, n);
    return n;
}

static inline v4sf transform(const Matrix &m, v4sf v)
{
    s128 x = m.row[0], y = m.row[1], z = m.row[2], w = m.row[3];
    /* matching device: hold the second row in vf4 while the other rows share vf1 and vf2. */
    register v4sf second asm("vf4") = (v4sf)y;
    v4sf a = __builtin_mips5900_vmulbc(15, (v4sf)x, v, 1, (v4sf)x);
    a = __builtin_mips5900_vmaddbc(15, a, second, v, 2, second);
    a = __builtin_mips5900_vmaddbc(15, a, (v4sf)z, v, 4, (v4sf)z);
    return __builtin_mips5900_vmaddbc(15, a, (v4sf)w, v, 8, v);
}

static inline Matrix rotationY(f32 a)
{
    Matrix m;
    func_00441F40(&m);
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    s128 r0 = makeVec(c, 0.0f, -s, 0.0f), r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = func_0044BD3C(s, 0.0f, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = r0;
    m.row[1] = r1;
    m.row[2] = r2;
    m.row[3] = r3;
    return Matrix(m);
}

static inline f32 degrees(f32 radians) { return radians * 57.295776f; }

/* Prints the active camera's name, position and angles while the debug display is on. */
extern "C" void func_0020975C()
{
    if (D_00649714 & 0x800)
        func_0020A284(1);
    else if (D_00649714 & 0x400)
        func_0020A284(-1);

    if (D_00647938 > 0) {
        Camera *camera = func_0020BA94();
        v4sf d = func_0020BC18();
        d = __builtin_mips5900_vsub(15, d, func_0020BC24(), d);
        f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, squares(d), 1));
        v4sf r;
        r = __builtin_mips5900_vmulf(15, d, inv, r);
        s128 dir = (s128)r;
        f32 yaw = func_0020A174(getZ(dir), getX(dir));
        v4sf t = transform(rotationY(-yaw), (v4sf)dir);
        s128 turned = (s128)t;
        f32 pitch = func_0020A174(getZ(turned), -getY(turned));
        f32 roll = func_0020BA94()->angle;
        void *text = func_0015BA58(func_0015BDE0(), 2);
        func_0015BE88(text, 12, 0x178);
        func_0015BE30(text, D_006DFD80, &camera->name, func_003596C0(withW(camera->position, 1.0f), 1).data,
                      degrees(pitch), degrees(yaw), degrees(roll));

        if (!D_0072D3C0) {
            D_00772120.lo = D_006DFD60.lo;
            D_00772120.hi = D_006DFD60.hi;
            D_0072D3C0 = 1;
        }
        /* matching device: keep both halves of the name test as values and invert the result with one XOR. */
        s32 same = equalFirst(camera->name.lo, D_00772120.lo);
        s32 both = 0;
        if (same)
            both = equalBits(camera->name.hi, D_00772120.hi) != 0;
        asm("xori %0,%0,1" : "+r"(both));
        if (both)
            D_00647938--;
        /* matching device: keep the direction live past this block. */
        asm("" : : "r"(r));
    }
}
