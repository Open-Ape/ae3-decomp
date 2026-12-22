#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 for the camera vectors. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* Layout inferred from the camera interpolation and the scene start-up. */
struct Name {
    union {
        char text[32];
        s128 q[2];
    };

    Name() {}
    Name(const Name &other)
    {
        q[0] = other.q[0];
        q[1] = other.q[1];
    }
};
struct Camera { Vec eye, target; };
struct Actor { void *model; };
struct Task { s32 state; u8 entered; };
struct Effect { u8 pad[0x10]; u8 paused, playing; };
struct Emitter { u8 pad[0x30]; u8 paused, playing; };
struct Light { u8 pad[0x34]; u8 paused, playing; };
struct Glow { u8 pad[0x3C]; u8 paused, playing; };

extern "C" {
extern Task D_00647B98;
extern Actor *D_00647BA0;
extern Camera *D_00647BA4;
extern Light *D_00647BAC;
extern Emitter *D_00647BB0;
extern Glow *D_00647BB4;
extern Emitter *D_00647BB8, *D_00647BBC;
extern Effect *D_00647BC0, *D_00647BC4;
extern s32 D_00649910;
extern f32 D_00635488;
extern s32 D_0073B4B8;
extern s8 D_0073B510, D_0073B518, D_0073B520, D_0073B528;
extern s32 D_0073B530;
extern f32 D_0073B534, D_0073B538;
extern Vec D_0073B540, D_0073B550;
extern f32 D_0073B560;
extern Vec D_0073B570, D_0073B580;
extern u8 D_0073B590;
extern const Name D_006E3F40, D_006E3F60, D_006E3F80, D_006E3FA0;
void func_0021F9F4(f32);
void func_0021FD3C();
s32 func_0026CC60();
void func_0026CDE0(f32);
void func_00362178(const Name &);
void func_00362DA4(s32, f32);
void func_0038BE60(Task *, void (*)());
f32 func_0038FE84();
void func_004E4210(void *, const Name &, s32, s32, f32);
void func_004E4278(void *, s32, s32);
}

static inline Vec point(f32 y, f32 z)
{
    Words xy, zw;
    /* matching device: pack the float pairs before interleaving their low words. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(0.0f));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.0f), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

template <typename T>
static inline void play(T *effect)
{
    if (effect) {
        effect->paused = 0;
        effect->playing = 1;
    }
}

/* matching device: copy the camera points as quadwords. */
static inline void copy(Vec &to, const Vec &from) { (u128 &)to = (const u128 &)from; }

static inline Vec blend(const Vec &from, const Vec &to, f32 t)
{
    Vec v;
    v = __builtin_mips5900_vsub(15, to, from, v);
    v = __builtin_mips5900_vmulf(15, v, t, v);
    return __builtin_mips5900_vadd(15, from, v, v);
}

/* Moves the camera in, starts the scene effects once and fades the music before the next task. */
extern "C" void func_0021FD7C()
{
    if (!D_0073B510)
        D_0073B510 = 1;
    if (!D_0073B518)
        D_0073B518 = 1;
    if (!D_0073B520) {
        D_0073B570 = point(38.0f, -300.1f);
        D_0073B520 = 1;
    }
    if (!D_0073B528) {
        D_0073B580 = point(0.0f, -975.1f);
        D_0073B528 = 1;
    }
    if (!D_00647B98.entered) {
        D_0073B538 = 1.0f;
        D_0073B560 = 0.01f;
        D_0073B534 = 0.0f;
        func_00362178(Name(D_006E3F40));
        Camera *camera = D_00647BA4;
        D_0073B530 = 0;
        copy(D_0073B540, camera->eye);
        copy(D_0073B550, camera->target);
        Actor *actor = D_00647BA0;
        D_00649910 == 0 ? func_004E4210(actor->model, Name(D_006E3F60), 0, 1, 0.0f)
                        : func_004E4210(actor->model, Name(D_006E3F80), 0, 1, 0.0f);
        func_004E4278(actor->model, 0, 0);
        D_0073B590 = 1;
        play(D_00647BAC);
        play(D_00647BB0);
        play(D_00647BB4);
        play(D_00647BB8);
        play(D_00647BBC);
        play(D_00647BC0);
        if (D_00647BC4)
            D_00647BC4->paused = 1;
        D_00647B98.entered = 1;
    }
    Vec eye = blend(D_0073B540, D_0073B570, D_0073B534);
    Vec target = blend(D_0073B550, D_0073B580, D_0073B534);
    D_00647BA4->eye = eye;
    D_00647BA4->target = target;
    func_0021F9F4(D_0073B534);
    if (D_0073B530 == 45) {
        Name name = D_006E3FA0;
        func_00362178(name);
    }
    if (++D_0073B530 > 30) {
        if (!D_0073B590 && !func_0026CC60()) {
            D_0073B534 = 1.0f;
            func_0038BE60(&D_00647B98, func_0021FD3C);
        } else {
            f32 step = (1.0f - D_0073B534) * 0.24f <? 0.008f;
#ifdef VERSION_SCPS_15096
            D_0073B534 += step;
#else
            D_0073B534 += step * func_0038FE84();
#endif
        }
        D_0073B560 *= 1.06f;
        if (D_0073B534 >= 0.5f) {
            if (D_0073B590) {
                func_0026CDE0(0.6f);
                D_0073B590 = 0;
            }
            D_0073B538 -= D_00635488 * 1.6666665f;
            /* matching device: a named zero stays the first operand of max.s. */
            f32 low = 0.0f;
            func_00362DA4(D_0073B4B8, low >? D_0073B538);
        }
    }
}
