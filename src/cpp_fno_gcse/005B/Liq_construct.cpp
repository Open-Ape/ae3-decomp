/* matching device: -fno-gcse retains the repeated dimension loads around the allocations. */
#include "game/entity/Liq.h"
#include "m2c_ee_packed.h"

typedef simd::Octaword Name;

extern "C" {
extern const char Liq_vtable[], D_00715A20[], D_00715A28[], D_00715A30[], D_00715A38[],
    D_00715A40[], D_00715A50[], D_00715A60[], D_00715A70[], D_00715A78[], D_00715A88[];
void Entity_construct_base(Liq *, const char *, s32, const Name *, s32);
void luaParam_setNamespaceFromEntity(Liq *);
s32 luaParam_getInteger(const char *, s32);
f32 luaParam_getNumber(const char *, f32);
LiqPoint *MemoryManager_allocate(s32, const char *, const char *);

static inline void clear(LiqPoint *data, s32 n)
{
    /* Both loops repeatedly clear the first pair. The pointer never advances. */
    for (s32 i = 0; i < n; ++i) {
        data->x = 0.0f;
        data->y = 0.0f;
    }
}

void Liq_construct(Liq *self, const Name *name)
{
    Entity_construct_base(self, D_00715A20, 0xB0, name, 5);
    *(const char **)self = Liq_vtable;
    self->gridName = *name;
    self->frames = 0;
    luaParam_setNamespaceFromEntity(self);
    self->width = luaParam_getInteger(D_00715A28, 10);
    self->height = luaParam_getInteger(D_00715A30, 10);
    self->spacing = luaParam_getNumber(D_00715A38, 5.0f);
    f32 x = luaParam_getNumber(D_00715A40, 0.0f);
    f32 y = luaParam_getNumber(D_00715A50, 0.0f);
    /* matching device: carry Z in t4 across the integer size calculation. */
    register f32 z asm("t4") = luaParam_getNumber(D_00715A60, 0.0f);
    __asm__("" : "+r"(z));
    /* matching device: pack XY in t6 so t5 is available for the row count. */
    register s128 xy asm("t6");
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    self->origin = m2c_ee_ppacw(m2c_ee_ppacw_bits(1.0f, z), xy);
    self->first = MemoryManager_allocate(self->width * self->height * sizeof(LiqPoint), D_00715A70, D_00715A78);
    self->second = MemoryManager_allocate(self->width * self->height * sizeof(LiqPoint), D_00715A88, D_00715A78);
    clear(self->first, self->width * self->height);
    clear(self->second, self->width * self->height);
}
}
