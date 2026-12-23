/* matching device: use -mvu0-use-vf1-vf31 for vector math and -fno-strict-aliasing for the point copies. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: read the constant unit vector from vf0. */
register Vec unit asm("vf0");
struct Name { s128 lo, hi; };
struct Entry { Vec point; u128 data[6]; };
/* Layout inferred from the actor lookup and the two adjacent counters. */
struct State {
    u8 pad[0x14];
    void *actor;
    u8 pad18[0x40];
    s32 frame, count;
};

extern "C" {
extern const char D_00718B08[], D_00718D48[], D_00718D98[];
Entry *func_005E25D0(Entry *, void *);
void func_0037C0D8(const char *);
void func_00379864(Entry *);
u128 func_0037A948();
f32 func_0037B960(const char *, f32);
void BulletEntity_006AEAB8_create(Name *, const char *, s128, s128, s32);

void func_005E1DE8(State *self)
{
    if ((self->frame & 15) != 1)
        return;
    struct { Name name; Entry entry; Vec saved; } w;
    w.name.hi = w.name.lo = 0;
    func_005E25D0(&w.entry, self->actor);
    s128 start = (s128)w.entry.point;
    func_0037C0D8(D_00718B08);
    func_00379864(&w.entry);
    w.entry.point = w.saved = (Vec)func_0037A948();
    f32 height = func_0037B960(D_00718D48, 0.0f);
    /* matching device: preserve the source point in vf2. */
    register Vec origin asm("vf2") = w.saved;
    /* matching device: combine the component pairs in EE general registers. */
    s128 xy = m2c_ee_ppacw_bits(height, 0.0f);
    Vec offset = (Vec)m2c_ee_ppacw(m2c_ee_ppacw_bits(0.0f, 0.0f), xy);
    Vec initial = (Vec)start;
    Vec point = __builtin_mips5900_vadd(15, origin, offset, origin);
    /* matching device: load the counter into t6 after the vector sum. */
    register s32 count asm("t6");
    __asm__("lw %0,%1" : "=r"(count) : "m"(self->count), "j"(point));
    ++count;
    self->count = count;
    w.entry.point = point;

    /* matching device: form the difference in vf1 before the length calculation. */
    register Vec delta asm("vf1") = __builtin_mips5900_vsub(15, point, initial, point);
    Vec d = __builtin_mips5900_vmul(15, delta, delta, delta);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    /* matching device: use a separate vector for the normalized direction. */
    register Vec direction asm("vf2") = __builtin_mips5900_vmulf(15, delta, inv, d);
    /* matching device: send the scaled direction to the call from vf1. */
    register Vec scale asm("vf1") = __builtin_mips5900_vpromotef((f32)count);
    Vec vel = __builtin_mips5900_vmulbc(15, direction, scale, 1, scale);
    BulletEntity_006AEAB8_create(&w.name, D_00718D98, start, (s128)vel, 0);
}
}
