#include "common.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"

struct Name {
    u128 lo, hi;
    s32 matches(const Name &n) const {
        return sameName(lo, n.lo) && sameName(hi, n.hi);
    }
};

/* The owner supplies the active name. Each branch installs a different event. */
struct Owner { u8 pad[0x190]; void *manager; };
struct HugeSpecter_IdleState { u8 pad[0x14]; Owner *owner; u8 pad18[0x28]; f32 timer; };
struct EntityState { const char *vt; u8 pad[0x3C]; f32 timer; u8 pad44[12]; };

extern "C" {
extern const char D_00718B18[], D_00718BA0[], D_00718BB0[], MovingDirState_vtable[];
void Timer_advance(f32 *, f32);
f32 Timer_get(f32 *);
void EntityStateMachine_getStateName(Name *, void *);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(EntityState *, const Name &);
void Timer_set(f32 *, f32);
void EntityState_changeTo(HugeSpecter_IdleState *, void *);
void LaserState_construct(void *);

/* After one second starts the turn to the player during the state GDownChop, or the shooting during the state GUpLaser. */
void HugeSpecter_IdleState_onUpdate(HugeSpecter_IdleState *self)
{
    Name a, b;
    /* matching device: keep the timer increment and threshold in the same saved register. */
    register f32 one asm("$f20") = 1.0f;
    Timer_advance(&self->timer, one);
    EntityStateMachine_getStateName(&a, self->owner->manager);
    Octaword_fromText(&b, D_00718B18);
    if (a.matches(b)) {
        if (Timer_get(&self->timer) > one) {
            EntityState *event = (EntityState *)::operator new(sizeof(EntityState));
            Octaword_fromText(&b, D_00718BA0);
            EntityState_construct_base(event, b);
            event->vt = MovingDirState_vtable;
            Timer_set(&event->timer, 0.0f);
            EntityState_changeTo(self, event);
        }
    } else {
        EntityStateMachine_getStateName(&b, self->owner->manager);
        Octaword_fromText(&a, D_00718BB0);
        if (b.matches(a) && Timer_get(&self->timer) > one) {
            void *event = ::operator new(0x60);
            LaserState_construct(event);
            EntityState_changeTo(self, event);
        }
    }
}
}
