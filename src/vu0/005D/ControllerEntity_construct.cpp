/* Constructor of a switch-like object with an optional state machine and a listener.
 * Built with -mvu0-use-vf1-vf31 like its neighbours. */
#include "game/entity/ControllerEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

/* A 32-byte packed name, compared one quadword at a time. */
struct Name { s128 q[2]; };
/* matching device: the vector members order the zero stores behind the first comparison. */
struct EmptyName {
    m2c_ee_v4si q[2];
    EmptyName() { q[0] = (m2c_ee_v4si)(s128)0; q[1] = (m2c_ee_v4si)(s128)0; }
};

static inline bool SameSplit(s128 a, s128 b)
{
    u64 packed = equalWords(a, b);
    s64 mask;
    s32 r;
    /* matching device: separate steps let the stores move between them. */
    __asm__("nor %0,$0,%1" : "=r"(mask) : "r"(packed));
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(mask));
    return r;
}

/* Layouts inferred from the parameter copy, the allocation sizes and the callees. Names are guesses. */
struct ControllerEntityListener { void (**vt)(ControllerEntityListener *, void *); u8 pad4[0xC]; u8 data[1]; };
struct Machine { void *current; };
struct NoneState { const void *vt; u8 pad4[0x3C]; };
struct Effect { u8 data[0xF0]; };

static inline bool hasNoState(const ControllerEntity *self, const EmptyName &k)
{
    return SameSplit(self->settings.state.lo, (s128)k.q[0]) && sameName(self->settings.state.hi, (s128)k.q[1]);
}
static inline bool isState(const ControllerEntity *self, const Name &k)
{
    return sameName(self->settings.state.lo, k.q[0]) && sameName(self->settings.state.hi, k.q[1]);
}

extern "C" {
extern const char D_00717590[], D_007175A0[], ControllerEntity_vtable[], ControllerTrigger_vtable[], Controller_State_none_vtable[];
void Entity_construct_base(ControllerEntity *, const char *, u32, const Name *, s32);
void MessagePipe_construct(void *);
void ValueInterface_constructX(Effect *, f32);
void EntityStateMachineHandle_construct(Machine *, ControllerEntity *);
Name Octaword_fromText(const char *) throw();
void EntityState_construct_base(NoneState *, const Name &);
void EntityStateMachine_change(Machine *, NoneState *);
void ControllerEntity_construct(ControllerEntity *self, const ControllerEntitySettings *p);
}

void ControllerEntity_construct(ControllerEntity *self, const ControllerEntitySettings *p)
{
    Entity_construct_base(self, D_00717590, sizeof(ControllerEntity), (const Name *)&p->name, 5);
    /* matching device: one variable keeps the zero in a saved register for both uses. */
    f32 zero = 0.0f;
    *(const void **)self = ControllerEntity_vtable;
    self->trigger.on = 0;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    self->trigger.value = zero;
    self->trigger.next = 0;
    self->trigger.vtable = (const TriggerPartMethods *)ControllerTrigger_vtable;
    self->settings = *p;
    self->listener = p->listener;
    MessagePipe_construct(self->messages);
    ValueInterface_constructX((Effect *)self->value, zero);
    self->owner = self;

    Machine *machine = (Machine *)::operator new(sizeof(Machine));
    EntityStateMachineHandle_construct(machine, self);
    self->states = (EntityStateMachine *)machine;
    if (hasNoState(self, EmptyName()) || isState(self, Octaword_fromText(D_007175A0))) {
        NoneState *state = (NoneState *)::operator new(sizeof(NoneState));
        EntityState_construct_base(state, Octaword_fromText(D_007175A0));
        state->vt = Controller_State_none_vtable;
        EntityStateMachine_change((Machine *)self->states, state);
    }
    ControllerEntityListener *listener = self->listener;
    if (listener)
        listener->vt[0](listener, listener->data);
}
