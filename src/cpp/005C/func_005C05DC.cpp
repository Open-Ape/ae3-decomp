#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: reduce four equal lanes to a single flag. */
static inline s32 equal(s128 a, s128 b)
{
    s128 halves = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~(u64)halves));
    return result;
}

/* Layouts inferred from the hit history, source tests and event queue. */
struct Name {
    s128 lo, hi;
    bool operator==(const Name &rhs) const { return equal(lo, rhs.lo) && equal(hi, rhs.hi); }
};
struct Source { u8 pad[0x10]; Name name; };
struct Hit {
    s128 direction, position;
    f32 amount;
    u8 pad24[12];
    s128 kind, id;
};
struct History { Hit entries[8]; s32 next; };
struct Actor {
    u8 pad[0x10];
    Name name;
    u8 pad30[0x334];
    f32 timer;
    u8 pad368[0x78];
    bool filter;
    u8 pad3E1[0x4F];
    f32 value;
    u8 pad434[0x4D];
    bool active;
    u8 pad482[0x18E];
    s32 state;
    u8 pad614[0x70];
    u8 action[0x7C];
    void *table;
    u8 pad704[4];
    u8 queue[0x28];
    History history;
    u8 pad9C0[0x20];
    void *object;
    u8 pad9E4[0x4C];
    u8 effect[0x40];
    bool other;
};

extern "C" {
extern Name D_00716070, D_00716090, D_007160B0, D_007160D0;
extern const char D_007160F0[], D_007160F8[], D_00716100[], D_00716108[];
extern const char D_00716130[], D_00716140[], D_00716158[];
s32 func_0044BE58(History *, Hit *);
void func_0037C384(Actor *);
Name func_0037BDC8(const char *, const char *);
s32 func_002BFE18(Source *);
Name *func_003A5AB8();
s32 func_00208CE8(void *, Hit *);
void *func_001E11E8(const char *);
void *func_003704E8(void *);
void func_001E0D74(void *, const char *, ...);
void func_0038417C(void *);
void func_00383BEC(void *);
Source *func_00221644();
void func_0037D820(void *, const Name &);
void *_Znwj(u32);
void func_00373C18(void *, Source *, s32, Hit *, f32);
void func_005C1AFC(void *, void **);
s32 func_002460BC();
void func_002464B0(void *, s32, f32, f32);
s32 func_0037BBAC(const char *);
}

static inline bool matches(Source *source, Name *pattern)
{
    return equal(source->name.lo, pattern->lo) && equal(source->name.hi, pattern->hi);
}

static inline void *logger()
{
    return func_003704E8(func_001E11E8(D_00716100));
}

extern "C" s32 func_005C05DC(Actor *self, Source *source, s32 type, Hit *hit)
{
    History *ring = &self->history;
    if (!func_0044BE58(ring, hit))
        return 0;
    s32 index = self->history.next;
    s32 slot = ring->next;
    self->history.next = index == 7 ? 0 : index + 1;
    ring->entries[slot] = *hit;

    func_0037C384(self);
    Name key = func_0037BDC8(D_007160F0, D_007160F8);
    Name first;
    first = D_00716070;
    Name temp;
    if (key == first) {
        if (!func_002BFE18(source))
            return 0;
    } else {
        temp = D_00716090;
        if (key == temp && source != func_00221644())
            return 0;
    }

    s32 accept = true;
    if (self->filter && !matches(source, func_003A5AB8())) {
        temp = D_007160B0;
        accept = equal(source->name.lo, temp.lo) && equal(source->name.hi, temp.hi);
    }
    func_00208CE8(self->table, hit);
    f32 amount = hit->amount;
    func_001E0D74(logger(), D_00716108, &self->name, self->value, amount);
    if (accept) {
        if (self->object) {
            func_0038417C(self->object);
            func_00383BEC(self->object);
        }
        self->state = 0;
        self->active = true;
        if (source != func_00221644())
            self->other = true;
        func_001E0D74(logger(), D_00716130, &self->name);
        temp = D_007160D0;
        func_0037D820(self->action, temp);
        void *created = _Znwj(4);
        func_00373C18(created, source, type, hit, amount);
        void *item = created;
        func_005C1AFC(self->queue, &item);
        if (self->timer >= 0.0f)
            func_002464B0(self->effect, func_002460BC(), 0.1f, 1.25f);
        func_0037C384(self);
        return !func_0037BBAC(D_00716140);
    } else {
        self->state = 0;
        func_001E0D74(logger(), D_00716158, &self->name);
        return 0;
    }
}
