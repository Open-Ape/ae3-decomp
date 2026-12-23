/* matching device: -mvu0-use-vf1-vf31 enables the identity matrix basis. */
#include "game/entity/ScalesEntity.h"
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
typedef ScalesEntitySettings Settings;
struct State {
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

extern "C" {
extern const char D_0071C830[], D_0071C838[], D_0071C850[], D_0071C858[], D_0071C868[], D_0071C878[];
extern const u8 ScalesEntity_vtable[], VWaitingForTouchState_006B6D70_vtable[], D_006B6DA8[];
/* matching device: not const, so the load stays after the stores before it. */
extern Name D_0071C810;
void Entity_construct_base(ScalesEntity *, const char *, s32, const Name::Quads *, s32);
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
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(State *, const Name &);
void EntityStateMachine_change(void *, State *);
void func_00378AEC(void *, ScalesEntity *);
void func_00379864(Entry *);
void func_00379B9C(Entry *, const Name &, s32);
void Timer_set(f32 *, f32);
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

extern "C" void ScalesEntity_construct(ScalesEntity *self, const Settings *settings)
{
    Matrix work;
    /* The placement matrices reuse the lookup result. */
    union { Entry entry; Matrix matrix; } result;
    Name name, key;
    /* matching device: form the address before the constructor calls. */
    Name *next = (Name *)&self->animationOff;

    Entity_construct_base(self, D_0071C830, sizeof(ScalesEntity), (const Name::Quads *)&settings->name, 5);
    *(const void **)self = ScalesEntity_vtable;
    self->settings = *settings;
    func_00379864((Entry *)&self->transform);
    func_00379864((Entry *)&self->original);
    self->collision = 0;
    Timer_set(&self->time, 0.0f);
    func_00441F40(&work);
    identity(work);
    *(Matrix *)self->world = work;
    self->touched = false;
    self->trigger.on = false;
    self->trigger.f08 = self->trigger.f0C = 9;
    self->trigger.vtable = D_006B6DA8;
    self->trigger.time = 0.0f;
    self->trigger.next = false;
    Timer_set(&self->freeTime, 0.0f);
    func_00441F40(&work);
    identity(work);
    *(Matrix *)self->movement = work;
    func_00441F40(&work);
    identity(work);
    *(Matrix *)self->base = work;
    self->height = self->velocity = self->acceleration = 0.0f;
    self->targetHeight = 0.0f;
    self->owner = self;
    self->model = 0;
    Timer_set(&self->animationTime, 0.0f);

    (simd::Octaword &)name = self->settings.place;
    func_00379B9C(&result.entry, name, 1);
    (Entry &)self->transform = result.entry;
    (Entry &)self->original = result.entry;
    ((Entry &)self->transform).scale = m2c_ee_vec4_bits(20.0f, 3.0f, 15.0f, 1.0f);

    name = D_0071C810;
    void *resource = func_00241218(func_002410F8(), name);
    void *child = ::operator new(0x14);
    func_00441F40(&result.matrix);
    identity(result.matrix);
    work = result.matrix;
    func_00240ADC(child, resource, &work);
    self->collision = child;

    void *manager = ::operator new(4);
    func_00378AEC(manager, self);
    self->states = manager;
    State *listener = new State;
    Octaword_fromText(&name, D_0071C838);
    EntityState_construct_base(listener, name);
    listener->vt = VWaitingForTouchState_006B6D70_vtable;
    Timer_set(&listener->timer, 0.0f);
    EntityStateMachine_change(self->states, listener);

    func_00441F40(&work);
    identity(work);
    result.matrix = work;
    void *registry = func_00281870();
    Octaword_fromText(&name, D_0071C850);
    void *handle = func_0028197C(registry, name);
    Octaword_fromText(&key, D_0071C858);
    self->model = func_0027F8CC(handle, &key, &result.matrix, 0);
    self->model->enabled = false;
    self->model->visible = false;
    Octaword_fromText(&key, D_0071C868);
    (Name &)self->animationOn = key;
    Octaword_fromText(&key, D_0071C878);
    void *animation = self->model->animation;
    (Name &)self->animationOff = key;
/* matching device: the definition spells both pointers as s32. */
    func_0023C3D8(animation, next);
}
