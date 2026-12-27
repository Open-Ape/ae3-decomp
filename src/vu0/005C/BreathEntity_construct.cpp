/* matching device: -mvu0-use-vf1-vf31 enables the identity matrix basis. */
#include "game/entity/BreathEntity.h"
#include "m2c_ee_packed.h"

/* Field roles inferred from the name lookups and copies of the seven result quadwords. */
typedef float Vec __attribute__((vector_size(16)));
struct Name {
    u128 lo, hi;
};
struct Matrix { u128 x, y, z, w; };
/* The entries hold floats, so their copies may move across the quadword name copies. */
struct Quad { f32 v[4]; } __attribute__((aligned(16)));
struct Entry { Quad pos, dir, scale; f32 matrix[4][4]; } __attribute__((aligned(16)));
static inline u128 &bits(Quad &q) { return *(u128 *)&q; }

/* matching device: vf0 supplies the constant W unit vector. */
register Vec basis asm("vf0");

static inline void identity(Matrix &m)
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
struct Model;
struct Callback {
    void (**vt)(Callback *, void *);
    u8 pad[12];
    u8 data[1];
};

extern "C" {
extern const char D_007166E0[], BreathEntity_vtable[], BreathTrigger_vtable[], D_007166E8[], D_007166F8[];
void Entity_construct_base(BreathEntity *, const char *, s32, const void *, s32);
void EntityTransform_construct(Entry *);
void Timer_set(f32 *, f32);
void Matrix_construct(Matrix *);
void EntityTransform_constructFromName(Entry *, const Name &, s32);
void *getSceneManager();
void *SceneManager_find(void *, const Name &);
Model *Scene_createModel(void *, const Name *, Matrix *, s32);
void Octaword_fromText(Name *, const char *);
void EntityOwnedEffectList_construct(void *);
void PathMotion_construct(void *, const Name &, const Name &, const Name &, f32);
void MessagePipe_construct(void *);
}

extern "C" void BreathEntity_construct(BreathEntity *self, const BreathEntitySettings *settings)
{
    Name empty, spare[2], label, key;
    Matrix copy, work;
    Entry point, result;
    Entity_construct_base(self, D_007166E0, 0x480, &settings->name, 5);
    *(const char **)self = BreathEntity_vtable;
    self->trigger.vtable = (const TriggerPartMethods *)BreathTrigger_vtable;
    self->trigger.on = false;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    self->trigger.value = 0;
    self->trigger.next = false;
    self->settings = *settings;
    EntityTransform_construct((Entry *)&self->base);
    EntityTransform_construct((Entry *)&self->start);
    EntityTransform_construct((Entry *)&self->middle);
    EntityTransform_construct((Entry *)&self->end);
    int i = 1;
    do {
        --i;
        /* matching device: retain the five idle cycles for each count. */
        asm("nop\n\tnop\n\tnop\n\tnop\n\tnop" : "+r"(i));
    } while (i != -1);
    EntityOwnedEffectList_construct(self->states);
    empty.lo = 0;
    empty.hi = 0;
    Octaword_fromText(&label, D_007166E8);
    key = (const Name &)settings->motion;
    PathMotion_construct(self->motion, label, key, empty, 0);
    Matrix_construct((Matrix *)self->modelMatrix);
    Matrix_construct((Matrix *)self->motionMatrix);
    Timer_set(&self->time, 0);
    self->callback = settings->callback;
    Timer_set(&self->f464, 0);
    MessagePipe_construct(self->messages);
    self->moves = false;
    self->direction = 0;
    self->f44C = false;
    self->touching = false;
    self->motionTime = 0;
    Matrix_construct(&work);
    identity(work);
    copy = work;
    (Matrix &)self->modelMatrix[0] = copy;
    (Matrix &)self->motionMatrix[0] = work;
    if (self->settings.straight) {
        bits(((Entry &)self->middle).pos) = m2c_ee_vec4_bits(0, 0, -100, 1);
        bits(((Entry &)self->end).pos) = m2c_ee_vec4_bits(0, 0, -200, 1);
        bits(((Entry &)self->start).pos) = m2c_ee_vec4_bits(0, 0, 0, 1);
    } else {
        EntityTransform_construct(&point);
        key = (Name &)self->settings.start;
        EntityTransform_constructFromName(&result, key, 0);
        point = result;
        ((Entry &)self->start).pos = point.pos;
        key = (Name &)self->settings.middle;
        EntityTransform_constructFromName(&result, key, 0);
        point = result;
        ((Entry &)self->middle).pos = point.pos;
        key = (Name &)self->settings.end;
        EntityTransform_constructFromName(&result, key, 0);
        point = result;
        ((Entry &)self->end).pos = point.pos;
    }
    self->toMiddle = __builtin_mips5900_vsub(15, (Vec)bits(((Entry &)self->middle).pos), (Vec)bits(((Entry &)self->start).pos), basis);
    self->toEnd = __builtin_mips5900_vsub(15, (Vec)bits(((Entry &)self->end).pos), (Vec)bits(((Entry &)self->middle).pos), basis);
    u128 xy = m2c_ee_ppacw_bits(20.0f, 20.0f);
    u128 zw = m2c_ee_ppacw_bits(1.0f, 20.0f);
    u128 scale = m2c_ee_ppacw(zw, xy);
    bits(((Entry &)self->start).scale) = bits(((Entry &)self->middle).scale) = bits(((Entry &)self->end).scale) = scale;
    Matrix_construct(&copy);
    identity(copy);
    work = copy;
    void *registry = getSceneManager();
    Octaword_fromText(&key, D_007166F8);
    self->model = Scene_createModel(SceneManager_find(registry, key), (const Name *)&settings->model, &work, 0);
    self->touchPosition = m2c_ee_vec4_bits(0, 0, 0, 1);
    self->f460 = 1;
    self->touchBegins = false;
    self->wasTouching = false;
    Callback *cb = (Callback *)self->callback;
    if (cb)
        cb->vt[0](cb, cb->data);
}
