/* matching device: -mvu0-use-vf1-vf31 enables the VU constant vector. */
#include "common.h"
#include "m2c_ee_packed.h"

/* Layout inferred from the name copy, owner chain and final word read. */
typedef struct { s128 a, b; } Name;
typedef struct { u8 pad[0xFC]; s32 handle; } Root;
typedef struct { Root *root; u8 pad[0x1A4]; void *items; } Group;
typedef struct { Group *group; u8 pad[0x2C]; Name name; } Owner;
typedef struct { u8 pad[0x80]; s128 value; } Item;
extern char D_00719FE8[];
s32 ValueInterfaceMap_get(void **, const char *);
void ValueInterface_reqImm(void *, s128);
void ValueInterface_reqLimX(void *, f32, f32);
void ValueInterface_reqVelocity(void *, s128);
f32 Animator_getLength(s32, s32);
void Animator_setFirstTime(void *, f32);

/* matching device: read the low word as float bits. */
static inline f32 First(s128 v)
{
    f32 r;
    asm("sll %0,%1,0" : "=r"(r) : "r"(v));
    return r;
}

void Animator_setMotionByName(s32, s32);
typedef float Vec __attribute__((vector_size(16)));

/* Starts a named animation of the model from the beginning with the given speed; 0 keeps the first picture. */
void EntityModel_playMotion(Owner *self, const Name *name, f32 scale)
{
    /* matching device: the VU constant vector supplies (0, 0, 0, 1). */
    register Vec unit asm("vf0");
    Name copy;
    s32 handle = self->group->root->handle;
    copy = *name;
    if (handle) {
        Animator_setMotionByName(handle, (s32)&copy);
        self->name = copy;
        Item *item = (Item *)ValueInterfaceMap_get(&self->group->items, D_00719FE8);
        ValueInterface_reqImm(item, (s128)unit);
        ValueInterface_reqLimX(item, 0.0f, Animator_getLength(handle, 0));
        /* matching device: the outer pack selects only the initialized low words. */
        s128 pair = m2c_ee_ppacw_bits(scale, scale);
        ValueInterface_reqVelocity(item, m2c_ee_ppacw(pair, pair));
        Animator_setFirstTime((void *)handle, First(item->value));
    }
}
