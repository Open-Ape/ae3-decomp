/* matching device: -fno-optimize-sibling-calls preserves the final call and frame. */
#include "common.h"
#include "m2c_ee_packed.h"

/* Layout inferred from the owner chain and final word read. */
typedef struct { u8 pad[0xFC]; s32 handle; } Root;
typedef struct { Root *root; u8 pad[0x1A4]; void *items; } Group;
typedef struct { Group *group; } Owner;
typedef struct { u8 pad[0x80]; s128 value; } Item;
extern char D_00719FE8[];
s32 func_0037B2D4(void **, const char *);
void func_0038A5D0(void *, s128);
void func_0038A460(void *, f32, f32);
void func_0038A548(void *, s128);
f32 func_0023CAE8(s32, s32);
void func_0023C898(void *, f32);

/* matching device: read the low word as float bits in the source register. */
static inline f32 First(s128 v)
{
    f32 r;
    asm("sll %0,%1,0" : "=r"(r) : "0"(v));
    return r;
}

void func_0037F0C0(Owner *self, f32 x, f32 scale)
{
    Group *group = self->group;
    s32 handle = group->root->handle;
    if (handle) {
        f32 zero = 0.0f;
        Item *item = (Item *)func_0037B2D4(&group->items, D_00719FE8);
        /* matching device: build scalar pairs for the outer packed vector. */
        s128 xy = m2c_ee_ppacw_bits(zero, x);
        s128 zw = m2c_ee_ppacw_bits(zero, zero);
        func_0038A5D0(item, m2c_ee_ppacw(zw, xy));
        func_0038A460(item, zero, func_0023CAE8(handle, 0));
        /* matching device: the outer pack selects only the initialized low words. */
        s128 pair = m2c_ee_ppacw_bits(scale, scale);
        func_0038A548(item, m2c_ee_ppacw(pair, pair));
        func_0023C898((void *)handle, First(item->value));
    }
}
