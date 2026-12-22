#include "common.h"
#include "m2c_ee_packed.h"

namespace {
/* Layout inferred from the hit message, effect calls and the two sound slots. */
typedef float Vec __attribute__((vector_size(16)));
struct Message { s128 direction, point; f32 power; s128 key; s64 serial; };
struct Target;
struct VTable {
    void *pad[2];
    void **(*parts)(Target *, s128);
    void *gap[3];
    s32 (*hit)(Target *, void *, s32, Message *);
};
struct Target { VTable *vt; u8 pad[0x2C]; Vec position; };
struct Actor {
    u8 pad[0x200];
    u8 movement[0x40];
    f32 ax, ay, pad248, height, height1, height2;
    u8 pad258[0x178];
    u8 sound[4];
    u8 pad3D4[0x47C];
    u8 special;
};
struct Owner {
    u8 pad[4];
    Actor *actor;
    u8 gap[0x9C];
    s32 level, padA8;
    const char *sounds[2];
    s32 hits;
};
struct Center { Vec pos; f32 size; };
struct Action {
    u8 pad[8];
    s64 serial;
    s32 pad10;
    f32 power;
    u8 pad18[12];
    Center *center;
    /* matching device: the packed input type lets the position spill before the two vector scales. */
    s128 *source;
    Actor *actor;
    u8 pad30[0x30];
    Owner *owner;
};
struct Name { s128 key[2]; };
struct Handle { u16 id, generation; };
struct Random;

/* matching device: use VU0 and the unit W component of vf0. */
register Vec unit asm("vf0");
static inline Vec flat(s128 v, f32 zero)
{
    s128 lo;
    /* matching device: replace Y and retain the upper two lanes. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(zero), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline Vec normalize(Vec v)
{
    Vec dot = __builtin_mips5900_vmul(15, v, v, v);
    dot = __builtin_mips5900_vaddbc(11, dot, dot, 2, dot);
    dot = __builtin_mips5900_vaddbc(15, dot, dot, 4, dot);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, dot, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

#ifdef VERSION_SCPS_15096
/* The Japanese version draws its random numbers inline. */
static inline f32 randomBetween(f32 low, f32 high)
{
    Vec v;
    /* matching device: draw the next number (1 to 2) from the VU0 random register, in statement order. */
    asm volatile("vrnext.x %0,R" : "=j"(v));
    v = __builtin_mips5900_vsubbc(1, v, unit, 8, v);
    f32 x;
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x * (high - low) + low;
}
#endif
}

extern "C" {
extern s128 D_0070C0E0, D_0070C0F0;
extern const char D_0070C050[], D_0070C100[], D_0070C110[], D_0070C128[];
extern void *D_00697CF0;
extern Random D_00698E48;
s32 func_00221668(s32);
Vec func_003518D8(Action *, Vec, Vec, f32);
f32 func_0036F548(Random *, f32, f32);
s32 func_0020C62C(void *, Vec, Vec, f32, f32);
void func_0035AB88(Name *, const char *);
void *func_00165494(Handle *, Name *, s128, s128, Vec);
void func_0020D07C(void *, Handle *, f32);
void func_00168A3C();
void func_00168838(f32, f32);
void func_00168968(f32, f32, f32);
void func_00344FF8(Actor *, s32);
f32 func_0057F64C(f32);
void func_003452F8(Actor *, Vec, f32 (*)(f32), f32, f32);
void func_00349B50(void *, const char *);
void func_0020C0F8(f32, f32, f32, f32);
s32 func_00343800(Actor *);
void func_00331BC4(void *, Vec);
f32 func_0044C3A8(s128);

s32 func_0058EFDC(Action *self, Target *target, s32 arg)
{
    if (func_00221668((s32)target))
        return 0;
    Message message;
    Handle handle;
    Name name;
    Vec up = (Vec)m2c_ee_vec4_bits(0.0f, 8.0f, 0.0f, 0.0f);
    Vec pos = __builtin_mips5900_vadd(15, target->position, up, up);
    Vec center = self->center->pos;
    Vec source = (Vec)*self->source;
    Vec a = __builtin_mips5900_vmulf(15, source, 0.3f, source);
    Vec b = __builtin_mips5900_vmulf(15, pos, 0.7f, pos);
    Vec point = func_003518D8(self, __builtin_mips5900_vadd(15, a, b, a), center, 8.0f);
    /* matching device: reuse vf3 for the position difference and keep it there until the lane transfer. */
    register Vec delta asm("vf3") = __builtin_mips5900_vsub(15, pos, center, pos);
    asm("" : "+j"(delta));
    Vec dir = normalize(flat((s128)delta, 0.0f));
    f32 power = self->power;
    if (self->owner->level > 0) {
        f32 scaled = power * 1.3724999f;
        /* matching device: truncate in the FPU before restoring single precision. */
        asm("cvt.w.s %0,%1" : "=f"(scaled) : "f"(scaled));
        /* matching device: convert the truncated integer in place without a general register transfer. */
        asm("cvt.s.w %0,%1" : "=f"(power) : "f"(scaled));
    }
    s128 key = self->actor->special ? D_0070C0E0 : (s128)0;
    void *context = D_00697CF0;
    s64 serial = self->serial;
    message.direction = (s128)dir;
    message.point = (s128)point;
    message.power = power;
    message.key = key;
    message.serial = serial;
    s32 hit = target->vt->hit(target, context, arg, &message);
    if (!hit)
        return 0;
    /* matching device: use the XOR test for the one result that increments the hit counter. */
    if ((hit ^ 1) == 0)
        ++self->owner->hits;

    /* matching device: keep the owner in t5 across the level and actor loads. */
    register Owner *owner asm("t5") = self->owner;
    /* matching device: preserve the actor in s3 across both part callbacks. */
    register Actor *actor asm("s3") = owner->actor;
    s32 strong = owner->level > 0;
    /* matching device: truncate the comparison to a byte before saving it for the effect selection. */
    strong = (u8)strong;
    void **parts = target->vt->parts(target, D_0070C0F0);
    if (parts) {
#ifdef VERSION_SCPS_15096
        for (s32 i = 0; i < 2; ++i) {
            void *part = parts[i];
            if (!part)
                continue;
            f32 t = randomBetween(0.06f, 0.1f);
#else
        for (s32 i = 1; i >= 0; --i) {
            /* matching device: keep each part in s2 across the random and effect calls. */
            register void *part asm("s2") = *parts++;
            if (!part)
                continue;
            f32 t = func_0036F548(&D_00698E48, 0.06f, 0.1f);
#endif
            func_0020C62C(part, dir, point, t, self->power * 0.099999994f);
            if (strong) {
                func_0035AB88(&name, D_0070C050);
                s128 xy = m2c_ee_ppacw_bits(0.7f, 0.7f);
                s128 size = m2c_ee_ppacw(m2c_ee_ppacw_bits(0.0f, 0.7f), xy);
                func_00165494(&handle, &name, 0, size, dir);
                func_0020D07C(part, &handle, 0.0f);
            }
        }
    }

    f32 size = self->center->size;
    f32 scale;
    /* matching device: cap the scale in the FPU before the size branch. */
    asm("min.s %0,%1,%2" : "=f"(scale) : "f"(size * 0.16666666f), "f"(1.5f));
    const char *effect;
    f32 speed;
    s32 mode;
    if (size >= 9.0f) {
        scale = 1.5f;
        speed = -3.0f;
        effect = D_0070C100;
        mode = 11;
        func_00168A3C();
        func_00168838(0.3f, 0.4f);
        func_00168968(0.2f, 3.0f, -5.0f);
    } else {
        speed = -1.5f;
        effect = D_0070C100;
        mode = 3;
        if (func_00343800(actor)) {
            speed = -2.0f;
            mode = 7;
            scale = 1.25f;
            s128 v = m2c_ee_vec4_bits(0.25f, 0.3f, 0.25f, 0.0f);
            func_00331BC4(actor->movement, flat(v, 0.0f));
            f32 height = actor->height * func_0044C3A8(v);
            actor->height1 = actor->height2 = actor->height = height;
            actor->ay = 0.0f;
            actor->ax = 0.0f;
        }
    }
    if (strong) {
        scale = 0.5f;
        effect = D_0070C110;
    }

    Name *keyPtr = &name;
    s128 xy = m2c_ee_ppacw_bits(scale, scale);
    /* matching device: use t7 for zero before reusing it for the packed X and Y lanes. */
    register f32 zero asm("t7") = 0.0f;
    s128 zw = m2c_ee_ppacw_bits(zero, scale);
    s128 extent = m2c_ee_ppacw(zw, xy);
    func_0035AB88(keyPtr, effect);
    Handle *out = &handle;
    Name *nameArg;
    /* matching device: retain the contact point in fp until the second effect call. */
    register Vec pt asm("fp") = point;
    /* matching device: form the key address before packing the scale. */
    asm("" : : "r"(keyPtr));
    /* matching device: move the key after the handle address and before the two packed arguments. */
    asm("move %0,%3" : "=r"(nameArg), "+r"(pt), "+r"(extent) : "r"(keyPtr), "r"(out));
    func_00165494(out, nameArg, (s128)pt, extent, dir);
    func_00344FF8(actor, mode);
    if (self->owner->level > 0)
        speed *= 1.5f;
    func_003452F8(actor, dir, func_0057F64C, speed, 0.2f);
    for (s32 i = 0; i < 2; ++i) {
        const char *sound = self->owner->sounds[i];
        if (i == 0 && strong)
            sound = D_0070C128;
        if (sound)
            func_00349B50(actor->sound, sound);
    }
    func_0020C0F8(0.1f, 2.0f, 0.3f, 0.0f);
    return 1;
}
}
