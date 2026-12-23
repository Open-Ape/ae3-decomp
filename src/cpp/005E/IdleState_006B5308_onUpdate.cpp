#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: collapse the four EE word comparisons into one flag. */
static inline s32 equal(u128 a, u128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(packed));
    return result;
}

struct Name {
    u128 lo, hi;
    s32 matches(const Name &n) const {
        return equal(lo, n.lo) && equal(hi, n.hi);
    }
};

/* The owner supplies the active name. Each branch installs a different event. */
struct Owner { u8 pad[0x190]; void *manager; };
struct IdleState_006B5308 { u8 pad[0x14]; Owner *owner; u8 pad18[0x28]; f32 timer; };
struct EntityState { const char *vt; u8 pad[0x3C]; f32 timer; u8 pad44[12]; };

extern "C" {
extern const char D_00718B18[], D_00718BA0[], D_00718BB0[], MovingDirState_vtable[];
void Timer_advance(f32 *, f32);
f32 Timer_get(f32 *);
void func_00378974(Name *, void *);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(EntityState *, const Name &);
void Timer_set(f32 *, f32);
void func_003781D0(IdleState_006B5308 *, void *);
void LaserState_construct(void *);

void IdleState_006B5308_onUpdate(IdleState_006B5308 *self)
{
    Name a, b;
    /* matching device: keep the timer increment and threshold in the same saved register. */
    register f32 one asm("$f20") = 1.0f;
    Timer_advance(&self->timer, one);
    func_00378974(&a, self->owner->manager);
    Octaword_fromText(&b, D_00718B18);
    if (a.matches(b)) {
        if (Timer_get(&self->timer) > one) {
            EntityState *event = (EntityState *)::operator new(sizeof(EntityState));
            Octaword_fromText(&b, D_00718BA0);
            EntityState_construct_base(event, b);
            event->vt = MovingDirState_vtable;
            Timer_set(&event->timer, 0.0f);
            func_003781D0(self, event);
        }
    } else {
        func_00378974(&b, self->owner->manager);
        Octaword_fromText(&a, D_00718BB0);
        if (b.matches(a) && Timer_get(&self->timer) > one) {
            void *event = ::operator new(0x60);
            LaserState_construct(event);
            func_003781D0(self, event);
        }
    }
}
}
