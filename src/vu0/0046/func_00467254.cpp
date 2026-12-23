// func_00467254: per-frame state handler of a scripted actor. Snaps it to the ground, starts and waits for its event,
// spawns a companion actor, then follows and turns that companion until it is released. Names are inferred from use.
#include "common.h"
#include "m2c_ee_packed.h"
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
struct Name { s128 lo, hi; };
struct Component { s128 *value; s32 axis; };

/* matching device: extract the indicated word using the EE shift register. */
static inline f32 readLane(s128 v, s32 lane)
{
    s128 shifted;
    f32 f;
    /* matching device: the three delay cycles precede mtsab. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2"
        : "=r"(shifted) : "r"(lane * 4), "r"(v));
    /* matching device: keep just the selected scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(shifted));
    return f;
}

/* State, timing and vector roles are inferred from dispatch and movement. */
struct Actor {
    u8 gap00[0x60];
    s32 state;
    u8 gap64[8];
    f32 delay;
    u8 gap70[4];
    s32 pending;
    u8 blocked, gap79[2], active;
    f32 scale;
    u8 gap80[0x60];
    void *model;
    u8 gapE4[12];
    s128 position, direction;
    u8 gap110[16];
    f32 delta;
    u8 gap124[0x20];
    u8 busy;
    u8 gap145[0x400 - 0x145];
    Actor *child;
    u8 gap404[0x6c];
    u8 *event;
};
/* matching device: ppacw joins the scalar lanes; the xy pair is packed before zw as in the retail code. */
static inline Vec Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}
static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec Sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
struct Matrix { s128 row[4]; };
struct Handle { u8 bytes[4]; };
struct Hit { u8 gap[0x2c]; bool valid; bool missed() const { return !valid; } } __attribute__((aligned(16)));

/* matching device: vf0.w is the constant one for normalization. */
register Vec unit asm("vf0");

extern "C" {
void *_Znwj(u32);
void func_001043E8(void *, s32, s32);
void func_00104470(Actor *, s32);
f32 func_001044B8(Actor *, s32);
void func_00105378(void *);
s128 func_00108830(void);
void func_00108990(const char *, f32);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010CD14(void *);
void func_0010EFE0(void *, const char *);
void func_00207F90(void *);
void Octaword_fromText(Name *, const char *);
s128 func_001063BC(s128);
s128 func_0010694C(s128, s128, f32);
void func_00107B3C(void *, const char *, const char *);
void func_00107FC0(void *);
void func_0010B1F0(s32);
void func_0010BCD0(void);
void func_0010CD64(void *, f32);
void func_0010CD9C(void *);
s32 func_0010E7F0(void *, const char *);
void func_0010F56C(Matrix *, void *, const char *);
s32 func_001651E4(void *);
void func_0016525C(void *, s32);
void func_00165518(Handle *, const Name *, s128, s128);
void func_0029023C(Hit *, Vec, Vec, void *, s32, s32);
void func_00441F40(Matrix *);
s128 func_0044BD3C(f32, f32, f32, f32);
s128 func_0044BD80(s128, s32, f32);
s32 func_00468528(Actor *);
void boss_Laser_006A48B8_construct(Actor *, Actor *);
extern const char D_006BCC08[], D_006BCF30[], D_006BD2F8[], D_006BD4D0[];
extern const char D_006BDD40[], D_006BDD50[], D_006BDD60[];
extern s8 D_0072C6F0;
extern Vec D_00771490;

/* matching device: -mvu0-use-vf1-vf31 enables the ray and direction calculations. */
void func_00467254(Actor *p)
{
    Matrix matrix;
    Handle handle;
    Name copy, name;
    Hit hit;
    Component readY, writeY;
    Matrix source;
    u8 *base = (u8 *)p;
    func_00441F40(&matrix);
    if (!D_0072C6F0)
        D_0072C6F0 = 1;
    s32 state = -1;
    if (!p->blocked && !(p->delay > 0.0f))
        state = p->state;
    switch (state) {
    case -1:
        break;
    case 0: {
        func_00104470(p, 1);
        func_0010EFE0(p->model, D_006BCF30);
        if (!func_001651E4(base + 0x4FC)) {
            Octaword_fromText(&name, D_006BCC08);
            copy = name;
            func_00165518(&handle, &copy, p->position, func_0044BD3C(0.5f, 0.5f, 0.5f, 0.0f));
            *(Handle *)(base + 0x4FC) = handle;
            func_0010CD14(base + 0x20C0);
        }
        p->active = 0;
        p->busy = 1;
        func_0010CD14(base + 0x20C0);
        func_0010CD64(base + 0x7A0, 2.2f);
        func_0010CD64(base + 0x880, 2.2f);
        func_0010CD14(base + 0x6C0);
        func_0010CD14(base + 0x13C0);
        func_0010CD14(base + 0x21C0);
        func_0010BCD0();
        u8 *event = (u8 *)_Znwj(0xF0);
        func_00107B3C(event, D_006BDD40, D_006BDD50);
        p->event = event;
        func_00207F90(base + 0x410);
        func_00108990(D_006BDD60, 0.5f);
        func_0010B1F0(0);
        break;
    }
    case 1:
        if (p->event[0xD4]) {
            func_00105378(base + 0x410);
            func_00107FC0(p->event);
            func_00104470(p, 1);
            func_00108990(D_006BD2F8, 0.5f);
            func_0010B1F0(1);
        }
        break;
    case 2: {
        s128 *position = &p->position;
        func_0029023C(&hit, Add((Vec)p->position, Pack(0, 10, 0, 0)), Add((Vec)p->position, Pack(0, -1, 0, 0)), 0, 0, 0);
        if (hit.missed()) {
            readY.value = position;
            readY.axis = 1;
            f32 y = readLane(p->position, readY.axis);
            writeY.value = position;
            writeY.axis = 1;
            p->position = func_0044BD80(p->position, writeY.axis, y - 0.2f);
        }
        if (func_0010E7F0(p->model, 0))
            func_00104470(p, 1);
        break;
    }
    case 3: {
        func_0010CD9C(base + 0x7A0);
        func_0010CD9C(base + 0x880);
        func_0010A744(base + 0x2D64, 1);
        func_0010A73C(base + 0x2D64, 1);
        if (func_001651E4(base + 0x4FC)) {
            func_0016525C(base + 0x4FC, 1);
            func_0010CD14(base + 0x2140);
        }
        p->busy = 0;
        p->active = 1;
        Actor *child = (Actor *)_Znwj(0x950);
        boss_Laser_006A48B8_construct(child, p);
        p->child = child;
        D_00771490 = (Vec)func_00108830();
        func_0010CD14(base + 0x2240);
        func_00104470(p, 1);
        break;
    }
    case 4: {
        func_0010F56C(&source, p->model, D_006BD4D0);
        matrix = source;
        Vec current = (Vec)func_00108830();
        Vec lift = Pack(0, 5, 0, 0);
        Vec delta = __builtin_mips5900_vsub(15, current, D_00771490, current);
        f32 dt = p->delta;
        delta = __builtin_mips5900_vmulf(15, delta, 2.5f, delta);
        delta = __builtin_mips5900_vmulf(15, delta, dt, delta);
        D_00771490 = __builtin_mips5900_vadd(15, D_00771490, delta, D_00771490);
        Vec aim = __builtin_mips5900_vadd(15, D_00771490, lift, lift);
        aim = __builtin_mips5900_vsub(15, aim, (Vec)matrix.row[3], aim);
        Vec sum = __builtin_mips5900_vmul(15, aim, aim, aim);
        sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
        sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
        p->child->direction = (s128)__builtin_mips5900_vmulf(
            15, aim, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sum, 1)), aim);
        *(s128 *)((u8 *)p->child + 0x130) = p->child->position = matrix.row[3];
        p->direction = func_0010694C(p->direction, func_001063BC(p->position), dt + dt);
        if (func_001044B8(p, 1) > 5.0f) {
            func_0010CD9C(base + 0x6C0);
            func_001043E8(p->child, 3, 1);
            p->child = 0;
            func_0010CD14(base + 0x22C0);
            func_00104470(p, 1);
        }
        break;
    }
    case 5:
        func_001043E8(p, func_00468528(p), 1);
        break;
    }
}
}
