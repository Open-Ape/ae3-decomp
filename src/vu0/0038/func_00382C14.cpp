#include "common.h"

// Spawns a "tmp" object at pos: a random uniform scale in [1, 3], a random yaw in [-80, 80] degrees, and a flag from
// the random generator.

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

/* v with its w lane set to 1.0f (the game's helper).
   matching device: ppacw has no builtin that takes a float operand. */
static inline v4si SetW1(v4si v)
{
    v4si u;
    __asm__("ppacw %0,%1,%2" : "=r"(u) : "r"(1.0f), "r"(v));
    u = __builtin_mips5900_prot3w(u);
    return (v4si)__builtin_mips5900_pcpyld((v2di)u, (v2di)v);
}

inline void *operator new(unsigned int, void *p) { return p; }

struct Name {
    u128 a, b;
};

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Row {
    u128 q;
};

struct Matrix {
    Vec4 r[4];
    Matrix() throw();
};

struct Obj {
    void *vtable;
    u8 pad04[0x5C];
    Row m[4];
    v4sf scale;
    s32 fB0;
    u8 padB4[0xC];
    Obj(v4si pos, f32 one) throw();
};

extern "C" {
extern u8 D_00698E48[];
extern char D_006B6D00[];
Name func_0035AB88(char *s) throw();
void func_0020AE70(Obj *, char *, s32, Name, s32) throw();
u128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w) throw();
f32 func_0036DA14(f32) throw();
f32 func_0036DBF4(f32) throw();
f32 func_0036F548(void *, f32, f32) throw();
s32 func_0036F508(void *, s32, s32) throw();
void func_00382C14(v4si pos);
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = func_0044BD3C(c, 0.0f, -s, 0.0f), r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = func_0044BD3C(s, 0.0f, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[3].q = r3;
    m.r[2].q = r2;
    return Matrix(m);
}

inline Obj::Obj(v4si pos, f32 one) throw()
{
    func_0020AE70(this, "tmp", 0xC0, func_0035AB88("tmp"), 4);
    vtable = D_006B6D00;
    new (m) Matrix;
    u128 k = func_0044BD3C(one, one, one, 0.0f);
    f32 sc = func_0036F548(D_00698E48, one, 3.0f);
    scale = __builtin_mips5900_vmulf(15, F(k), sc, scale);
    Matrix r = RotY(func_0036F548(D_00698E48, -1.396263242f, 1.396263242f));
    m[0].q = r.r[0].q;
    m[1].q = r.r[1].q;
    m[2].q = r.r[2].q;
    m[3].q = Q(SetW1(pos));
    fB0 = func_0036F508(D_00698E48, 0, 3) == 0;
}

void func_00382C14(v4si pos)
{
    /* matching device: the retail frame keeps an unused 32-byte local. */
    Name unused;
    f32 one = 1.0f;
    new Obj(pos, one);
}
