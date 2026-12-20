#include "common.h"

/* matching device: -fno-optimize-sibling-calls keeps the final call and return separate. */
struct Name { u128 lo, hi; };
struct Entry { u128 data[7]; };
struct Settings {
    Name first, second, third, fourth;
    u128 tail;
};

struct Listener {
    const char *vt;
    u8 pad[0x3C];
    f32 timer;
    u8 pad44[12];
};

/* Field roles inferred from the name lookups and timer initialization. */
struct Self {
    const char *vt;
    u8 pad[0x5C];
    Settings settings;
    Entry first, second;
    u8 active;
    f32 timer;
    s32 count;
    u8 done;
    void *manager;
};

extern "C" {
extern const char D_00719428[], D_006B5718[], D_00719438[], D_006B5750[];
void func_0020AE70(Self *, const char *, s32, const void *, s32);
void func_00379864(Entry *);
void func_0037A6DC(f32 *, f32);
void func_00379B9C(Entry *, const Name &, s32);
void func_00378AEC(void *, Self *);
void func_0035AB88(Name *, const char *);
void func_00378100(Listener *, const Name &);
void func_00378820(void *, Listener *);
}

extern "C" void func_005E6B48(Self *self, const Settings *settings)
{
    Entry result;
    Name name;
    func_0020AE70(self, D_00719428, 0x1F0, &settings->second, 5);
    self->vt = D_006B5718;
    self->settings = *settings;
    /* matching device: retain the shared zero in f20 across calls. */
    register f32 zero asm("$f20") = 0.0f;
    func_00379864(&self->first);
    func_00379864(&self->second);
    self->active = 0;
    func_0037A6DC(&self->timer, zero);
    self->count = 0;
    self->done = 0;
    name = self->settings.third;
    func_00379B9C(&result, name, 0);
    self->first = result;
    name = self->settings.fourth;
    func_00379B9C(&result, name, 0);
    self->second = result;
    void *manager = ::operator new(4);
    func_00378AEC(manager, self);
    self->manager = manager;
    Listener *listener = (Listener *)::operator new(sizeof(Listener));
    func_0035AB88(&name, D_00719438);
    func_00378100(listener, name);
    listener->vt = D_006B5750;
    func_0037A6DC(&listener->timer, zero);
    func_00378820(self->manager, listener);
}
