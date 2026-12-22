/* matching device: -fforce-addr computes the field addresses ahead of the height and direction selections. */
/* Picks a random playback range, height and angles for the requested motion, then starts its animation. */
#include "common.h"
#include "m2c_macros.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* Field names inferred from the random ranges and the descriptor playback rate. */
struct Motion {
    u8 pad[0x28];
    f32 sign;
    u8 pad2[0x1C];
    f32 rate, start, end, step, low, pitch, high, speed;
    f32 yaw;
    u8 pad3[0x34];
    s128 offset;
    u8 pad4[0x18];
    f32 time, duration, unknown, angles[3];
};

static inline f32 minimum(f32 a, f32 b)
{
    f32 result;
    /* matching device: one-instruction minimum. */
    __asm__("min.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: pack the scalar pairs before joining them into one quadword. */
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

static inline s32 getType(void *self) { return M2C_FIELD(self, s32 *, 0x180); }

/* Layout inferred from the descriptor calls and state updates. */
struct Params { f32 start, end, rate; };
struct Name { s128 text[2]; Params params; };

extern "C" {
void func_0031ADC4(void *, f32, f32);
void *func_0031AF8C(void *, void *, s32, f32);
void *func_00344DA0(void *);
s32 func_003497A8(void *, s32);
void func_00349B50(void *, const char *);
s32 func_00350970();
s32 func_00350F54(Name *, const char *, const Params *);
s32 func_0036F508(void *, s32, s32);
f32 func_0036F548(void *, f32, f32);
extern void *D_00697208;
extern u8 D_00698E48[];
extern const char D_0070EC58[], D_0070EC68[], D_0070EC78[], D_0070EC88[], D_0070EC98[];
extern const char D_0070ECA8[], D_0070ECB8[], D_0070ECC8[], D_0070ECD8[], D_0070ECE8[];
void func_00345520(void *, f32);
void func_003466E4(void *, s32, s32);
void func_00355934(void *, v4sf);
void func_0059F1E8(void *, s32);
void func_0034D024(void *);
}

#ifdef VERSION_SCPS_15096
/* A random number from 0 up to 1, drawn from the VU0 generator. */
static inline f32 random_unit()
{
    typedef float Lanes __attribute__((vector_size(16)));
    /* matching device: vf0 supplies the constant 1. */
    register Lanes one asm("vf0");
    Lanes drawn;
    f32 value;
    /* matching device: draw with an asm statement, so that the subtraction follows directly. The number is read as
       well as written, which keeps its register free of the values before it. */
    __asm__ volatile("vrnext.x %0,R" : "+j"(drawn));
    drawn = __builtin_mips5900_vsubbc(1, drawn, one, 8, drawn);
    /* matching device: read the low vector word as a float. */
    __asm__("sll %0,%1,0" : "=r"(value) : "r"(drawn));
    return value;
}

static inline f32 random_between(f32 low, f32 high)
{
    f32 unit = random_unit();
    return low + (high - low) * unit;
}
#else
/* Later versions call the shared generator. */
#define random_between(low, high) func_0036F548(D_00698E48, low, high)
#endif

extern "C" void func_0059CBC8(void *self, s32 kind)
{
    Name name;
    Params params;
    M2C_FIELD(self, f32 *, 0x8C) = 0.0f;
    Motion *motion = (Motion *)((u8 *)self + 0x30);
    u8 *body = M2C_FIELD(self, u8 **, 0x20);
    s32 positive = func_0036F508(D_00698E48, 0, 2);
    M2C_FIELD(self, f32 *, 0x58) = positive ? 1.0f : -1.0f;
    const char *key = NULL;
    s32 primary = func_00350970() == 0;
    if (kind == 16) {
        motion->rate = 1.0f;
        motion->start = 19.0f;
        motion->end = 21.0f;
        motion->step = 0.3f;
        f32 height = func_0036F548(D_00698E48, 28.0f, 30.0f);
        motion->yaw = 0.0f;
        motion->high = height;
        motion->low = height - 2.0f;
        motion->speed = 15.0f;
        motion->offset = pack(motion->yaw, 5.0f, motion->yaw, motion->yaw);
    } else if (kind == 17) {
        motion->step = motion->rate = 1.0f;
        motion->start = 21.0f;
        motion->end = 28.99f;
        motion->low = motion->high = func_0036F548(D_00698E48, 28.0f, 29.0f);
        motion->speed = 15.0f;
        motion->yaw = 0.0f;
    } else if (M2C_FIELD(self, s8 *, 0x1D0)) {
        f32 zero = 0.0f;
        motion->offset = pack(zero, func_0036F548(D_00698E48, 2.0f, 6.0f), zero, zero);
        motion->step = random_between(0.25f, 0.3f);
        motion->speed = 10.0f;
        if (primary)
            motion->high = func_0036F548(D_00698E48, 15.5f, 18.0f);
        else
            motion->high = func_0036F548(D_00698E48, 15.5f, 19.0f);
        motion->low = 13.0f;
        motion->pitch = func_0036F548(D_00698E48, -60.0f, 60.0f);
        if (kind == 13) {
            motion->start = motion->rate = 1.0f;
            motion->end = 7.0f;
            motion->yaw = 0.0f;
            key = D_0070EC68;
        } else if (kind == 14) {
            key = D_0070EC88;
            motion->rate = 0.75f;
            motion->start = 1.0f;
            motion->end = 7.0f;
            motion->yaw = func_0036F548(D_00698E48, 70.0f, 110.0f);
        } else {
            key = D_0070EC78;
            if (primary) {
                motion->start = motion->rate = 1.0f;
                motion->end = 7.0f;
                motion->step *= 0.35f;
            } else {
                motion->rate = 0.85f;
                motion->start = 1.0f;
                motion->end = 6.0f;
                motion->step *= 0.35f;
            }
            motion->yaw = func_0036F548(D_00698E48, -70.0f, -110.0f);
        }
    } else if (M2C_FIELD(self, s8 *, 0x1D1)) {
        motion->rate = 1.0f;
        motion->start = 2.0f;
        motion->end = 7.0f;
        motion->step = 0.4f;
        motion->low = motion->high = primary ? 11.0f : 12.0f;
        key = D_0070EC98;
        motion->speed = 23.0f;
        motion->yaw = -5.0f;
    } else {
        if ((u32)kind - 4 < 4) {
            /* matching device: vf0 supplies the hardware zero vector and W of one. */
            register v4sf unit asm("vf0");
            v4sf zero = __builtin_mips5900_vsub(15, unit, unit, unit);
            v4sf direction = M2C_FIELD(body, v4sf *, 0xE0);
            func_00355934(body + 0xE0, __builtin_mips5900_vsub(15, zero, direction, zero));
        }
        motion->yaw = func_0036F548(D_00698E48, -45.0f, 45.0f);
        motion->pitch = func_0036F548(D_00698E48, -30.0f, 30.0f);
        motion->speed = func_0036F548(D_00698E48, 10.0f, 15.0f);
        if (kind == 9 || kind == 7) {
            motion->rate = 1.5f;
            motion->start = 4.0f;
            motion->end = 12.0f;
            motion->step = random_between(0.4f, 0.7f);
            f32 height = func_0036F548(D_00698E48, 31.5f, 34.0f);
            motion->low = minimum(height - 1.0f, 31.0f);
            motion->high = height;
            key = D_0070ECA8;
        } else if (kind == 8 || kind == 6) {
            motion->rate = 1.0f;
            motion->start = 2.0f;
            motion->end = 10.0f;
            motion->step = random_between(0.3f, 0.5f);
            f32 height = func_0036F548(D_00698E48, 19.0f, 22.5f);
            motion->low = minimum(height - 2.0f, 19.0f);
            motion->high = height;
            key = D_0070ECB8;
        } else if (kind == 10 || kind == 4) {
            motion->rate = 1.0f;
            motion->start = 2.0f;
            motion->end = 10.0f;
            motion->step = random_between(0.3f, 0.5f);
            f32 height = func_0036F548(D_00698E48, 17.5f, 22.0f);
            motion->low = minimum(height - 1.0f, 20.0f);
            motion->high = height;
            key = D_0070ECC8;
        } else if (kind == 11 || kind == 5) {
            motion->rate = 1.5f;
            motion->start = 8.0f;
            motion->end = 15.0f;
            motion->step = random_between(0.4f, 0.7f);
            f32 height = func_0036F548(D_00698E48, 35.5f, 38.0f);
            motion->low = minimum(height - 1.0f, 35.0f);
            motion->high = height;
            key = D_0070ECD8;
        } else {
            /* matching device: the getter keeps the two type tests separate. */
            if (getType(self) == 2 || getType(self) == 3) {
                motion->rate = 0.8f;
                motion->start = 1.0f;
                motion->end = 7.0f;
                motion->step = random_between(0.2f, 0.25f);
                motion->low = 10.0f;
                motion->angles[1] = motion->angles[2] = motion->angles[0] = 90.0f;
                motion->duration = 0.0f;
                motion->time = 0.0f;
            } else {
                motion->rate = 0.9f;
                motion->start = 2.0f;
                motion->end = 6.5f;
                motion->step = random_between(0.15f, 0.3f);
                motion->low = 12.5f;
            }
            motion->high = func_0036F548(D_00698E48, 13.4f, 14.0f);
            if (kind == 3) {
                motion->low -= 0.5f;
                motion->high -= 0.5f;
            }
            motion->speed = func_0036F548(D_00698E48, 10.0f, 18.0f);
            motion->yaw = 0.0f;
            motion->pitch = 0.0f;
            key = D_0070ECE8;
            func_003466E4(body, 0, 1);
        }
    }
    if (key) {
        s32 layer = M2C_FIELD(self, s32 *, 0x1DC);
        s32 alternate = 0;
        if (M2C_FIELD(body, f32 *, 0x83C) < 1.5f) {
            layer = func_0036F508(D_00698E48, 8, 10);
            f32 threshold = M2C_FIELD(body, f32 *, 0x83C);
            alternate = threshold <= func_0036F548(D_00698E48, 0.0f, 1.0f);
        }
        s32 mode = 4;
        if (alternate)
            mode = 12;
        func_003497A8(body + 0x3D0, mode);
        func_00349B50(body + 0x3D0, D_0070EC58);
        f32 rate = motion->rate;
        func_0031ADC4(&params, 1.0f, 1.0f);
        func_00350F54(&name, key, &params);
        void *node = func_0031AF8C(func_00344DA0(body), &name, layer, rate);
        M2C_FIELD(M2C_FIELD(node, void **, 0x140), s32 *, 0x40) = 1;
        M2C_FIELD(body, f32 *, 0x844) = 0.0f;
        M2C_FIELD(body, s32 *, 0x8B8) = 3;
        if (!M2C_FIELD(self, s8 *, 0x1D0))
            func_00345520(body, -117.0f);
        if (M2C_FIELD(self, s8 *, 0x1D3))
            func_0059F1E8(D_00697208, 1);
        func_0034D024(self);
    }
}
