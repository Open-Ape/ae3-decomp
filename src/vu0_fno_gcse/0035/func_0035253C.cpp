/* Applies the attack in self to target and starts the effects that belong to the answer. */
/* matching device: the folder's -fno-gcse keeps the second test of the answer. */
#include "common.h"
#include "m2c_ee_packed.h"

namespace {
/* Layouts inferred from the hit message and the effect calls. */
typedef float Vec __attribute__((vector_size(16)));
struct Message { s128 direction, point; f32 power; s128 key; s64 serial; };
struct Target {
    virtual void v0();
    virtual void v1();
    virtual void **parts(s128 name);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual s32 hit(Target *attacker, s32 arg, const Message *message);
    u8 pad[0x2C];
    s128 position;
};
struct Attack {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void blocked(s128 point, Vec direction, s32 arg);
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void finish(s32 answer);
    s32 pad4;
    s64 serial;
    Target *attacker;
    f32 power;
    u8 pad18[12];
    Vec *source;
    Target *owner;
    bool low;
};
struct Name {
    s128 key[2];
    /* The member copy keeps the two loads ahead of the two stores. */
    Name(const Name &other) { key[0] = other.key[0]; key[1] = other.key[1]; }
};
struct Handle { u16 id, generation; };
struct Random;

/* matching device: use VU0 and the unit W component of vf0. */
register Vec unit asm("vf0");

#ifdef VERSION_SCPS_15096
/* A random number between the two limits. */
static inline f32 range(f32 low, f32 high)
{
    Vec r;
    f32 x;
    /* matching device: the draw from the VU0 random number register (1.0 to 2.0) is volatile, so nothing moves
       across it. */
    asm volatile("vrnext.x %0,R" : "=j"(r));
    r = __builtin_mips5900_vsubbc(1, r, unit, 8, r);
    /* matching device: read the low word of the lanes as a float. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(r));
    return low + (high - low) * x;
}
#endif

static inline Vec flat(Vec v)
{
    s128 lo;
    /* matching device: replace Y and retain the upper two lanes. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(0.0f), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud((s128)v, (s128)v), lo);
}

static inline Vec normalize(Vec v)
{
    Vec dot = __builtin_mips5900_vmul(15, v, v, v);
    dot = __builtin_mips5900_vaddbc(11, dot, dot, 2, dot);
    dot = __builtin_mips5900_vaddbc(15, dot, dot, 4, dot);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, dot, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline Vec scaled(Vec v, f32 factor) { return __builtin_mips5900_vmulf(15, v, factor, v); }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
}

extern "C" {
extern s128 D_00713270, D_00713380;
extern const Name D_00713390;
extern Random D_00698E48;
/* matching device: the argument is declared as a pointer; the definition takes it as s32. */
s32 func_00221668(Target *);
f32 func_0036F548(Random *, f32, f32);
s32 func_0020C62C(void *, Vec, s128, f32, f32);
void *func_00349680();
s32 func_0036252C(const Name *, s128, s32, s32, s32, s32, s32, f32);
/* matching device: the last vector is declared as a float vector; the definition takes it as s128. */
void *func_00165494(Handle *, void *, s128, s128, Vec);

s32 func_0035253C(Attack *self, Target *target, s32 arg)
{
    if (target) {
        if (target == self->owner || func_00221668(target))
            return 0;
        Vec sum = add(add(scaled(*self->source, 0.5f), scaled((Vec)target->position, 0.5f)),
                        (Vec)m2c_ee_vec4_bits(0.0f, 4.0f, 0.0f, 0.0f));
        Target *attacker = self->attacker;
        Vec offset = sub(sum, (Vec)attacker->position);
        s128 point = (s128)sum;
        Vec direction = normalize(flat(offset));
        s128 key = self->low ? D_00713380 : (s128)0;
        Message message;
        message.direction = (s128)direction;
        message.point = point;
        message.power = self->power;
        message.key = key;
        message.serial = self->serial;
        s32 answer = target->hit(attacker, arg, &message);
        /* matching device: the answers are compared with XOR. */
        if ((answer ^ 1) == 0) {
            void **parts = target->parts(D_00713270);
            if (parts) {
                for (s32 i = 0; i < 2; ++i) {
                    void *part = parts[i];
                    if (part)
#ifdef VERSION_SCPS_15096
                        func_0020C62C(part, direction, point, range(0.06f, 0.1f),
#else
                        func_0020C62C(part, direction, point, func_0036F548(&D_00698E48, 0.06f, 0.1f),
#endif
                                      self->power * 0.099999994f);
                }
            }
            if ((answer ^ 1) == 0) {
                void *effect = func_00349680();
                /* The position is read before the sound name is copied. */
                s128 position = self->owner->position;
                Name sound = D_00713390;
                func_0036252C(&sound, position, 64, 64, 0, 0, 0, 1.0f);
                Handle handle;
#ifdef VERSION_SCPS_15096
                f32 size = range(1.3f, 1.5f);
                /* matching device: the size goes through a general register before it is packed. */
                asm("" : "+r"(size));
#else
                f32 size = func_0036F548(&D_00698E48, 1.3f, 1.5f);
#endif
                func_00165494(&handle, effect, point, m2c_ee_vec4_bits(size, size, size, 0.0f), direction);
            }
            self->finish(answer);
            return 1;
        }
        if ((answer ^ 2) == 0 || (answer ^ 3) == 0) {
            self->blocked(point, direction, 0);
            self->finish(answer);
        }
    }
    return 0;
}
}
