#include "common.h"

/* The copied settings and the four equal-sized entries are inferred from the initialization loop and calls. */
struct Settings { u128 data[19]; };
struct Entry { u128 data[7]; };
struct Name { u128 lo, hi; };
struct Listener { const char *vt; u8 pad[0x3C]; };
struct Self {
    const char *vt;
    u8 flag;
    s32 id;
    void *manager;
    Settings settings;
    Entry entries[4];
    s16 first, second;
    s32 count;
    u8 active;
};

extern "C" {
extern const char D_006B45F8[], D_006B4618[], D_007168D0[];
void func_00379864(Entry *);
void func_00378AEC(void *, Self *);
Name func_0035AB88(const char *);
void func_00378100(Listener *, const Name &);
void func_00378820(void *, Listener *);
}

extern "C" void func_005C54C4(Self *self, s32 id, const Settings *settings)
{
    self->id = id;
    self->flag = 0;
    self->vt = D_006B45F8;
    self->settings = *settings;
    func_00379864(&self->entries[0]);
    func_00379864(&self->entries[1]);
    func_00379864(&self->entries[2]);
    func_00379864(&self->entries[3]);
    self->second = self->first = -1;
    self->count = 0;
    self->active = 0;
    void *manager = ::operator new(4);
    func_00378AEC(manager, self);
    self->manager = manager;
    Listener *listener = (Listener *)::operator new(sizeof(Listener));
    func_00378100(listener, func_0035AB88(D_007168D0));
    listener->vt = D_006B4618;
    func_00378820(self->manager, listener);
}
