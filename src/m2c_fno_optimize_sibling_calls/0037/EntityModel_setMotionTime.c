/* matching device: -fno-optimize-sibling-calls preserves the final call and frame. */
#include "common.h"
#include "m2c_ee_packed.h"

/* Layout inferred from the owner chain and final word read. */
typedef struct { u8 pad[0xFC]; s32 handle; } Root;
typedef struct { Root *root; u8 pad[0x1A4]; void *items; } Group;
typedef struct { Group *group; } Owner;
typedef struct { u8 pad[0x80]; s128 value; } Item;
extern char D_00719FE8[];
s32 ValueInterfaceMap_get(void **, const char *);
void ValueInterface_reqImm(void *, s128);
void ValueInterface_reqLimX(void *, f32, f32);
void ValueInterface_reqVelocity(void *, s128);
f32 Animator_getLength(s32, s32);
void Animator_setFirstTime(void *, f32);

/* matching device: read the low word as float bits in the source register. */
static inline f32 First(s128 v)
{
    f32 r;
    asm("sll %0,%1,0" : "=r"(r) : "0"(v));
    return r;
}

/* Moves the animation of the model to a time in seconds and lets it run from there with the given speed, backwards if
 * negative, still if 0. */
void EntityModel_setMotionTime(Owner *self, f32 x, f32 scale)
{
    Group *group = self->group;
    s32 handle = group->root->handle;
    if (handle) {
        f32 zero = 0.0f;
        Item *item = (Item *)ValueInterfaceMap_get(&group->items, D_00719FE8);
        /* matching device: build scalar pairs for the outer packed vector. */
        s128 xy = m2c_ee_ppacw_bits(zero, x);
        s128 zw = m2c_ee_ppacw_bits(zero, zero);
        ValueInterface_reqImm(item, m2c_ee_ppacw(zw, xy));
        ValueInterface_reqLimX(item, zero, Animator_getLength(handle, 0));
        /* matching device: the outer pack selects only the initialized low words. */
        s128 pair = m2c_ee_ppacw_bits(scale, scale);
        ValueInterface_reqVelocity(item, m2c_ee_ppacw(pair, pair));
        Animator_setFirstTime((void *)handle, First(item->value));
    }
}
