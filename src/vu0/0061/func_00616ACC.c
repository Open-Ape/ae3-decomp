/* matching device: enable VU0 vector arithmetic. */
#include "m2c_ee_packed.h"
typedef float Vec __attribute__((vector_size(16)));
typedef struct { s128 lo, hi; } Name;
typedef struct { u8 pad[0x2F4]; f32 speed; } Owner;
typedef struct {
    Owner *owner;
    u8 pad[12];
    s128 position;
    u8 pad20[0x30];
    s128 velocity;
} Object;

extern u128 func_0044BE04(u128);
extern s32 func_002216C0(s128 *);
extern s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);
extern Name D_0071CDC0;

static inline s128 point(s128 p)
{
    /* matching device: pack the homogeneous lane without conversion. */
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, p)), p);
}

void func_00616ACC(Object *self, s128 *other, Vec origin)
{
    Vec p = (Vec)point(self->position);
    Vec delta = __builtin_mips5900_vsub(15, p, origin, p);
    Vec direction = (Vec)func_0044BE04((u128)delta);
    f32 scale = 1.0f;
    if (func_002216C0(other))
        scale = 0.4f;
    self->velocity = (s128)__builtin_mips5900_vmulf(15, direction, self->owner->speed * scale, p);
    Name sound = D_0071CDC0;
    func_0036252C(&sound, point(self->position), 64, 64, 0, 0, 0, 1.0f);
}
