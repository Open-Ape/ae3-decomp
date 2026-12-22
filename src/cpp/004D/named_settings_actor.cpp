#include "common.h"
#include "m2c_ee_packed.h"

static inline s32 Eq128(u128 a, u128 b)
{
    s128 mask = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: reduce the packed comparison to one flag without a scheduling gap. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

/* Layouts and field roles are inferred from the constructor and the callees. */
struct Name {
    u128 words[2];
    void clear() { words[0] = 0; words[1] = 0; }
};

struct Entry { s128 a, b, c, d, e, f, g; };

/* matching device: 64-bit members give the doubleword structure copy. */
struct Settings {
    u64 kind[4];
    Name name;
    u64 values[94];

    bool unnamed(Name &blank) const
    {
        blank.clear();
        return Eq128(name.words[0], blank.words[0]) && Eq128(name.words[1], blank.words[1]);
    }
    bool named(Name &blank) const { return !unnamed(blank); }
};

struct Listener { const void *vt; u8 pad[0x3C]; };
struct Manager { void *list; };

struct Self {
    const void *vt;
    u8 pad4[0x58 - 0x4];
    const void *switchVt;
    bool active;
    s32 on, off, ticks;
    bool running, enabled;
    u8 pad6E[2];
    bool ready;
    u8 pad71[0x80 - 0x71];
    Settings settings;
    s32 state;
    Entry entry;
    bool done;
    Manager *manager;
    s32 index, count;
    bool hasName;
    s32 value, x, y, z, time;
    u8 pad458[0x460 - 0x458];
    u8 body[0x8B0 - 0x460];
};

extern "C" {
extern const char D_006DFE40[], D_006DFE50[];
extern const u8 D_006ADB78[], D_006ADBB0[], D_006ADBE8[];
void func_0020AE70(Self *, const char *, s32, const Settings *, s32);
Name func_0035AB88(const char *);
void func_00378100(Listener *, const Name &);
void func_00378820(Manager *, Listener *);
void func_00378AEC(Manager *, Self *);
void func_00379864(Entry *);
Entry func_00379B9C(const Name &, s32);
void func_004DB658(void *, Settings *);
}

extern "C" void func_004DAB4C(Self *self, const Settings *settings)
{
    /* matching device: both name tests clear and use the same local. */
    Name blank;
    func_0020AE70(self, D_006DFE40, sizeof(Self), settings, 1);
    self->vt = D_006ADB78;
    self->active = false;
    self->ticks = 0;
    self->on = self->off = 9;
    self->switchVt = D_006ADBE8;
    self->running = false;
    self->ready = false;
    self->settings = *settings;
    self->state = 0;
    func_00379864(&self->entry);
    self->hasName = settings->named(blank);
    self->value = 0;
    self->time = 0;
    self->x = 0;
    self->y = 0;
    self->z = 0;
    func_004DB658(self->body, &self->settings);
    if (settings->named(blank))
        self->entry = func_00379B9C(Name(settings->name), 0);

    Manager *manager = new Manager;
    func_00378AEC(manager, self);
    self->manager = manager;
    Listener *listener = new Listener;
    func_00378100(listener, func_0035AB88(D_006DFE50));
    listener->vt = D_006ADBB0;
    func_00378820(self->manager, listener);
    self->done = false;
    self->index = 0;
    self->count = 0;
}
