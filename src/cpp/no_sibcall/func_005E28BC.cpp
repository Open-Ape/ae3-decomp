#include "common.h"

/* matching device: -fno-optimize-sibling-calls preserves the return after attaching the model. */
/* The two settings names used below sit at offsets 0x40 and 0x60 in the copied block. */
struct Name { u128 lo, hi; };
struct Entry { u128 a, b, c, d, e, f, g; };
struct Settings {
    Name first, second, third, fourth;
    u128 tail[3];
};
struct Listener {
    const char *vt;
    u8 pad[0x3C];
    f32 timer;
    bool active;
    f32 second;
    u8 pad4C[4];
};
struct Self {
    const char *vt;
    u8 pad[0x5C];
    Settings settings;
    void *manager;
    Entry entry;
    f32 zero, timer;
    bool active;
    f32 delay;
    void *model;
    f32 speed;
    u8 sub[8];
    f32 duration;
    bool done;
    const char *vt2;
    bool flag;
    s32 first, second;
    f32 time;
    bool running;
};
extern "C" {
extern const char D_00718F30[], D_006B5490[], D_006B54C8[], D_00718F38[], D_006B54E0[];
extern const Name D_00718F10;
void func_0020AE70(Self *, const char *, s32, const void *, s32);
void func_00379864(Entry *);
void func_0037A6DC(f32 *, f32);
void func_0037D5C0(void *);
void func_00379B9C(Entry *, const Name &, s32);
void func_00378AEC(void *, Self *);
void func_0035AB88(Name *, const char *);
void func_00378100(Listener *, const Name &);
void func_00378820(void *, Listener *);
void *func_0037A1CC(Entry *);
void *func_00281870();
void *func_0028197C(void *, const Name &);
void *func_0027F8CC(void *, const Name *, void *, s32);
void func_00267F8C(void *, void *);
}

extern "C" void func_005E28BC(Self *self, const Settings *settings)
{
    Entry result;
    /* matching device: preserve the spare name slot between the result and argument. */
    Name scratch;
    Name name;
    func_0020AE70(self, D_00718F30, 0x1D0, &settings->second, 5);
    self->vt = D_006B5490;
    self->settings = *settings;
    /* matching device: keep the entry address in s2 through the model setup. */
    register Entry *entry asm("s2") = &self->entry;
    func_00379864(entry);
    self->zero = 0.0f;
    f32 zero = self->zero;
    func_0037A6DC(&self->timer, zero);
    self->active = 0;
    func_0037A6DC(&self->delay, zero);
    func_0037D5C0(self->sub);
    func_0037A6DC(&self->duration, zero);
    self->vt2 = D_006B54C8;
    self->done = 0;
    self->flag = 0;
    self->second = 9;
    self->first = 9;
    self->time = zero;
    self->running = 0;
    name = self->settings.third;
    func_00379B9C(&result, name, 1);
    *entry = result;
    self->zero = zero;
    self->timer = zero;
    self->delay = zero;
    self->speed = zero;
    self->active = 0;
    void *manager = ::operator new(4);
    func_00378AEC(manager, self);
    self->manager = manager;
    Listener *listener = (Listener *)::operator new(sizeof(Listener));
    func_0035AB88(&name, D_00718F38);
    func_00378100(listener, name);
    listener->vt = D_006B54E0;
    func_0037A6DC(&listener->timer, zero);
    func_0037A6DC(&listener->second, zero);
    listener->active = 0;
    func_00378820(self->manager, listener);
    void *resource = func_0037A1CC(entry);
    void *context = func_00281870();
    name = D_00718F10;
    self->model = func_0027F8CC(func_0028197C(context, name), &self->settings.fourth, resource, 0);
    func_00267F8C(self->model, func_0037A1CC(entry));
}
