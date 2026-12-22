#include "m2c_ee_packed.h"

static inline s32 Eq128(u128 a, u128 b)
{
    s128 equal = m2c_ee_pceqw(a, b);
    u64 different = ~(u64)m2c_ee_ppach(0, equal);
    s32 result;
    /* matching device: test all four packed lanes with one unsigned comparison. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(different));
    return result;
}

/* Names are compared as two consecutive 16-byte values. */
struct Name {
    u128 words[2];
    bool operator==(const Name &o) const { return Eq128(words[0], o.words[0]) && Eq128(words[1], o.words[1]); }
};

/* The message layout and virtual slot are inferred from the call arguments. */
struct Obj;
struct Message {
    u128 bits;
    u128 other;
    f32 amount;
    u128 name;
    s64 serial;
};
struct Target {
    s32 (**vt)(Target *, Obj *, void *, Message *);
};
struct Obj {
    u8 pad0[0x140];
    Name name;
    u8 pad160[0x2C];
    s32 f18C;
};

extern "C" {
extern const char D_00719060[], D_00719070[], D_00719088[], D_00719098[], D_007190A8[], D_007190B8[], D_007190C8[],
    D_007190D8[], D_007190E8[], D_007190F8[];
extern u128 D_00719050;
extern s64 D_006A2F28;
Name func_0035AB88(const char *s) throw();
s32 func_0037A8AC(s32);
Target *func_00221644();
void func_0037C384(s32);
f32 func_0037B960(const char *, f32);
}

static inline s64 NextSerial()
{
    return D_006A2F28++;
}

static inline bool Is(Obj *self, const Name &o)
{
    return Eq128(self->name.words[0], o.words[0]) && Eq128(self->name.words[1], o.words[1]);
}

extern "C" void func_005E3BA0(Obj *self, s32 arg1, void *arg2)
{
    if (!func_0037A8AC(arg1))
        return;

    Name *name = &self->name;
    Name none;
    none.words[0] = 0;
    none.words[1] = 0;
    /* The name constructors are conditional even though the final result is discarded. */
#ifdef VERSION_SCPS_15096
    /* This version does not have the name "damage2player.fire". */
    (void)(Is(self, none) ||
           Is(self, func_0035AB88(D_00719060)) ||
           Is(self, func_0035AB88(D_00719088)) ||
           Is(self, func_0035AB88(D_00719098)) ||
           Is(self, func_0035AB88(D_007190A8)) ||
           Is(self, func_0035AB88(D_007190B8)) ||
           Is(self, func_0035AB88(D_007190C8)) ||
           Is(self, func_0035AB88(D_007190D8)) ||
           Is(self, func_0035AB88(D_007190E8)));
#else
    (void)(Is(self, none) ||
           Is(self, func_0035AB88(D_00719060)) ||
           Is(self, func_0035AB88(D_00719070)) ||
           Is(self, func_0035AB88(D_00719088)) ||
           Is(self, func_0035AB88(D_00719098)) ||
           Is(self, func_0035AB88(D_007190A8)) ||
           Is(self, func_0035AB88(D_007190B8)) ||
           Is(self, func_0035AB88(D_007190C8)) ||
           Is(self, func_0035AB88(D_007190D8)) ||
           Is(self, func_0035AB88(D_007190E8)));
#endif

    if (*name == func_0035AB88(D_00719060)) {
        /* matching device: pack the direction in a general register before the first call. */
        s128 direction = m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 0.0f);
        if (func_00221644()) {
            func_0037C384((s32)self);
            f32 power = func_0037B960(D_007190F8, 10.0f);
            Target *target = func_00221644();
            Message msg;
            msg.bits = direction;
            msg.other = 0;
            msg.amount = power;
            msg.name = D_00719050;
            msg.serial = NextSerial();
            target->vt[6](target, self, arg2, &msg);
        }
    }
    self->f18C = 0;
}
