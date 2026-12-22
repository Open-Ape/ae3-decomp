#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 makes the VU constant available. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct Matrix { Vec x, y, z; s128 pos; };
struct Handle { s16 id, generation; };

/* Inferred from the constructor, the destructor and the per-frame update. */
struct Missile {
    void *vtable;
    u8 pad4[0x5C];
    s128 previous, position, direction;
    u8 pad90[0x10];
    s128 target, ground;
    s32 muzzle, body, trail;
    Handle jet;
    s32 owner;
    f32 timer, life;
    s16 state;
    u16 flags;
    f32 speed, warmup, angle;
    s32 sound;
};

extern "C" {
extern u8 D_006B06B0[];
extern const Name D_006FB4F0;
extern const char D_006FB510[], D_006FB528[], D_006FB540[], D_006FB558[], D_006FB570[], D_006FB588[];
void func_0020AE70(Missile *, const char *, s32, s32, s32);
void func_0035AB88(Name *, const char *);
void func_00165494(Handle *, const Name *, s128, s128, s128);
void func_00441F40(Matrix *);
f32 func_004748AC(s128, s128);
s128 func_0044C3C8(s128, f32);
void func_00359E74(Matrix *, s128);
void *func_00281870();
void *func_0028197C(void *, const Name *);
s32 func_0027F8CC(void *, const Name *, const Matrix *, s32);
s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);
}

/* Shortest rotation that turns the Z axis into the given unit vector. */
static inline s128 fromZ(s128 to)
{
    Vec a;
    a = __builtin_mips5900_vsub(11, unit, unit, a);
    a = __builtin_mips5900_vaddbc(4, unit, unit, 8, a);
    f32 dot = func_004748AC((s128)a, to) + 1.0f;
    Vec cross = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, (Vec)to), (Vec)to, a);
    f32 length = __builtin_sqrtf(dot + dot);
    cross = __builtin_mips5900_vmulf(15, cross, 1.0f / length, cross);
    return func_0044C3C8((s128)cross, length * 0.5f);
}

extern "C" void func_00549958(Missile *self, s32 arg, s32 owner, s128 position, s128 direction, s128 target)
{
    Handle handle;
    Name name;
    Matrix m;
    Name sound;
    func_0020AE70(self, D_006FB510, 0xF0, arg, 7);
    self->owner = owner;
    self->sound = 0;
    self->jet.id = -1;
    self->position = position;
    self->vtable = D_006B06B0;
    self->muzzle = 0;
    self->previous = position;
    self->direction = direction;
    self->body = 0;
    self->target = target;
    self->jet.generation = -1;
    self->trail = 0;
    self->life = 8.0f;
    self->speed = 4.0f;
    self->timer = 1.0f;
    self->angle = 0.0f;
    self->state = 0;
    self->flags = 0;
    self->ground = target;
    self->warmup = 0.0f;
    func_0035AB88(&name, D_006FB528);
    func_00165494(&handle, &name, position, m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, 1.0f), direction);
    func_00441F40(&m);
    func_00359E74(&m, fromZ(self->direction));
    m.pos = self->position;
    name = D_006FB4F0;
    void *group = func_0028197C(func_00281870(), &name);
    func_0035AB88(&name, D_006FB540);
    self->muzzle = func_0027F8CC(group, &name, &m, 0);
    func_0035AB88(&name, D_006FB558);
    self->body = func_0027F8CC(group, &name, &m, 0);
    func_0035AB88(&name, D_006FB570);
    self->trail = func_0027F8CC(group, &name, &m, 0);
    func_0035AB88(&sound, D_006FB588);
    self->sound = func_0036252C(&sound, position, 64, 64, 0, 0, 0, 1.0f);
}
