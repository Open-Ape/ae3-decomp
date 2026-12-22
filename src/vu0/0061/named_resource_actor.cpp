/* matching device: -mvu0-use-vf1-vf31 enables the identity matrix basis. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: whole names copy through the vector lanes, whose accesses keep their order against every other
 * field. The settings copies use the integer quadwords. */
union Name {
    struct Quads { u128 lo, hi; } quads;
    m2c_ee_v4si lanes[2];
};

/* Field roles are inferred from the name lookups and the copies of the seven result quadwords. */
struct Matrix { u128 x, y, z, w; };
struct Entry { u128 position, direction, scale; Matrix matrix; };
struct Settings { Name::Quads kind, actor, resource, spare; };
struct Listener {
    const void *vt;
    u8 pad4[0x40 - 0x4];
    f32 timer;
    u8 pad44[0xC];
};
struct Model {
    u8 pad0[0x30];
    /* matching device: byte flags make the model pointer reload between the two writes. */
    u8 visible, spare, enabled;
    u8 pad33[0xFC - 0x33];
    void *animation;
};
struct Self {
    const void *vt;
    u8 pad4[0x60 - 0x4];
    Settings settings;
    Entry current, original;
    void *child;
    f32 timer;
    Matrix transform;
    bool active;
    void *manager;
    const void *switchVt;
    bool done;
    s32 on, off;
    f32 time;
    bool running;
    f32 delay;
    Matrix start, end;
    f32 x, y, z, w;
    Self *owner;
    Model *model;
    Name clip, next;
    f32 duration;
};

extern "C" {
extern const char D_0071C830[], D_0071C838[], D_0071C850[], D_0071C858[], D_0071C868[], D_0071C878[];
extern const u8 D_006B6D38[], D_006B6D70[], D_006B6DA8[];
/* matching device: not const, so the load stays after the stores before it. */
extern Name D_0071C810;
void func_0020AE70(Self *, const char *, s32, const Name::Quads *, s32);
/* matching device: the definition spells both pointers as s32. */
void *func_0023C3D8(void *, const Name *);
void func_00240ADC(void *, void *, Matrix *);
void *func_002410F8(void);
/* matching device: the definition spells the pointers and the result with other types of the same size. */
void *func_00241218(void *, const Name &);
Model *func_0027F8CC(void *, const Name *, Matrix *, s32);
void *func_00281870(void);
/* matching device: the definition spells the pointers and the result with other types of the same size. */
void *func_0028197C(void *, const Name &);
void func_0035AB88(Name *, const char *);
void func_00378100(Listener *, const Name &);
void func_00378820(void *, Listener *);
void func_00378AEC(void *, Self *);
void func_00379864(Entry *);
void func_00379B9C(Entry *, const Name &, s32);
void func_0037A6DC(f32 *, f32);
void func_00441F40(Matrix *);
}

/* matching device: vf0 supplies the constant W unit vector. */
register Vec basis asm("vf0");

static inline void identity(Matrix &m)
{
    u128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((u128)basis));
    u128 y = m2c_ee_pcpyud(w, 0);
    u128 x = m2c_ee_prot3w(y);
    u128 z = m2c_ee_prot3w(x);
    m.w = w;
    m.y = y;
    m.x = x;
    m.z = z;
}

extern "C" void func_00610110(Self *self, const Settings *settings)
{
    Matrix work;
    /* The placement matrices reuse the lookup result. */
    union { Entry entry; Matrix matrix; } result;
    Name name, key;
    /* matching device: form the address before the constructor calls. */
    Name *next = &self->next;

    func_0020AE70(self, D_0071C830, sizeof(Self), &settings->actor, 5);
    self->vt = D_006B6D38;
    self->settings = *settings;
    func_00379864(&self->current);
    func_00379864(&self->original);
    self->child = 0;
    func_0037A6DC(&self->timer, 0.0f);
    func_00441F40(&work);
    identity(work);
    self->transform = work;
    self->active = false;
    self->done = false;
    self->on = self->off = 9;
    self->switchVt = D_006B6DA8;
    self->time = 0.0f;
    self->running = false;
    func_0037A6DC(&self->delay, 0.0f);
    func_00441F40(&work);
    identity(work);
    self->start = work;
    func_00441F40(&work);
    identity(work);
    self->end = work;
    self->x = self->y = self->z = 0.0f;
    self->w = 0.0f;
    self->owner = self;
    self->model = 0;
    func_0037A6DC(&self->duration, 0.0f);

    name.quads = self->settings.resource;
    func_00379B9C(&result.entry, name, 1);
    self->current = result.entry;
    self->original = result.entry;
    self->current.scale = m2c_ee_vec4_bits(20.0f, 3.0f, 15.0f, 1.0f);

    name = D_0071C810;
    void *resource = func_00241218(func_002410F8(), name);
    void *child = ::operator new(0x14);
    func_00441F40(&result.matrix);
    identity(result.matrix);
    work = result.matrix;
    func_00240ADC(child, resource, &work);
    self->child = child;

    void *manager = ::operator new(4);
    func_00378AEC(manager, self);
    self->manager = manager;
    Listener *listener = new Listener;
    func_0035AB88(&name, D_0071C838);
    func_00378100(listener, name);
    listener->vt = D_006B6D70;
    func_0037A6DC(&listener->timer, 0.0f);
    func_00378820(self->manager, listener);

    func_00441F40(&work);
    identity(work);
    result.matrix = work;
    void *registry = func_00281870();
    func_0035AB88(&name, D_0071C850);
    void *handle = func_0028197C(registry, name);
    func_0035AB88(&key, D_0071C858);
    self->model = func_0027F8CC(handle, &key, &result.matrix, 0);
    self->model->enabled = false;
    self->model->visible = false;
    func_0035AB88(&key, D_0071C868);
    self->clip = key;
    func_0035AB88(&key, D_0071C878);
    void *animation = self->model->animation;
    self->next = key;
/* matching device: the definition spells both pointers as s32. */
    func_0023C3D8(animation, next);
}
