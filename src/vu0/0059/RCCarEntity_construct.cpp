#include "game/entity/RCCarEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the constructor's stores and calls. Field names are guesses. */
typedef simd::Octaword Name;
struct Handle { s16 index, serial; };

/* matching device: vf0 holds the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

extern "C" {
void Entity_construct_base(RCCarEntity *, const char *, s32, const Name *, s32);
void func_0033A08C(RCCarModel *);
void func_0033A270(RCCarModel *, const Name *, const Name *, s32);
const Name *func_0034A890();
void func_003554D4(RCCarVectorTrack *);
void func_00355934(void *, s128);
f32 func_0044C3A8(s128);
extern s32 D_006499AC;
extern const char RCCarEntity_vtable[], D_006B3128[], D_006B3138[], D_0070F480[];
}

static inline s128 SetY(s128 v, f32 y)
{
    s128 low;
    /* matching device: insert the new Y before restoring the upper pair. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}

/* World up. The first masked write fills x, z and w, the second fills y. */
static inline Vec Up()
{
    Vec v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

extern "C" void RCCarEntity_construct(RCCarEntity *self, void *owner, const Name *name, s128 position, s128 facing)
{
    Entity_construct_base(self, D_0070F480, sizeof(RCCarEntity), name, 2);
    *(const void **)self = RCCarEntity_vtable;
    self->owner = owner;
    self->partMethods = D_006B3138;
    self->partOwner = self;
    func_0033A08C(&self->model);
    func_003554D4(&self->path);
    *(s128 *)&self->center = 0;
    self->radius = 0.0f;
    self->time = 0.0f;
    self->f3F0 = 0;
    self->hitWait = 0;
    self->ramming = false;
    self->f3FA = false;
    self->airborne = true;
    self->stopped = false;
    self->f400 = 0;
    ((Handle *)self->trail)->index = -1;
    ((Handle *)self->trail)->serial = -1;
    self->f430 = 0;
    self->forceMethods = D_006B3128;
    self->f3E8 = D_006499AC;
    self->forceOwner = self;
    self->normal = Up();

    const Name *model = func_0034A890();
    func_0033A270(&self->model, model, model, 1);
    self->visible = true;

    s128 flat = SetY(position, 0.0f);
    *(s128 *)&self->path.start = *(s128 *)&self->path.end = *(s128 *)&self->path.value = flat;
    self->path.time = self->path.duration = 0.0f;
    f32 y = func_0044C3A8(position);
    self->height.start = self->height.end = self->height.value = y;
    self->height.time = self->height.duration = 0.0f;

    func_00355934(&self->forward, facing);

    s128 speed = (s128)__builtin_mips5900_vmulf(15, (Vec)facing, 30.0f, (Vec)facing);
    flat = SetY(speed, 0.0f);
    *(s128 *)&self->velocity.start = *(s128 *)&self->velocity.end = *(s128 *)&self->velocity.value = flat;
    self->velocity.time = self->velocity.duration = 0.0f;
    y = func_0044C3A8(speed);
    self->velocityY.start = self->velocityY.end = self->velocityY.value = y;
    self->velocityY.time = self->velocityY.duration = 0.0f;
}
