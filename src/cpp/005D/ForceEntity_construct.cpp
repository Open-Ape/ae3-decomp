#include "game/entity/ForceEntity.h"
#include "m2c_ee_packed.h"

/* matching device: collapse the four EE word comparisons into one flag. */
static inline s32 equal(u128 a, u128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(packed));
    return result;
}

typedef simd::Octaword Name;

/* Inferred from the list sentinel and the state constructors. */
struct Link { Link *next, *prev; void *data; };
struct State { const char *vt; u8 pad[0x3C]; };
struct SnowState : State { s32 count; u8 sub[12]; };

static inline bool isKind(const ForceEntity *self, const Name &n)
{
    return equal(self->settings.kind.lo, n.lo) && equal(self->settings.kind.hi, n.hi);
}

extern "C" {
extern const char ForceEntity_vtable[], VWater_vtable[], VSnow_vtable[], D_00718410[], D_00718418[],
    D_00718420[], D_00718428[], D_00718430[];
void Entity_construct_base(ForceEntity *, const char *, s32, const Name *, s32);
Link *func_0044E420(s32);
void *func_0025F0CC();
void *func_0025F14C(void *, const Name *);
void func_0025F5DC(void *, void *);
void func_005DB57C(ForceEntity *);
void func_00378AEC(void *, ForceEntity *);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(State *, const Name &);
void EntityStateMachine_change(void *, State *);
void func_00378C50(void *);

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
    Link *head = func_0044E420(sizeof(Link));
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
    self->motion = func_0025F14C(func_0025F0CC(), &self->settings.path);
    void *handle = ::operator new(4);
    func_0025F5DC(handle, self->motion);
    self->path = (void **)handle;
    func_005DB57C(self);
    void *manager = ::operator new(4);
    func_00378AEC(manager, self);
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
            func_00378C50(state->sub);
            state->count = 0;
            EntityStateMachine_change(self->states, state);
        }
    }
}
}
