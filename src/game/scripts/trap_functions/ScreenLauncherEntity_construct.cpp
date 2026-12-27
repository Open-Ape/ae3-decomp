/* The constructor of ScreenLauncherEntity. It stands beside trap_functions.cpp because it matches only when the members are
 * filled in directly, without the constructors of their classes. */
#include "game/scripts/screen_launcher.h"

/* matching device: as a plain number a half of a name conflicts with all other stores, which keeps their order. */
#define HALF(name) (*(u128 *)&(name))

extern "C" {
void Entity_construct_base(Entity *self, const char *className, s32 size, const simd::Octaword &name, s32 kind);
void Octaword_fromText(simd::Octaword *name, const char *text);
void StationCommentSlot_construct(StationCommentSlot *slot);
extern const void *const ScreenLauncherEntity_vtable[];
extern const void *const ScreenLauncherEvent_vtable[];
extern const void *const ScreenLauncherTrigger_vtable[];

void ScreenLauncherEntity_construct(ScreenLauncherEntity *self, const simd::Octaword &name, const simd::Octaword &triggerName,
                                    LauncherScreen *screen, const char *comment, const simd::Octaword &leaveTag)
{
    Entity_construct_base(self, "ScreenLauncher", sizeof(ScreenLauncherEntity), name, ENTITY_GIMMICK);
    *(const void **)self = ScreenLauncherEntity_vtable;
    *(const void **)&self->event = ScreenLauncherEvent_vtable;
    self->event.owner = self;
    self->event.screen = screen;
    self->event.opened = false;
    self->event.skipped = false;
    Octaword_fromText(&self->event.comment, comment);
    StationCommentSlot_construct(&self->event.slot);
    u128 start = triggerName.lo;
    self->triggerEntity.entity = 0;
    HALF(self->triggerName.lo) = start;
    HALF(self->triggerName.hi) = triggerName.hi;
    HALF(self->leaveTag.lo) = leaveTag.lo;
    self->started = false;
    HALF(self->leaveTag.hi) = leaveTag.hi;
    self->trigger.on = false;
    self->trigger.f08 = self->trigger.f0C = 9;
    *(const void **)&self->trigger = ScreenLauncherTrigger_vtable;
    self->trigger.value = 0;
    self->trigger.next = false;
}
}
