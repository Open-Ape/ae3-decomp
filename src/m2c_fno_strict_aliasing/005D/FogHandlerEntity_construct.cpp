/* matching device: -fno-strict-aliasing preserves the order of the settings copy and resets. */
#include "game/entity/FogHandlerEntity.h"
#include "m2c_ee_packed.h"

static inline s32 Equal(u128 value, u128 other)
{
    s128 eq = m2c_ee_pceqw(value, other);
    s32 result;
    /* matching device: pack the lanes and reduce the mask to a boolean. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(eq));
    return result;
}

struct Name {
    u128 lo, hi;
    Name() : lo(0), hi(0) {}
};

static inline bool occupied(const FogHandlerEntity *self, s32 count)
{
    Name none;
    u32 offset = count * sizeof(Name);
    const u8 *base = (const u8 *)self + offset;
    /* matching device: add the scaled index to self before applying the name field offset. */
    __asm__("" : "+r"(base));
    bool same = Equal(((const Name *)(base + 0x90))->lo, none.lo) &&
                Equal(((const Name *)(base + 0x90))->hi, none.hi);
    return !same;
}

extern "C" {
extern const char D_007182F0[], FogHandlerEntity_vtable[], D_006B4FD8[];
void Entity_construct_base(FogHandlerEntity *, const char *, s32, const FogHandlerEntitySettings *, s32);
void func_0037D5C0(void *);
void func_005D9B64(FogHandlerEntityFog *);
}

extern "C" void FogHandlerEntity_construct(FogHandlerEntity *self, const FogHandlerEntitySettings *settings)
{
    Entity_construct_base(self, D_007182F0, sizeof(FogHandlerEntity), settings, 5);
    *(const void **)self = FogHandlerEntity_vtable;
    self->trigger.vtable = D_006B4FD8;
    self->trigger.on = 0;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    self->trigger.value = 0;
    self->trigger.next = 0;
    self->settings = *settings;
    self->partCount = 0;
    self->started = 0;
    func_0037D5C0(self->messages);
    self->cleared = 0;
    func_005D9B64(&self->fog);
    self->clearTime = 0;
    while (occupied(self, self->partCount))
        ++self->partCount;
}
