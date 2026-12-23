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

/* Layout inferred from the state dispatch, names, transform and camera calls. */
struct Name { u128 lo, hi; };
struct Part { u8 pad[0x30]; bool enabled; };
struct Actor : boss_bossBase {
    u8 gap124[0x110 + 0x20 - 0x124], transform[0x6C];
    s32 mode;
    u8 gap1A0[5], flag, gap1A6[0x2BA], control[0x130];
    void *wall;
    u8 gap594[12];
    s128 offset;
    boss_Util_MotionCamera *camera;
    u8 gap5B4[12], effect[0x30];
    u8 *owner;
    u8 gap5F4[0x1F0];
    f32 start, weight, elapsed, delta;

    Actor();
};
struct Matrix {
    u128 x;
    Pair y;
    u128 z;
    Vec w;
};
struct Frame {
    Name name, first;
    Matrix a, translation, b;
    s32 handle;
};

extern "C" {
extern const char D_006BF380[], D_006BF390[], D_006BEB28[], D_006BEB38[];
extern const char D_006BF3A8[], D_006BF3B8[], D_006BE858[], D_006BF238[];
extern const char D_006BE9C8[], D_006BF210[], D_006BF1D8[];
extern const char *D_006A4BF0[];
extern u8 D_00630C78[];
void func_001043E8(Actor *, s32, u8);
void func_00104470(Actor *, s32);
void func_00105378(void *);
void func_00105FD4(s128);
void func_0010611C(const Matrix &, u8);
Matrix *func_0010647C(Matrix *, s128);
void func_00107374(void *, const char *);
void boss_Util_MotionCamera_construct(boss_Util_MotionCamera *, const char **, s32, const char *);
void func_00107E28(boss_Util_MotionCamera *, s32);
void func_001085EC();
void func_00108990(const char *, f32);
s32 func_00108AB8();
void func_0010B094(void *, u8);
s32 func_0010BC3C();
void func_0010BCD0();
void func_0010CD14(void *);
void func_0010CD64(void *, f32);
void func_0010CD9C(void *);
void func_0010E4CC(void *, Actor *, const Name &, void *, s32);
void func_0010EFE0(void *, const char *);
void func_00202DE8(f32, f32);
void func_00207F90(void *);
void func_0020AD90(s32 *, s32, s32, s32, s32);
void entities_killKinds(s32);
void func_0026CC74(s32);
void func_0026CE64(f32);
Part *func_00280190(void *, const Name &);
void *func_00281870();
void *func_00281994(void *);
void Octaword_fromText(Name *, const char *);
void func_00441F40(Matrix *);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
}

static inline void SetPart(Name &key, const char *text, bool enabled)
{
    void *table = func_00281994(func_00281870());
    Octaword_fromText(&key, text);
    func_00280190(table, key)->enabled = enabled;
}

/* matching device: -mvu0-use-vf1-vf31 enables masked moves. Keep vf0 globally bound for both matrix copies. */
register Vec unit asm("vf0");
static inline void Translate(Matrix &out, Matrix &m, s128 t)
{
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
    out.x = m.x;
    out.y = m.y;
    out.z = m.z;
    out.w = m.w;
}

/* matching device: inline the two exit sequences with their distinct scratch matrices. */
static inline __attribute__((always_inline)) void Finish(Actor *p, Frame &frame, bool skip)
{
    Matrix &tmp = skip ? frame.a : frame.b;
    Matrix &out = skip ? frame.b : frame.a;
    if (skip)
        func_0010CD9C(p->owner + 0x27B0);
    func_00105378(p->transform);
    Translate(frame.translation, tmp, Pack(0, -630, 450, 0));
    func_0010647C(&tmp, Pack(0, 0, -1, 0));
    func_00441F40(&out);
    func_00441F70(&out, &frame.translation, &tmp);
    func_0010611C(out, 1);
    func_00108990(D_006BF1D8, 0);
    func_001085EC();
    Bits(p->origin) = Pack(0, -632, 400, 0);
    func_001043E8(p, 19, 1);
    func_0010CD14(p->owner + 0x28B0);
    if (skip)
        func_0026CE64(0.2f);
    func_0010B094(p->control, 1);
    if (!skip)
        func_0026CE64(0.2f);
}

extern "C" void func_004703BC(Actor *p)
{
    Frame frame;
    s32 state = -1;
    if (!p->awaitsMotion && !(p->stepDelay > 0.0f))
        state = p->step;
    switch (state) {
    case 0: {
        if (!func_00108AB8()) {
            func_001043E8(p, 0, 1);
            return;
        }
        void *table = func_00281994(func_00281870());
        Octaword_fromText(&frame.first, D_006BF380);
        func_00280190(table, frame.first)->enabled = false;
        SetPart(frame.name, D_006BF390, false);
        SetPart(frame.name, D_006BEB28, true);
        SetPart(frame.name, D_006BEB38, true);
        func_00107374(p->effect, D_006BF3A8);
        p->offset = Pack(0, 0, 0, 0);
        void *wall = ::operator new(0x1F0);
        Octaword_fromText(&frame.first, D_006BF3B8);
        func_0010E4CC(wall, p, frame.first, D_00630C78, 1);
        p->wall = wall;
        func_0010EFE0(wall, D_006BE858);
        func_00202DE8(0.4f, 0.33f);
        func_00104470(p, 1);
        func_0010BCD0();
        boss_Util_MotionCamera *cam = (boss_Util_MotionCamera *)::operator new(sizeof(boss_Util_MotionCamera));
        boss_Util_MotionCamera_construct(cam, D_006A4BF0, 3, D_006BF238);
        p->camera = cam;
        func_0010EFE0(p->model, D_006BE9C8);
        p->stepDelay = 7.5f;
        func_00107E28(p->camera, 1);
        func_00108990(D_006BF210, 0);
        Bits(p->origin) = Pack(0, 0, 0, 0);
        Bits(p->direction) = Pack(0, 0, 1, 0);
        func_00105FD4(Pack(0, 0, 80, 0));
        func_0026CC74(0);
        func_00207F90(p->transform);
        p->mode = 0;
        func_0020AD90(&frame.handle, 4, 0, 0, 0);
        entities_killKinds(frame.handle);
        p->flag = 0;
        func_0010CD14(p->owner + 0x27B0);
        p->weight = 1;
        p->elapsed = 0;
        p->delta = -p->start;
        func_0010CD9C(p->owner + 0x540);
        func_0010CD9C(p->owner + 0x620);
        func_0010CD64(p->owner + 0xC40, 0.066666663f);
        func_0010CD64(p->owner + 0xD20, 3.133333f);
        func_0010CD64(p->owner + 0xE00, 3.5999997f);
        func_0010CD64(p->owner + 0xEE0, 4.0999994f);
        func_0010CD64(p->owner + 0xFC0, 4.6333327f);
        break;
    }
    case 1:
        if (p->camera->ended)
            func_00104470(p, 1);
        break;
    case 2:
        Finish(p, frame, false);
        break;
    }
    if (func_0010BC3C())
        Finish(p, frame, true);
}
