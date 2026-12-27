/* matching device: -fno-strict-aliasing preserves the order of the settings copy and resets. */
#include "game/entity/FogHandlerEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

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
    bool same = sameName(((const Name *)(base + 0x90))->lo, none.lo) &&
                sameName(((const Name *)(base + 0x90))->hi, none.hi);
    return !same;
}

extern "C" {
extern const char D_007182F0[], FogHandlerEntity_vtable[], FogHandlerTrigger_vtable[];
void Entity_construct_base(FogHandlerEntity *, const char *, s32, const FogHandlerEntitySettings *, s32);
void MessagePipe_construct(void *);
void FogParam_construct(FogHandlerEntityFog *);
}

extern "C" void FogHandlerEntity_construct(FogHandlerEntity *self, const FogHandlerEntitySettings *settings)
{
    Entity_construct_base(self, D_007182F0, sizeof(FogHandlerEntity), settings, 5);
    *(const void **)self = FogHandlerEntity_vtable;
    self->trigger.vtable = (const TriggerPartMethods *)FogHandlerTrigger_vtable;
    self->trigger.on = 0;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    self->trigger.value = 0;
    self->trigger.next = 0;
    self->settings = *settings;
    self->partCount = 0;
    self->started = 0;
    MessagePipe_construct(self->messages);
    self->cleared = 0;
    FogParam_construct(&self->fog);
    self->clearTime = 0;
    while (occupied(self, self->partCount))
        ++self->partCount;
}
