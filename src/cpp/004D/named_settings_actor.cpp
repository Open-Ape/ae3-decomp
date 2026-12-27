#include "game/entity/DemoLauncherEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef simd::Octaword Name;
typedef DemoLauncherEntry Entry;
typedef DemoLauncherSettings Settings;

/* A name as an array, for the comparison. */
struct NameWords {
    u128 words[2];
    void clear() { words[0] = 0; words[1] = 0; }
};

static inline bool unnamed(const Settings &settings, NameWords &blank)
{
    blank.clear();
    return sameNameAsm2(settings.name.lo, blank.words[0]) && sameNameAsm2(settings.name.hi, blank.words[1]);
}

static inline bool named(const Settings &settings, NameWords &blank) { return !unnamed(settings, blank); }

struct SleepState { const void *vt; u8 pad[0x3C]; };
struct EntityStateMachine { void *list; };

extern "C" {
extern const char D_006DFE40[], D_006DFE50[];
extern const u8 DemoLauncherEntity_vtable[], VSleepState_vtable[], DemoLauncherTrigger_vtable[];
void Entity_construct_base(DemoLauncherEntity *, const char *, s32, const Settings *, s32);
Name Octaword_fromText(const char *);
void EntityState_construct_base(SleepState *, const Name &);
void EntityStateMachine_change(EntityStateMachine *, SleepState *);
void EntityStateMachineHandle_construct(EntityStateMachine *, DemoLauncherEntity *);
void EntityTransform_construct(Entry *);
Entry EntityTransform_constructFromName(const Name &, s32);
void DemoLauncherEvent_construct(void *, Settings *);
}

extern "C" void DemoLauncherEntity_construct(DemoLauncherEntity *self, const Settings *settings)
{
    /* matching device: both name tests clear and use the same local. */
    NameWords blank;
    Entity_construct_base(self, D_006DFE40, sizeof(DemoLauncherEntity), settings, 1);
    *(const void **)self = DemoLauncherEntity_vtable;
    self->triggered = false;
    self->triggerTicks = 0;
    self->triggerOn = self->triggerOff = 9;
    self->triggerMethods = DemoLauncherTrigger_vtable;
    self->triggerNext = false;
    self->f70 = false;
    self->settings = *settings;
    self->f3B0 = 0;
    EntityTransform_construct(&self->entry);
    self->hasName = named(*settings, blank);
    self->f444 = 0;
    self->f454 = 0;
    self->f448 = 0;
    self->f44C = 0;
    self->f450 = 0;
    DemoLauncherEvent_construct(self->demo, &self->settings);
    if (named(*settings, blank))
        self->entry = EntityTransform_constructFromName(Name(settings->name), 0);

    EntityStateMachine *manager = new EntityStateMachine;
    EntityStateMachineHandle_construct(manager, self);
    self->states = manager;
    SleepState *listener = new SleepState;
    EntityState_construct_base(listener, Octaword_fromText(D_006DFE50));
    listener->vt = VSleepState_vtable;
    EntityStateMachine_change(self->states, listener);
    self->touched = false;
    self->toucher = 0;
    self->toucherShape = 0;
}
