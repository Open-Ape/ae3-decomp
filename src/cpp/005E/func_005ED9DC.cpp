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
};

/* Settings and listener fields inferred from the name tests and constructor writes. */
struct Settings {
    Name first, second, key;
    Name entries[4];
    u128 tail[11];
};
struct Listener {
    const char *vt;
    u8 pad[0x3C];
    s32 a, b;
    f32 timer;
    u8 pad4C[4];
};
struct Self {
    const char *vt;
    u8 pad[0x5C];
    Settings settings;
    void *manager;
    s32 count;

    bool matches(const Name &key) const
    {
        return equal(settings.key.lo, key.lo) && equal(settings.key.hi, key.hi);
    }

    bool empty(int i) const
    {
        return equal(settings.entries[i].lo, 0) && equal(settings.entries[i].hi, 0);
    }
};

extern "C" {
extern const char D_0071A040[], D_006B5900[], D_0071A050[], D_0071A058[], D_006B5938[];
void func_0020AE70(Self *, const char *, s32, const Name *, s32);
void func_00378AEC(void *, Self *);
void func_0035AB88(Name *, const char *);
void func_00378100(Listener *, const Name &);
void func_0037A6DC(f32 *, f32);
void func_00378820(void *, Listener *);

void func_005ED9DC(Self *self, const Settings *settings)
{
    Name key, name;
    func_0020AE70(self, D_0071A040, 0x200, &settings->second, 5);
    self->vt = D_006B5900;
    self->settings = *settings;
    void *manager = ::operator new(4);
    func_00378AEC(manager, self);
    self->manager = manager;
    func_0035AB88(&key, D_0071A050);
    if (self->matches(key)) {
        Listener *listener = (Listener *)::operator new(sizeof(Listener));
        func_0035AB88(&name, D_0071A058);
        func_00378100(listener, name);
        listener->vt = D_006B5938;
        func_0037A6DC(&listener->timer, 0.0f);
        listener->b = 0;
        listener->a = 0;
        func_00378820(self->manager, listener);
    }
    if (!self->empty(3))
        self->count = 4;
    else if (!self->empty(2))
        self->count = 3;
    else if (!self->empty(1))
        self->count = 2;
    else if (!self->empty(0))
        self->count = 1;
}
}
