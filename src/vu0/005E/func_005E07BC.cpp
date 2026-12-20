/* matching device: -mvu0-use-vf1-vf31 enables the VU0 builtins. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
struct Name { u128 lo, hi; };
struct Entry { Vec pos; u128 data[8]; };
struct Object {
    u8 pad[0x80];
    Name key;
    u8 padA0[0xCC];
    void *table;
};

static inline f32 reduce_period(f32 value, f32 period) {
    f32 q = value / period;
    /* matching device: convert using the EE rounding mode */
    __asm__("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(q));
    return value - q * period;
}

static inline f32 wrap_angle(f32 angle) {
    if (angle < 0.0f)
        return reduce_period(angle - 3.1415927f, 6.2831855f) + 3.1415927f;
    angle += 3.1415927f;
    angle = reduce_period(angle, 6.2831855f);
    return angle - 3.1415927f;
}

/* matching device: replace the Y lane and sign extend each scalar for the FPU. */
static inline s128 flat(s128 pos, f32 y)
{
    s128 low;
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(pos));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(pos, pos), low);
}

static inline f32 lowWord(s128 pos)
{
    f32 result;
    /* matching device: extend the low word before moving it into the FPU. */
    __asm__("sll %0,%1,0" : "=r"(result) : "r"(pos));
    return result;
}

extern "C" {
s32 func_00379B9C(Entry *, const Name &, s32);
s32 func_0037EEB0(void *, Entry *);
u128 func_0037A948();
f32 func_00377D40(f32, f32);

f32 func_005E07BC(Object *self)
{
    Entry entry;
    Name key = self->key;
    func_00379B9C(&entry, key, 1);
    if (!func_0037EEB0(self->table, &entry))
        return 0.0f;
    Vec pos = (Vec)func_0037A948();
    Vec delta = __builtin_mips5900_vsub(15, pos, entry.pos, pos);
    s128 horizontal = flat((s128)delta, 0.0f);
    f32 x = lowWord(horizontal);
    f32 z = lowWord(m2c_ee_pcpyud(horizontal, 0));
    return 1.5707964f - wrap_angle(func_00377D40(x, z));
}
}
