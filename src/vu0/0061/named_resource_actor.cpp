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
extern const u8 ScalesEntity_vtable[], Scales_VWaitingForTouchState_vtable[], ScalesTrigger_vtable[];
/* matching device: not const, so the load stays after the stores before it. */
extern Name D_0071C810;
void Entity_construct_base(ScalesEntity *, const char *, s32, const Name::Quads *, s32);
/* matching device: the definition spells both pointers as s32. */
void *Animator_setMotionByName(void *, const Name *);
void CollisionBody_construct(void *, void *, Matrix *);
void *getCollisionMeshes(void);
/* matching device: the definition spells the pointers and the result with other types of the same size. */
void *CollisionMeshes_find(void *, const Name &);
Model *Scene_createModel(void *, const Name *, Matrix *, s32);
void *getSceneManager(void);
/* matching device: the definition spells the pointers and the result with other types of the same size. */
void *SceneManager_find(void *, const Name &);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(State *, const Name &);
void EntityStateMachine_change(void *, State *);
void EntityStateMachineHandle_construct(void *, ScalesEntity *);
void EntityTransform_construct(Entry *);
void EntityTransform_constructFromName(Entry *, const Name &, s32);
void Timer_set(f32 *, f32);
void Matrix_construct(Matrix *);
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
    EntityTransform_construct((Entry *)&self->transform);
    EntityTransform_construct((Entry *)&self->original);
    self->collision = 0;
    Timer_set(&self->time, 0.0f);
    Matrix_construct(&work);
    identity(work);
    *(Matrix *)self->world = work;
    self->touched = false;
    self->trigger.on = false;
    self->trigger.f08 = self->trigger.f0C = 9;
    self->trigger.vtable = (const TriggerPartMethods *)ScalesTrigger_vtable;
    self->trigger.value = 0.0f;
    self->trigger.next = false;
    Timer_set(&self->freeTime, 0.0f);
    Matrix_construct(&work);
    identity(work);
    *(Matrix *)self->movement = work;
    Matrix_construct(&work);
    identity(work);
    *(Matrix *)self->base = work;
    self->height = self->velocity = self->acceleration = 0.0f;
    self->targetHeight = 0.0f;
    self->owner = self;
    self->model = 0;
    Timer_set(&self->animationTime, 0.0f);

    (simd::Octaword &)name = self->settings.place;
    EntityTransform_constructFromName(&result.entry, name, 1);
    (Entry &)self->transform = result.entry;
    (Entry &)self->original = result.entry;
    ((Entry &)self->transform).scale = m2c_ee_vec4_bits(20.0f, 3.0f, 15.0f, 1.0f);

    name = D_0071C810;
    void *resource = CollisionMeshes_find(getCollisionMeshes(), name);
    void *child = ::operator new(0x14);
    Matrix_construct(&result.matrix);
    identity(result.matrix);
    work = result.matrix;
    CollisionBody_construct(child, resource, &work);
    self->collision = child;

    void *manager = ::operator new(4);
    EntityStateMachineHandle_construct(manager, self);
    self->states = manager;
    State *listener = new State;
    Octaword_fromText(&name, D_0071C838);
    EntityState_construct_base(listener, name);
    listener->vt = Scales_VWaitingForTouchState_vtable;
    Timer_set(&listener->timer, 0.0f);
    EntityStateMachine_change(self->states, listener);

    Matrix_construct(&work);
    identity(work);
    result.matrix = work;
    void *registry = getSceneManager();
    Octaword_fromText(&name, D_0071C850);
    void *handle = SceneManager_find(registry, name);
    Octaword_fromText(&key, D_0071C858);
    self->model = Scene_createModel(handle, &key, &result.matrix, 0);
    self->model->enabled = false;
    self->model->visible = false;
    Octaword_fromText(&key, D_0071C868);
    (Name &)self->animationOn = key;
    Octaword_fromText(&key, D_0071C878);
    void *animation = self->model->animation;
    (Name &)self->animationOff = key;
/* matching device: the definition spells both pointers as s32. */
    Animator_setMotionByName(animation, next);
}
