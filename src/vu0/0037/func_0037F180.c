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
s32 func_0037B2D4(void **, const char *);
void func_0038A5D0(void *, s128);
void func_0038A460(void *, f32, f32);
void func_0038A548(void *, s128);
f32 func_0023CAE8(s32, s32);
void func_0023C898(void *, f32);

/* matching device: read the low word as float bits. */
static inline f32 First(s128 v)
{
    f32 r;
    asm("sll %0,%1,0" : "=r"(r) : "r"(v));
    return r;
}

void func_0023C3D8(s32, s32);
typedef float Vec __attribute__((vector_size(16)));

void func_0037F180(Owner *self, const Name *name, f32 scale)
{
    /* matching device: the VU constant vector supplies (0, 0, 0, 1). */
    register Vec unit asm("vf0");
    Name copy;
    s32 handle = self->group->root->handle;
    copy = *name;
    if (handle) {
        func_0023C3D8(handle, (s32)&copy);
        self->name = copy;
        Item *item = (Item *)func_0037B2D4(&self->group->items, D_00719FE8);
        func_0038A5D0(item, (s128)unit);
        func_0038A460(item, 0.0f, func_0023CAE8(handle, 0));
        /* matching device: the outer pack selects only the initialized low words. */
        s128 pair = m2c_ee_ppacw_bits(scale, scale);
        func_0038A548(item, m2c_ee_ppacw(pair, pair));
        func_0023C898((void *)handle, First(item->value));
    }
}
