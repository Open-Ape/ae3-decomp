/* matching device: -mvu0-use-vf1-vf31 for the vector subtraction. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layout inferred from the sector list, angle bounds and distance test. */
struct Name { u128 a, b; };
struct Actor;
struct Sector {
    Actor *owner;
    f32 start, end;
};
struct Marker {
    u8 pad[0x30];
    s128 color, position;
};
struct Actor {
    u8 pad[0x30];
    Vec position;
    u8 gap40[0x40];
    Name name;
    u8 gapA0[0x20];
    f32 radius;
    u8 gapC4[0x19C];
    f32 fadeOut, fadeIn;
    u8 gap268[0x80];
    Marker *marker;
    u8 gap2EC[0x14];
    s128 color;
    u8 gap310[0x14];
    Sector **first, **last;
};

extern "C" {
u128 func_0037A948();
f32 func_0044C3B8(Vec);
f32 func_0044C39C(Vec);
f32 func_00383384(f32, f32);
s128 func_006123D8(Sector *);
}

static inline Vec setY(Vec input, f32 y)
{
    s128 v = (s128)input;
    s128 hi = m2c_ee_pcpyud(v, v);
    s128 lo;
    /* matching device: insert Y into the low pair while preserving X. */
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "0"(v));
    return (Vec)m2c_ee_pcpyld(hi, lo);
}

static inline Vec delta(Actor *a)
{
    Vec target = setY((Vec)func_0037A948(), 8.0f);
    return __builtin_mips5900_vsub(15, target, a->position, target);
}

static inline bool contains(Sector *s, Actor *a)
{
    Vec d = delta(a);
    f32 z = func_0044C3B8(d);
    f32 angle = func_00383384(func_0044C39C(d), z) * 57.29577637f;
    return s->start < angle && angle < s->end;
}

struct Task {
    u8 pad[0x14];
    Actor *actor;
    u8 gap18[0x28];
    f32 timer;
    s32 index;
    bool flag;
};
struct Event {
    void *table;
    u8 pad[0x3C];
    f32 timer;
    u8 gap44[0xC];
};

extern "C" {
extern char D_0071C990[], D_0071C9C8[], D_0071CA50[], D_006B6E30[];
f32 func_004748AC(Vec, Vec);
s32 func_003216BC();
struct Item;
Item *func_0020BC3C(Item *, s32, f32);
void func_0020BD78(const Name *, s32, f32);
Name func_0035AB88(const char *);
void func_00378100(Event *, Name);
void func_003781D0(void *, void *);
void func_0037A6DC(f32 *, f32);
void func_0037A738(f32 *, f32);
f32 func_0037A6E4(f32 *);
void func_0037C384(s32);
f32 func_0037B960(const char *, f32);
}

static inline bool inRange(Actor *a)
{
    Vec d = delta(a);
    return __builtin_sqrtf(func_004748AC(d, d)) < a->radius;
}

extern "C" void func_0061263C(Task *self)
{
    func_0037A738(&self->timer, 1.0f);
    s32 index = 0;
    Sector **it = self->actor->first;
    Actor *owner;
    Sector *s;
    /* matching device: enter the loop at the end test to keep the sector body out of line. */
    goto scan;
    do {
        s = *it;
        if (contains(s, owner)) {
            self->actor->marker->position = func_006123D8(s);
            /* matching device: finish writing the marker before reloading its owner. */
            __asm__ volatile("" ::: "memory");
            self->actor->marker->color = self->actor->color;
            break;
        }
        ++index;
        ++it;
scan:
        owner = self->actor;
    } while (it != owner->last);

    Actor *a = self->actor;
    if (it == a->last)
        index = -1;
    if (index != self->index) {
        if (index == -1) {
            func_0020BD78(&a->name, 0, a->fadeOut);
        } else if (self->flag) {
            func_0037C384((s32)a);
            const Name &key = func_0035AB88(D_0071C9C8);
            func_0020BD78(&key, 0, func_0037B960(D_0071CA50, 0.0f));
        } else {
            const Name &key = func_0035AB88(D_0071C9C8);
            func_0020BD78(&key, 0, a->fadeIn);
        }
    }
    self->index = index;
    if (func_0037A6E4(&self->timer) > 0.1f && !inRange(self->actor)) {
        Actor *actor = self->actor;
        /* matching device: the caller also clears the second integer argument. */
        func_0020BC3C((Item *)func_003216BC(), 0, actor->fadeOut);
        Event *e = (Event *)operator new(sizeof(Event));
        func_00378100(e, func_0035AB88(D_0071C990));
        e->table = D_006B6E30;
        func_0037A6DC(&e->timer, 0.0f);
        func_003781D0(self, e);
    }
}
