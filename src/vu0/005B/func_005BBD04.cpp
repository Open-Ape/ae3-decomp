/* matching device: -mvu0-use-vf1-vf31 enables the identity matrix basis. */
#include "m2c_ee_packed.h"

/* Field roles inferred from the name lookups and copies of the seven result quadwords. */
typedef float Vec __attribute__((vector_size(16)));
struct Name {
    u128 lo, hi;
};
struct Matrix { u128 x, y, z, w; };
struct Entry { u128 pos, dir, scale; Matrix matrix; };

/* matching device: vf0 supplies the constant W unit vector. */
register Vec basis asm("vf0");

static inline void identity(Matrix &m)
{
    u128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((u128)basis));
    u128 y = m2c_ee_pcpyud(w, 0);
    u128 x = m2c_ee_prot3w(y);
    u128 z = m2c_ee_prot3w(x);
    m.y = y;
    m.x = x;
    m.z = z;
    m.w = w;
}
static inline void childIdentity(Matrix &m)
{
    u128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((u128)basis));
    u128 y = m2c_ee_pcpyud(w, 0);
    u128 x = m2c_ee_prot3w(y);
    u128 z = m2c_ee_prot3w(x);
    m.y = y;
    m.w = w;
    m.x = x;
    m.z = z;
}

struct Link { const char *vt; u8 pad[12]; Entry entry; };
struct Child {
    const char *vt;
    u8 pad[0x2C];
    u128 pos, dir;
    u8 pad50[0x3C];
    Link *link;
    u8 pad90[16];
    Entry entry;
    u128 origin;
};
struct Settings { Name first, second, third, fourth, fifth; f32 limit; u8 pad[12]; };
struct State {
    f32 value;
    u128 a, b, c;
    Matrix matrix;
    s32 count;
    u8 pad[12];
    bool enabled, active;
    f32 range, speed;
};
struct Table {
    virtual void slot0();
    virtual void slot1();
    virtual f32 *get(u128) throw();
};
struct Registry { State *(**vt)(Registry *, u128); };
struct Self {
    const char *vt;
    u8 pad[0x2C];
    u128 pos;
    u8 pad40[0x20];
    Settings settings;
    Entry base;
    void *owner;
    Entry first, second, third;
    f32 timer;
    void *items[3];
    f32 start, ratio, end;
    bool active;
    f32 time, elapsed, delay;
    Child *child;
    Link *link;
    Entry initial, from, to;
    bool ready;
    Vec origin;
    /* matching device: the word at 0x490 is a union member, so its clear waits for the key copy like the
       vector store in front of it (a plain s32 is stored before the vector). The second member is a guess. */
    union { s32 n; f32 f; } count;
};
extern "C" {
extern const char D_00715B10[], D_006B42E8[], D_006B4320[], D_006B4348[];
extern const u128 D_00715AD0, D_00715AE0;
extern const Name D_00715AF0;
void func_0020AE70(Self *, const char *, s32, const void *, s32);
void func_00379864(Entry *);
void func_0037A6DC(f32 *, f32);
void func_00441F40(Matrix *);
void func_00379B9C(Entry *, const Name &, s32);
void *func_002410F8();
void *func_00241218(void *, const Name &);
void func_00240ADC(void *, void *, Matrix *);
void func_0020B498(Child *, const Name &);
void func_0020B8F0(Child *);
Registry *func_00221644();
Table *func_0037D348() throw();
u128 func_0044BD3C(f32, f32, f32, f32);
}

extern "C" void func_005BBD04(Self *self, const Settings *settings)
{
    union { Entry entry; Matrix matrix; } work;
    Name key;
    Matrix tmp;
    Entry result;
    func_0020AE70(self, D_00715B10, 0x4A0, &settings->second, 5);
    self->vt = D_006B42E8;
    self->settings = *settings;
    func_00379864(&self->base);
    self->owner = 0;
    func_00379864(&self->first);
    func_00379864(&self->second);
    func_00379864(&self->third);
    func_0037A6DC(&self->timer, 0);
    self->items[0] = 0;
    self->items[1] = 0;
    self->items[2] = 0;
    func_0037A6DC(&self->start, 0);
    self->ratio = 0.8f;
    func_0037A6DC(&self->end, 0);
    self->active = false;
    func_0037A6DC(&self->time, 0);
    self->elapsed = 0;
    func_0037A6DC(&self->delay, 0);
    self->child = 0;
    self->link = 0;
    func_00379864(&self->initial);
    func_00379864(&self->from);
    func_00379864(&self->to);
    self->ready = false;
    key = settings->third;
    self->origin = basis;
    self->count.n = 0;
    func_00379B9C(&work.entry, key, 0);
    self->base = work.entry;
    self->pos = self->base.pos;

    Registry *registry = func_00221644();
    State *state = registry->vt[2](registry, D_00715AD0);
    state->count = 0;
    state->value = 0;
    state->a = state->b = state->c = func_0044BD3C(0, 0, 0, 1);
    func_00441F40(&tmp);
    identity(tmp);
    work.matrix = tmp;
    state->matrix = work.matrix;
    state->enabled = state->active = false;
    state->range = 0;
    state->speed = 0;
    if (func_0037D348()) {
        state->range = *func_0037D348()->get(D_00715AE0);
    }
    key = D_00715AF0;
    void *resource = func_00241218(func_002410F8(), key);
    void *item0 = ::operator new(0x14);
    func_00441F40(&work.matrix);
    childIdentity(work.matrix);
    tmp = work.matrix;
    func_00240ADC(item0, resource, &tmp);
    self->items[0] = item0;
    void *item1 = ::operator new(0x14);
    func_00441F40(&work.matrix);
    childIdentity(work.matrix);
    tmp = work.matrix;
    func_00240ADC(item1, resource, &tmp);
    self->items[1] = item1;
    void *item2 = ::operator new(0x14);
    func_00441F40(&work.matrix);
    childIdentity(work.matrix);
    tmp = work.matrix;
    func_00240ADC(item2, resource, &tmp);
    self->items[2] = item2;
    if (self->settings.limit >= 0) {
        Child *child = (Child *)::operator new(sizeof(Child));
        key = self->settings.second;
        func_0020B498(child, key);
        child->vt = D_006B4320;
        func_00379864(&child->entry);
        self->child = child;
        child->pos = self->from.pos;
        child->dir = self->to.pos;
        child->origin = self->base.pos;
        func_0020B8F0(child);
        Link *link = (Link *)::operator new(sizeof(Link));
        link->vt = D_006B4348;
        func_00379864(&link->entry);
        self->link = link;
        link->entry = self->to;
        func_00379864(&result);
        self->link->entry = result;
        self->child->link = self->link;
    }
}
