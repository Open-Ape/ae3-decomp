/* matching device: -mvu0-use-vf1-vf31 enables the vector scale. */
// boss_Dinamite_construct: constructor of the dynamite object "Dinamite%05d" (serial D_0072C6C0, wraps at 10000):
// base boss_bossBase_construct_base, model "obj_blu_dynamite", marker "mark_dynamite", identity matrix at 0x160 and
// a rotation at 0x1A0 from a random turn (func_0036F548) of the vector func_00359D08 gives, then the "MonBomb" sound
// set at 0x270.
#include "game/entity/boss_bossBase.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant basis vector. */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

struct Vec4 {
    v4si q;
};

struct Matrix;
extern "C" void func_00441F40(Matrix *);
struct Matrix {
    Vec4 r[4];
    Matrix() { func_00441F40(this); }
};

struct Name {
    v4si a, b;
    Name() {}
    Name(const Name &o) : a(o.a), b(o.b) {}
};

/* Fields inferred from the constructor stores and calls on embedded objects. */
struct boss_Dinamite : boss_bossBase {
    u8 pad124[0x154 - 0x124];
    f32 f154;
    u8 pad158[8];
    Matrix m160;
    Matrix m1A0;
    bool f1E0;
    u8 pad1E1[0xF];
    u128 f1F0;
    f32 f200;
    f32 f204;
    f32 f208;
    f32 f20C;
    f32 f210;
    s16 f214;
    s16 f216;
    void *f218;
    u8 pad21C[0x36];
    bool f252;
    u8 pad253;
    f32 f254;
    f32 f258;
    f32 f25C;
    f32 f260;
    u8 pad264[0xC];
    u8 m270[0x80];
    u8 m2F0[0x290];
    f32 f580;
    f32 f584;
    f32 f588;
    f32 f58C;
    f32 f590;
    f32 f594;

    boss_Dinamite();
};

extern "C" {
extern s32 D_0072C6C0;
extern char D_006B9768[];
extern char D_006B9778[];
extern char D_006B9790[];
extern char D_006B9798[];
extern char D_006B97A8[];
extern char boss_Dinamite_vtable[];
extern char D_006A34F0[];
extern u8 D_00698E48[];
s32 sprintf(char *, const char *, ...);
Name Octaword_fromText(const char *s) throw();
void boss_bossBase_construct_base(boss_Dinamite *, const Name &, u128, s32);
void func_0010C6E4(void *);
void func_0010D530(void *);
void func_004432CC(void *);
s32 func_00103E60(boss_Dinamite *, const char *, const char *);
void **func_0023F4A0(void);
s32 func_0023F6C4(void **, const Name &, s32);
void func_001043E8(boss_Dinamite *, s32, s32);
f32 func_0036F548(void *, f32, f32);
u128 func_00359D08(void);
void func_0010D6D4(void *, boss_Dinamite *, const char *, s32);
u128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w);
f32 func_0044C39C(u128);
f32 func_0044C3A8(u128);
f32 func_0044C3B8(u128);
u128 func_0044C3C8(u128, f32);
u128 func_0044C3DC(u128, u128);
f32 fastSin(f32);
f32 fastCos(f32);
Matrix *func_00359E74(Matrix *, u128);
void boss_Dinamite_construct(boss_Dinamite *self);
}

static inline Name SerialName(u128 origin)
{
    char buf[32];
    const char *fmt = D_006B9768;
    /* matching device: form the packed origin before formatting the serial number. */
    asm("" : "+r"(fmt) : "r"(origin));
    sprintf(buf, fmt, D_0072C6C0);
    s32 n = D_0072C6C0 + 1;
    D_0072C6C0 = n < 10000 ? n : 0;
    return Octaword_fromText(buf);
}

static inline u128 AxisQuat(u128 axis, f32 half)
{
    f32 s = fastSin(half);
    v4sf v = __builtin_mips5900_vmulf(15, F(axis), s, __builtin_mips5900_vpromotef(s));
    return func_0044C3C8(Q(v), fastCos(half));
}

static inline u128 EulerQuat(u128 a)
{
    /* matching device: hold the X rotation in s4 across the Y and Z calculations. */
    register u128 qx asm("$20") = AxisQuat(func_0044BD3C(1.0f, 0.0f, 0.0f, 0.0f), func_0044C39C(a) * 0.5f);
    asm("" : "+r"(qx));
    u128 qy = AxisQuat(func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f), func_0044C3A8(a) * 0.5f);
    u128 qz = AxisQuat(func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f), func_0044C3B8(a) * 0.5f);
    return func_0044C3DC(func_0044C3DC(qz, qy), qx);
}

static inline Matrix QuatMatrix(u128 q)
{
    Matrix m;
    return Matrix(*func_00359E74(&m, q));
}

void boss_Dinamite_construct(boss_Dinamite *self)
{
    f32 zero = 0.0f;
    /* matching device: keep the zero pair in s0 for both vector packs. */
    register v4si z asm("$16");
    asm("ppacw %0,%1,%1" : "=r"(z) : "r"(zero));
    u128 origin = Q(__builtin_mips5900_ppacw(z, z));
    boss_bossBase_construct_base(self, SerialName(origin), origin, 6);
    *(void **)self = boss_Dinamite_vtable;
    func_00441F40(&self->m160);
    func_00441F40(&self->m1A0);
    self->f214 = -1;
    self->f216 = -1;
    func_0010C6E4(&self->f218);
    self->f218 = D_006A34F0;
    func_0010D530(self->m270);
    func_004432CC(self->m2F0);
    self->f580 = zero;
    self->f584 = zero;
    self->f588 = zero;
    self->f58C = zero;
    self->f590 = zero;
    self->f594 = zero;
    self->f208 = 2.5f;
    self->f200 = 400.0f;
    self->f204 = 5.0f;
    self->f20C = 30.0f;
    self->f210 = 0.5f;
    *(s32 *)&self->scenery = func_00103E60(self, D_006B9790, D_006B9778);
    func_0023F6C4(func_0023F4A0(), Octaword_fromText(D_006B9798), *(s32 *)&self->scenery);
    v4si xy;
    /* matching device: pack X and Y from their scalar bit patterns. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(-100.0f), "r"(zero));
    *(u128 *)&self->origin = Q(__builtin_mips5900_ppacw(z, xy));
    func_001043E8(self, 1, 1);
    self->f252 = 1;
    self->f254 = 5.0f;
    self->f258 = 5.0f;
    self->f25C = 0.2f;
    self->f260 = zero;
    f32 turn = func_0036F548(D_00698E48, 0.05f, 0.2f);
    {
        /* matching device: retain both stack matrices and store Z before X. */
        struct Copy { v4si r[4]; } copy;
        Matrix m;
        v2di z = (v2di)(__int128_t)0;
        v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
        v2di r1 = __builtin_mips5900_pcpyud(r3, z);
        v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
        v4si r2 = __builtin_mips5900_prot3w(r0);
        m.r[1].q = (v4si)r1;
        m.r[3].q = (v4si)r3;
        m.r[0].q = (v4si)r0;
        m.r[2].q = (v4si)r2;
        copy.r[0] = m.r[0].q;
        copy.r[1] = m.r[1].q;
        copy.r[2] = m.r[2].q;
        copy.r[3] = m.r[3].q;
        self->m160.r[1].q = copy.r[1];
        self->m160.r[3].q = copy.r[3];
        *(volatile v4si *)&self->m160.r[2].q = copy.r[2];
        *(volatile v4si *)&self->m160.r[0].q = copy.r[0];
    }
    v4sf axis = F(func_00359D08());
    v4sf ang = __builtin_mips5900_vmulf(15, axis, turn, axis);
    self->m1A0 = QuatMatrix(EulerQuat(Q(ang)));
    func_0010D6D4(self->m270, self, D_006B97A8, 1);
    self->f154 = zero;
    self->f1F0 = origin;
    self->f1E0 = 0;
}
