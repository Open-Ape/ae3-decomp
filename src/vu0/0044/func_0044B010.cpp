#include "game/entity/boss_bossBase.h"
#include "game/entity/boss_Util_MotionCamera.h"

typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

static inline s128 &Bits(simd::Vector &v) { return *(s128 *)&v; }

/* matching device: pack scalar pairs in general registers before the final vector pack. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

/* Inferred from camera flags, model calls, and the state dispatch. */
struct Actor : boss_bossBase {
    u8 gap124[0x110 + 0x30 - 0x124];
    void *other;
    u8 gap144[4];
    f32 timer;
    boss_Util_MotionCamera *camera;
    u8 transform[0x310];
    void *resource;
    u8 gap464[0x1DC], fade[0x80];

    Actor();
};

struct Matrix {
    u128 x;
    Pair y;
    u128 z;
    Vec w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

extern "C" {
extern const char D_006B83F8[], D_006B8458[], D_006B8D50[], D_006B9288[], D_006B9298[];
extern const char *D_006A3268[];
extern s32 D_0072C6B8, D_0072C6D0;
void func_001043E8(Actor *, s32, u8);
void func_00104470(Actor *, s32);
void func_00105378(void *);
void func_00105388(void *, Matrix);
void func_00106094(s128, s32);
void boss_Util_MotionCamera_construct(boss_Util_MotionCamera *, const char **, s32, const char *);
void func_00107E28(boss_Util_MotionCamera *, s32);
void func_00107FC0(boss_Util_MotionCamera *);
void func_001085EC();
void func_00108990(const char *, f32);
void func_0010B334(void *);
s32 func_0010BC3C();
void func_0010CD64(void *, f32);
void func_0010EFE0(void *, const char *);
void func_00207F90(void *);
void func_0026CDE0(f32);
void func_0026CE64(f32);
void func_00441F40(Matrix *);
}

/* matching device: -mvu0-use-vf1-vf31 enables masked moves. Keep vf0 globally bound for both matrix copies. */
register Vec unit asm("vf0");
static inline Matrix Translate(s128 t)
{
    Matrix m;
    func_00441F40(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair zero = (Pair)(__int128_t)0;
    Pair hi = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair y = __builtin_mips5900_pcpyud(hi, zero);
    Words x = __builtin_mips5900_prot3w((Words)y);
    Words z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.x = (u128)x;
    m.y = y;
    m.z = (u128)z;
    return Matrix(m);
}

/* matching device: inline both exit paths to retain their different call orders. */
static inline __attribute__((always_inline)) void Finish(Actor *p, bool skip)
{
    Bits(p->direction) = Pack(0, 0, -1, 0);
    Bits(p->origin) = Pack(0, 0, 800, 0);
    func_0010EFE0(p->model, D_006B83F8);
    func_0010EFE0(skip ? p->model : p->other, D_006B83F8);
    func_0010EFE0(skip ? p->other : p->model, D_006B83F8);
    func_0010EFE0(p->other, D_006B83F8);
    func_001043E8(p, 2, 1);
    if (skip && p->camera)
        func_00107FC0(p->camera);
    p->stepDelay = 3.0f;
    func_00105378(p->transform);
    func_00108990(D_006B8D50, 0);
    p->timer = 0;
    func_0010CD64(p->fade, 4.0f);
    void *resource = p->resource;
    if (resource) {
        func_0010B334(resource);
        ::operator delete(resource);
    }
    if (!skip && p->camera)
        func_00107FC0(p->camera);
    p->resource = NULL;
    func_0026CE64(0.2f);
    func_00106094(Pack(0, 0, 450, 0), 1);
    func_001085EC();
}

extern "C" void func_0044B010(Actor *p)
{
    bool skip = false;
    s32 state = -1;
    if (!p->awaitsMotion && !(p->stepDelay > 0.0f))
        state = p->step;
    switch (state) {
    case 0: {
        if (!p->resource) {
            p->camera = NULL;
            skip = true;
            break;
        }
        D_0072C6B8 = 0;
        Bits(p->origin) = Pack(0, 0, 0, 0);
        Bits(p->direction) = Pack(0, 0, 1, 0);
        boss_Util_MotionCamera *cam = (boss_Util_MotionCamera *)::operator new(sizeof(boss_Util_MotionCamera));
        boss_Util_MotionCamera_construct(cam, D_006A3268, 4, D_006B9288);
        p->camera = cam;
        func_00107E28(cam, 1);
        func_00108990(D_006B9298, 0);
        func_0010EFE0(p->model, D_006B8458);
        func_0010EFE0(p->other, D_006B8458);
        func_0010EFE0(p->model, D_006B8458);
        func_0010EFE0(p->other, D_006B8458);
        func_00105388(p->transform, Translate(Pack(0, 0, 417, 0)));
        func_00207F90(p->transform);
        func_00104470(p, 1);
        break;
    }
    case 1:
        func_0026CE64(0.2f);
        D_0072C6D0 = 0;
        func_00104470(p, 1);
        break;
    case 2:
        if (D_0072C6D0 && --D_0072C6D0 <= 0) {
            func_0026CE64(0.2f);
            D_0072C6D0 = 0;
        }
        if (p->camera->advanced) {
            func_0026CDE0(0.00001f);
            D_0072C6D0 = 4;
            D_0072C6B8++;
        }
        if (p->camera->ended)
            func_00104470(p, 1);
        break;
    case 3:
        Finish(p, false);
        break;
    }
    if (func_0010BC3C() || skip)
        Finish(p, true);
}
