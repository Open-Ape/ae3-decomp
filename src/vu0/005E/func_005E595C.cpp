/* matching device: -mvu0-use-vf1-vf31 for the initial position. */
#include "m2c_ee_packed.h"

/* Layout inferred from the settings copy and the record lookup. */
struct Name { u128 lo, hi; };
struct Entry {
    u128 a, b, c, d, e, f, g;
};
struct Settings {
    Name first, second, third, fourth;
    u128 tail;
};

typedef float Vec __attribute__((vector_size(16)));
/* matching device: load the unit position from the VU constant register. */
register Vec basis asm("vf0");

struct Record {
    u8 pad[0x20];
    u128 first, second, third;
};
struct Self {
    const char *vt;
    u8 pad[0x5C];
    Settings settings;
    u128 first, second, third;
    f32 timer;
    s32 count;
    u8 active;
    s32 id;
    Vec pos;
    u8 pad140[0x20];
    Entry entry;
    u8 sub[8];
    bool valid, a, b, c;
};
extern "C" {
extern const char D_00719330[], D_006B56B8[];
extern void *D_00649D60;
/* The lookup passes the key in a1 and returns a record pointer in v0. */
Record *func_0027240C(void *, const Name *);
void func_0037D5C0(void *);
void func_0020AE70(Self *, const char *, s32, const void *, s32);
void func_00379864(Entry *);
void func_0037A6DC(f32 *, f32);
void func_00379B9C(Entry *, const Name &, s32);
}

static inline s32 Zero(u128 n)
{
    s128 mask = m2c_ee_ppach(0, m2c_ee_pceqw(n, 0));
    s32 result;
    /* matching device: reduce the packed equality mask to a boolean. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

static inline bool Empty(Self *self)
{
    return Zero(self->settings.fourth.lo) && Zero(self->settings.fourth.hi);
}

extern "C" void func_005E595C(Self *self, const Settings *settings)
{
    Entry result;
    Name name;
    f32 time;
    func_0020AE70(self, D_00719330, 0x1E0, settings, 5);
    self->vt = D_006B56B8;
    self->settings = *settings;
    func_0037A6DC(&self->timer, 0.0f);
    self->count = 0;
    self->active = 0;
    self->id = 0;
    self->pos = basis;
    func_00379864(&self->entry);
    func_0037D5C0(self->sub);
    self->valid = false;
    self->a = false;
    self->b = false;
    self->c = true;
    Record *r = func_0027240C(D_00649D60, &self->settings.second);
    if (r) {
        u128 first = r->first;
        u128 second = r->second;
        /* matching device: publish the first vector before setting the validity byte. */
        *(volatile u128 *)&self->first = first;
        *(volatile bool *)&self->valid = true;
        /* matching device: read the third vector after setting the validity byte. */
        __asm__("" : "+r"(r) : "m"(self->valid));
        u128 third = r->third;
        self->second = second;
        self->third = third;
    } else {
        self->valid = false;
    }
    func_0037A6DC(&time, 100.0f);
    /* matching device: schedule the timer write independently of the packed comparison. */
    __asm__("swc1 %1,%0" : "=m"(self->timer) : "f"(time));
    if (!Empty(self)) {
        name = self->settings.fourth;
        func_00379B9C(&result, name, 1);
        self->entry = result;
    }
}
