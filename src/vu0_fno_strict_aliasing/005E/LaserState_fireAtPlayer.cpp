/* matching device: use -mvu0-use-vf1-vf31 for vector math and -fno-strict-aliasing for the point copies. */
#include "m2c_ee_packed.h"
#include "game/objects/LaserState.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: read the constant unit vector from vf0. */
register Vec unit asm("vf0");
struct Name { s128 lo, hi; };
struct Entry { Vec point; u128 data[6]; };

extern "C" {
extern const char D_00718B08[], D_00718D48[], D_00718D98[];
Entry *HugeSpecterEntity_getLaserStart(Entry *, void *);
void luaParam_setNamespace(const char *);
void EntityTransform_construct(Entry *);
u128 getPlayerPosition();
f32 luaParam_getNumber(const char *, f32);
void Bullet_create(Name *, const char *, s128, s128, s32);

/* Fires a laser shot at the player every 16 frames; each shot of a series gets a larger direction vector, so probably
 * flies faster. */
void LaserState_fireAtPlayer(LaserState *self)
{
    if ((self->frame & 15) != 1)
        return;
    struct { Name name; Entry entry; Vec saved; } w;
    w.name.hi = w.name.lo = 0;
    HugeSpecterEntity_getLaserStart(&w.entry, self->actor);
    s128 start = (s128)w.entry.point;
    luaParam_setNamespace(D_00718B08);
    EntityTransform_construct(&w.entry);
    w.entry.point = w.saved = (Vec)getPlayerPosition();
    f32 height = luaParam_getNumber(D_00718D48, 0.0f);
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
    Bullet_create(&w.name, D_00718D98, start, (s128)vel, 0);
}
}
