#include "common.h"
#include "m2c_ee_packed.h"

/* Inferred from the two copied quadwords and the string at descriptor offset four. */
typedef struct Name { s128 lo, hi; } Name;
typedef struct Descriptor { u32 pad; const char *name; } Descriptor;
typedef struct Entity {
    u8 pad[0x176];
    u8 flag;
    u8 pad177[9];
    s128 matrix[4];
    void *table;
    u8 pad1C4[8];
    s32 state;
    u8 pad1D0[4];
    Descriptor *descriptor;
    s32 index;
    s32 active;
} Entity;

extern u8 D_006A3B50[];
void func_00275344(Entity *, void *, s128, s128, Name *, Name *);
void func_00441F40(void *);
void func_0010E734(Entity *);
void Octaword_fromText(Name *, const char *);

/* matching device: inline the shared initializer at both entry points. */
static inline __attribute__((always_inline)) void initEntity(Entity *self, void *owner, const Name *key, Descriptor *desc, s32 index)
{
    Name copy, name;
    Name *out = &name;
    /* matching device: one zero in t7 feeds the low pair of both vectors and the high pair of the direction. */
    register f32 z asm("t7") = 0.0f;
    s128 xy = m2c_ee_ppacw_bits(z, z);
    s128 zw = m2c_ee_ppacw_bits(z, 1.0f);
    s128 dir = m2c_ee_ppacw(zw, xy);
    copy.lo = key->lo;
    copy.hi = key->hi;
    Octaword_fromText(out, desc->name);
    s128 zero = m2c_ee_ppacw(xy, xy);
    func_00275344(self, owner, zero, dir, &copy, out);
    func_00441F40(self->matrix);
    self->descriptor = desc;
    self->index = index;
    self->table = D_006A3B50;
    self->active = 0;
    func_0010E734(self);
    self->state = 0;
    self->flag = 0;
}

void func_0010E3EC(Entity *self, void *owner, const Name *key, Descriptor *desc, s32 index)
{
    initEntity(self, owner, key, desc, index);
}

void func_0010E4CC(Entity *self, void *owner, const Name *key, Descriptor *desc, s32 index)
{
    initEntity(self, owner, key, desc, index);
}
