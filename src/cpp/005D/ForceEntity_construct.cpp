#include "game/entity/ForceEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef simd::Octaword Name;

/* Inferred from the list sentinel and the state constructors. */
struct Link { Link *next, *prev; void *data; };
struct State { const char *vt; u8 pad[0x3C]; };
struct SnowState : State { s32 count; u8 sub[12]; };

static inline bool isKind(const ForceEntity *self, const Name &n)
{
    return sameName(self->settings.kind.lo, n.lo) && sameName(self->settings.kind.hi, n.hi);
}

extern "C" {
extern const char ForceEntity_vtable[], VWater_vtable[], VSnow_vtable[], D_00718410[], D_00718418[],
    D_00718420[], D_00718428[], D_00718430[];
void Entity_construct_base(ForceEntity *, const char *, s32, const Name *, s32);
Link *malloc_alloc_allocate(s32);
void *getMotionTable();
void *MotionTable_find(void *, const Name *);
void I3dMotionHandle_construct(void *, void *);
void ForceEntity_createSegments(ForceEntity *);
void EntityStateMachineHandle_construct(void *, ForceEntity *);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(State *, const Name &);
void EntityStateMachine_change(void *, State *);
void EntityOwnedEffectList_construct(void *);

void ForceEntity_construct(ForceEntity *self, const ForceEntitySettings *settings)
{
    /* matching device: reserve 48 bytes after the constructor temporaries to reproduce the stack frame. */
    u128 spare[3];
    Name key, name, other;
    Entity_construct_base(self, D_00718410, sizeof(ForceEntity), &settings->name, 5);
    self->segments = 0;
    self->firstShape = 100;
    self->segmentsEnd = 0;
    self->segmentsLimit = 0;
    *(const char **)self = ForceEntity_vtable;
    Link *head = malloc_alloc_allocate(sizeof(Link));
    head->prev = head;
    *(Link **)&self->touched = head;
    /* matching device: form the copy limit only after publishing the list head. */
    __asm__("" : "+r"(settings) : "m"(*(Link **)&self->touched));
    /* matching device: let the copy limit issue before the sentinel links to itself. */
    __asm__("sw %1,%0" : "=m"(head->next) : "r"(head));
    self->settings = *settings;
    self->flakes = 0;
    self->flakesEnd = 0;
    self->flakesLimit = 0;
    self->frames = 0;
    self->motion = MotionTable_find(getMotionTable(), &self->settings.path);
    void *handle = ::operator new(4);
    I3dMotionHandle_construct(handle, self->motion);
    self->path = (void **)handle;
    ForceEntity_createSegments(self);
    void *manager = ::operator new(4);
    EntityStateMachineHandle_construct(manager, self);
    self->states = manager;
    Octaword_fromText(&key, D_00718418);
    if (isKind(self, key)) {
        State *state = (State *)::operator new(sizeof(State));
        Octaword_fromText(&name, D_00718420);
        EntityState_construct_base(state, name);
        state->vt = VWater_vtable;
        EntityStateMachine_change(self->states, state);
    } else {
        Octaword_fromText(&name, D_00718428);
        if (isKind(self, name)) {
            SnowState *state = (SnowState *)::operator new(sizeof(SnowState));
            Octaword_fromText(&other, D_00718430);
            EntityState_construct_base(state, other);
            state->vt = VSnow_vtable;
            EntityOwnedEffectList_construct(state->sub);
            state->count = 0;
            EntityStateMachine_change(self->states, state);
        }
    }
}
}
