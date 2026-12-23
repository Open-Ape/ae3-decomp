#include "game/entity/DemoLauncherEntity.h"
#include "m2c_ee_packed.h"

static inline s32 Eq128(u128 a, u128 b)
{
    s128 mask = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: reduce the packed comparison to one flag without a scheduling gap. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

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
    return Eq128(settings.name.lo, blank.words[0]) && Eq128(settings.name.hi, blank.words[1]);
}

static inline bool named(const Settings &settings, NameWords &blank) { return !unnamed(settings, blank); }

struct SleepState { const void *vt; u8 pad[0x3C]; };
struct EntityStateMachine { void *list; };

extern "C" {
extern const char D_006DFE40[], D_006DFE50[];
extern const u8 DemoLauncherEntity_vtable[], VSleepState_vtable[], D_006ADBE8[];
void Entity_construct_base(DemoLauncherEntity *, const char *, s32, const Settings *, s32);
Name Octaword_fromText(const char *);
void EntityState_construct_base(SleepState *, const Name &);
void EntityStateMachine_change(EntityStateMachine *, SleepState *);
void func_00378AEC(EntityStateMachine *, DemoLauncherEntity *);
void func_00379864(Entry *);
Entry func_00379B9C(const Name &, s32);
void func_004DB658(void *, Settings *);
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
    self->triggerMethods = D_006ADBE8;
    self->triggerNext = false;
    self->f70 = false;
    self->settings = *settings;
    self->f3B0 = 0;
    func_00379864(&self->entry);
    self->hasName = named(*settings, blank);
    self->f444 = 0;
    self->f454 = 0;
    self->f448 = 0;
    self->f44C = 0;
    self->f450 = 0;
    func_004DB658(self->demo, &self->settings);
    if (named(*settings, blank))
        self->entry = func_00379B9C(Name(settings->name), 0);

    EntityStateMachine *manager = new EntityStateMachine;
    func_00378AEC(manager, self);
    self->states = manager;
    SleepState *listener = new SleepState;
    EntityState_construct_base(listener, Octaword_fromText(D_006DFE50));
    listener->vt = VSleepState_vtable;
    EntityStateMachine_change(self->states, listener);
    self->touched = false;
    self->toucher = 0;
    self->toucherShape = 0;
}
