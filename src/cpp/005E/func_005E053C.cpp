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
struct Task { u8 pad[0x14]; Owner *owner; u8 pad18[0x28]; f32 timer; };
struct Event { const char *vt; u8 pad[0x3C]; f32 timer; u8 pad44[12]; };

extern "C" {
extern const char D_00718B18[], D_00718BA0[], D_00718BB0[], D_006B5378[];
void func_0037A738(f32 *, f32);
f32 func_0037A6E4(f32 *);
void func_00378974(Name *, void *);
void func_0035AB88(Name *, const char *);
void func_00378100(Event *, const Name &);
void func_0037A6DC(f32 *, f32);
void func_003781D0(Task *, void *);
void func_005E1078(void *);

void func_005E053C(Task *self)
{
    Name a, b;
    /* matching device: keep the timer increment and threshold in the same saved register. */
    register f32 one asm("$f20") = 1.0f;
    func_0037A738(&self->timer, one);
    func_00378974(&a, self->owner->manager);
    func_0035AB88(&b, D_00718B18);
    if (a.matches(b)) {
        if (func_0037A6E4(&self->timer) > one) {
            Event *event = (Event *)::operator new(sizeof(Event));
            func_0035AB88(&b, D_00718BA0);
            func_00378100(event, b);
            event->vt = D_006B5378;
            func_0037A6DC(&event->timer, 0.0f);
            func_003781D0(self, event);
        }
    } else {
        func_00378974(&b, self->owner->manager);
        func_0035AB88(&a, D_00718BB0);
        if (b.matches(a) && func_0037A6E4(&self->timer) > one) {
            void *event = ::operator new(0x60);
            func_005E1078(event);
            func_003781D0(self, event);
        }
    }
}
}
