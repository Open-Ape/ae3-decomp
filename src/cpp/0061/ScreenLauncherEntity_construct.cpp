#include "game/entity/ScreenLauncherEntity.h"
#include "m2c_macros.h"

typedef simd::Octaword Name;

extern "C" {
void Entity_construct_base(Entity *, const void *, s32, const Name *, s32);
void Octaword_fromText(Name *, const char *);
void func_003885BC(void *);
extern M2C_UNK ScreenLauncherEntity_vtable;
extern M2C_UNK D_006B7220;
extern M2C_UNK D_006B7238;
extern M2C_UNK D_0071D9A0;

void ScreenLauncherEntity_construct(ScreenLauncherEntity *self, const Name *name, const Name *triggerName, void *screen,
                                    const char *text, const Name *last)
{
    Entity_construct_base(self, &D_0071D9A0, sizeof(ScreenLauncherEntity), name, 5);
    *(const void **)self = &ScreenLauncherEntity_vtable;
    self->holder.vtable = &D_006B7220;
    self->holder.owner = self;
    self->holder.screen = screen;
    self->holder.f0C = false;
    self->holder.f0D = false;
    Octaword_fromText(&self->f080, text);
    func_003885BC(self->f0A0);
    u128 start = triggerName->lo;
    self->triggerEntity[0] = 0;
    *(u128 *)&self->triggerName.lo = start;
    *(u128 *)&self->triggerName.hi = triggerName->hi;
    *(u128 *)&self->f0D0.lo = last->lo;
    self->opened = false;
    *(u128 *)&self->f0D0.hi = last->hi;
    self->trigger.on = false;
    self->trigger.f08 = self->trigger.f0C = 9;
    self->trigger.vtable = &D_006B7238;
    self->trigger.f10 = 0;
    self->trigger.next = false;
}
}
