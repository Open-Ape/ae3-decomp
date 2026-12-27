/* matching device: -mvu0-use-vf1-vf31 enables the identity matrix basis. */
#include "game/entity/BarEntity.h"
#include "m2c_ee_packed.h"
#include "game/entity/parts.h"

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
/* matching device: the word at 0x490 is a union member, so its clear waits for the key copy like the
   vector store in front of it (a plain s32 is stored before the vector). The second member is a guess. */
union Count {
    s32 n;
    f32 f;
};

extern "C" {
extern const char D_00715B10[], BarEntity_vtable[], EntityCamera_vtable[], BarCameraTarget_vtable[];
extern const u128 D_00715AD0, D_00715AE0;
extern const Name D_00715AF0;
void Entity_construct_base(BarEntity *, const char *, s32, const void *, s32);
void EntityTransform_construct(Entry *);
void Timer_set(f32 *, f32);
void Matrix_construct(Matrix *);
void EntityTransform_constructFromName(Entry *, const Name &, s32);
void *getCollisionMeshes();
void *CollisionMeshes_find(void *, const Name &);
void CollisionBody_construct(void *, void *, Matrix *);
void Camera_construct_base(Child *, const Name &);
void cameras_add(Child *);
Entity *getPlayer();
Entity *getTrapSingle() throw();
u128 simd_Vector_make(f32, f32, f32, f32);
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
    EntityTransform_construct((Entry *)&self->transform);
    self->model = 0;
    EntityTransform_construct((Entry *)&self->grip);
    EntityTransform_construct((Entry *)&self->lower);
    EntityTransform_construct((Entry *)&self->upper);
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
    EntityTransform_construct((Entry *)&self->cameraMarker);
    EntityTransform_construct((Entry *)&self->cameraPlace);
    EntityTransform_construct((Entry *)&self->cameraAim);
    self->f470 = false;
    key = (const Name &)settings->place;
    self->cameraPosition = basis;
    ((Count &)self->f490).n = 0;
    EntityTransform_constructFromName(&work.entry, key, 0);
    (Entry &)self->transform = work.entry;
    self->position.quad = ((Entry &)self->transform).pos;

    Entity *player = getPlayer();
    BarPart *bar = (BarPart *)player->query(D_00715AD0);
    bar->bar = 0;
    bar->grip = 0;
    bar->position = bar->from = bar->to = simd_Vector_make(0, 0, 0, 1);
    Matrix_construct(&tmp);
    identity(tmp);
    work.matrix = tmp;
    *(Matrix *)bar->matrix = work.matrix;
    bar->held = bar->near = false;
    bar->releaseTime = 0;
    bar->touchTime = 0;
    if (getTrapSingle()) {
        bar->releaseTime = ((TrapTrackerPart *)getTrapSingle()->query(D_00715AE0))->time;
    }
    key = D_00715AF0;
    void *resource = CollisionMeshes_find(getCollisionMeshes(), key);
    void *item0 = ::operator new(0x14);
    Matrix_construct(&work.matrix);
    childIdentity(work.matrix);
    tmp = work.matrix;
    CollisionBody_construct(item0, resource, &tmp);
    self->items[0] = item0;
    void *item1 = ::operator new(0x14);
    Matrix_construct(&work.matrix);
    childIdentity(work.matrix);
    tmp = work.matrix;
    CollisionBody_construct(item1, resource, &tmp);
    self->items[1] = item1;
    void *item2 = ::operator new(0x14);
    Matrix_construct(&work.matrix);
    childIdentity(work.matrix);
    tmp = work.matrix;
    CollisionBody_construct(item2, resource, &tmp);
    self->items[2] = item2;
    if (self->settings.cameraLimit >= 0) {
        Child *child = (Child *)::operator new(sizeof(Child));
        key = (Name &)self->settings.name;
        Camera_construct_base(child, key);
        child->vt = EntityCamera_vtable;
        EntityTransform_construct(&child->entry);
        self->camera = child;
        child->pos = ((Entry &)self->cameraPlace).pos;
        child->dir = ((Entry &)self->cameraAim).pos;
        child->origin = ((Entry &)self->transform).pos;
        cameras_add(child);
        Link *link = (Link *)::operator new(sizeof(Link));
        link->vt = BarCameraTarget_vtable;
        EntityTransform_construct(&link->entry);
        self->cameraTarget = link;
        link->entry = (Entry &)self->cameraAim;
        EntityTransform_construct(&result);
        ((Link *)self->cameraTarget)->entry = result;
        ((Child *)self->camera)->link = (Link *)self->cameraTarget;
    }
}
