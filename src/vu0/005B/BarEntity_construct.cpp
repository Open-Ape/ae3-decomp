/* matching device: -mvu0-use-vf1-vf31 enables the identity matrix basis. */
#include "game/entity/BarEntity.h"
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
struct State {
    f32 value;
    u128 a, b, c;
    Matrix matrix;
    s32 count;
    u8 pad[12];
    bool enabled, active;
    f32 range, speed;
};
/* matching device: the word at 0x490 is a union member, so its clear waits for the key copy like the
   vector store in front of it (a plain s32 is stored before the vector). The second member is a guess. */
union Count {
    s32 n;
    f32 f;
};

extern "C" {
extern const char D_00715B10[], BarEntity_vtable[], D_006B4320[], D_006B4348[];
extern const u128 D_00715AD0, D_00715AE0;
extern const Name D_00715AF0;
void Entity_construct_base(BarEntity *, const char *, s32, const void *, s32);
void func_00379864(Entry *);
void Timer_set(f32 *, f32);
void func_00441F40(Matrix *);
void func_00379B9C(Entry *, const Name &, s32);
void *func_002410F8();
void *func_00241218(void *, const Name &);
void func_00240ADC(void *, void *, Matrix *);
void func_0020B498(Child *, const Name &);
void func_0020B8F0(Child *);
Entity *getPlayer();
Entity *func_0037D348() throw();
u128 func_0044BD3C(f32, f32, f32, f32);
}

extern "C" void BarEntity_construct(BarEntity *self, const BarEntitySettings *settings)
{
    union { Entry entry; Matrix matrix; } work;
    Name key;
    Matrix tmp;
    Entry result;
    Entity_construct_base(self, D_00715B10, 0x4A0, &settings->name, 5);
    *(const char **)self = BarEntity_vtable;
    self->settings = *settings;
    func_00379864((Entry *)&self->transform);
    self->model = 0;
    func_00379864((Entry *)&self->grip);
    func_00379864((Entry *)&self->lower);
    func_00379864((Entry *)&self->upper);
    Timer_set(&self->gripRatio, 0);
    self->items[0] = 0;
    self->items[1] = 0;
    self->items[2] = 0;
    Timer_set(&self->blockTime, 0);
    self->blockLength = 0.8f;
    Timer_set(&self->f2F8, 0);
    self->f2FC = false;
    Timer_set(&self->freeTime, 0);
    self->f304 = 0;
    Timer_set(&self->f308, 0);
    self->camera = 0;
    self->cameraTarget = 0;
    func_00379864((Entry *)&self->cameraMarker);
    func_00379864((Entry *)&self->cameraPlace);
    func_00379864((Entry *)&self->cameraAim);
    self->f470 = false;
    key = (const Name &)settings->place;
    self->cameraPosition = basis;
    ((Count &)self->f490).n = 0;
    func_00379B9C(&work.entry, key, 0);
    (Entry &)self->transform = work.entry;
    (u128 &)self->position = ((Entry &)self->transform).pos;

    Entity *player = getPlayer();
    State *state = (State *)player->query(D_00715AD0);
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
        state->range = *(f32 *)func_0037D348()->query(D_00715AE0);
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
    if (self->settings.cameraLimit >= 0) {
        Child *child = (Child *)::operator new(sizeof(Child));
        key = (Name &)self->settings.name;
        func_0020B498(child, key);
        child->vt = D_006B4320;
        func_00379864(&child->entry);
        self->camera = child;
        child->pos = ((Entry &)self->cameraPlace).pos;
        child->dir = ((Entry &)self->cameraAim).pos;
        child->origin = ((Entry &)self->transform).pos;
        func_0020B8F0(child);
        Link *link = (Link *)::operator new(sizeof(Link));
        link->vt = D_006B4348;
        func_00379864(&link->entry);
        self->cameraTarget = link;
        link->entry = (Entry &)self->cameraAim;
        func_00379864(&result);
        ((Link *)self->cameraTarget)->entry = result;
        ((Child *)self->camera)->link = (Link *)self->cameraTarget;
    }
}
