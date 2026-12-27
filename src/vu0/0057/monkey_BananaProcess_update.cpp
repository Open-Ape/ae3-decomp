/* matching device: -mvu0-use-vf1-vf31 for the matrix and vector calculations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: use the fixed VU unit vector. */
register Vec unit asm("vf0");

/* Layouts inferred from the matrix call and the loop arguments. */
struct Matrix { Vec row[4]; };
struct Model { u8 pad[0x50]; Vec dir; };
struct Owner { void *vt; s32 id; u8 pad[12]; Model *model; };
struct Settings { u8 pad[0xA0]; u128 key[2], next[2]; s32 field; f32 count; };
struct Object { void *vt; Owner *owner; Settings *settings; };
struct Name { u128 a, b; };

extern "C" Matrix Puppet_markMatrixByName(Model *, u128 *);
extern "C" void BananaTrap_create(Name *, u128 *, Vec, Vec, s32);

extern "C" s32 monkey_BananaProcess_update(Object *self)
{
    Owner *owner = self->owner;
    Model *model = owner->model;
    Matrix m = Puppet_markMatrixByName(model, self->settings->key);

    Vec p = __builtin_mips5900_vmulbc(15, m.row[0], unit, 1, m.row[0]);
    p = __builtin_mips5900_vmaddbc(15, p, m.row[1], unit, 2, p);
    p = __builtin_mips5900_vmaddbc(15, p, m.row[2], unit, 4, p);
    p = __builtin_mips5900_vmaddbc(15, p, m.row[3], unit, 8, p);
    /* matching device: finish the VU product before keeping the position across loop calls. */
    u128 position = (u128)p;
    for (s32 i = 0; i < self->settings->count; ++i) {
        Name name;
        Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
        Vec dir = __builtin_mips5900_vsub(15, zero, model->dir, zero);
        name.b = name.a = 0;
        BananaTrap_create(&name, self->settings->next, (Vec)position, dir, owner->id);
    }
    return 2;
}
