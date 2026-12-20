#include "common.h"
#include "m2c_ee_packed.h"

/* The copied settings start with a name and three position coordinates. */
/* matching device: -fno-optimize-sibling-calls keeps the final call and return separate. */
struct Name { s128 lo, hi; };
struct Entry { u128 data[7]; };
struct Settings {
    Name name;
    f32 x, y, z;
    u8 pad2C[0x14];
    s128 pos;
    u128 pad50;
    s128 scale;
    u128 pad70[4];
};
struct Listener {
    const char *vt;
    u8 pad[0x3C];
    f32 timer;
    u8 pad44[12];
};
struct Model {
    const char *vt;
    u8 pad[0x2C];
    s128 pos, scale;
    u8 pad50[0x50];
    Entry entry;
    s128 size;
};
struct Self {
    const char *vt;
    u8 pad[0x5C];
    Settings settings;
    const char *vt2;
    u8 flag;
    s32 first, second;
    f32 time;
    u8 done;
    void *manager;
    Model *model;
    u8 pad130[0x10];
    Entry entry;
    f32 timer;
};
extern "C" {
extern const char D_0071C5A0[], D_006B6BD0[], D_006B6C08[], D_0071C5B8[], D_006B6C20[], D_006B4320[];
void func_0020AE70(Self *, const char *, s32, const Settings *, s32);
void func_00379864(Entry *);
void func_0037A6DC(f32 *, f32);
void func_00378AEC(void *, Self *);
void func_0035AB88(Name *, const char *);
void func_00378100(Listener *, const Name &);
void func_00378820(void *, Listener *);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_0020B498(Model *, const Name &);
void func_0020B8F0(Model *);
}

extern "C" void func_0060E6F0(Self *self, const Settings *settings)
{
    Name name;
    func_0020AE70(self, D_0071C5A0, 0x1C0, settings, 5);
    self->vt = D_006B6BD0;
    self->settings = *settings;
    /* matching device: retain the shared zero in f20 across calls. */
    register f32 zero asm("$f20") = 0.0f;
    f32 one = 1.0f;
    self->vt2 = D_006B6C08;
    self->flag = 0;
    self->second = 9;
    self->first = 9;
    self->time = zero;
    self->done = 0;
    func_00379864(&self->entry);
    func_0037A6DC(&self->timer, zero);
    void *manager = ::operator new(4);
    func_00378AEC(manager, self);
    self->manager = manager;
    Listener *listener = (Listener *)::operator new(sizeof(Listener));
    func_0035AB88(&name, D_0071C5B8);
    func_00378100(listener, name);
    listener->vt = D_006B6C20;
    func_0037A6DC(&listener->timer, zero);
    func_00378820(self->manager, listener);
    /* matching device: use the EE pack helpers for the four-word vectors. */
    self->settings.pos = m2c_ee_vec4_bits(self->settings.x, self->settings.y, self->settings.z, one);
    self->settings.scale = func_0044BD3C(50.0f, 50.0f, 50.0f, one);
    Model *model = (Model *)::operator new(sizeof(Model));
    name = self->settings.name;
    func_0020B498(model, name);
    model->vt = D_006B4320;
    func_00379864(&model->entry);
    model->pos = m2c_ee_ppacw(m2c_ee_ppacw_bits(one, zero), m2c_ee_ppacw_bits(zero, zero));
    model->scale = m2c_ee_vec4_bits(100.0f, 100.0f, 100.0f, one);
    self->model = model;
    model->size = model->scale;
    func_0020B8F0(model);
}
