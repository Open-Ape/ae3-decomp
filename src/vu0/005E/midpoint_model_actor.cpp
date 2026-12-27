/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations of the midpoint. */
#include "common.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layout inferred from the name tests, the end point lookup and the model call. Names are guesses. */
struct Name { s128 lo, hi; };
struct Pose { s128 rows[7]; };
struct Config { Name model, clip; s128 pad; Pose pose; s128 tail; };
struct Model { u8 data[0xE0]; };
struct Target;
struct Models { Model **first, **last, **end; };

struct Object {
    u8 pad[0x80];
    Name model;
    u8 padA0[0x20];
    Name firstTarget, secondTarget;
    u8 pad100[0x60];
    u8 ready;
    Target *first, *second;
    Models models;
    u8 pad178[0xC];
    Model *body;
};

extern "C" {
Target *entities_find(const Name *);
void EntityModelSettings_construct(Config *, Object *);
s128 InfraredRaysEntity_getEndPoint(Object *, s32);
void EntityModel_construct(Model *, Config *);
void vector_pushBack_EntityModel(Models *, Model **);
}

/* The first test of the function. The flag already holds the value stored in `ready`. */
static inline s32 equalZeroAfter(s128 v, bool ready)
{
    u64 packed;
    /* matching device: pack in asm so the comparison gets the retail priority against the store of the flag. */
    asm("ppach %0,$0,%1" : "=r"(packed) : "r"(m2c_ee_pceqw(v, 0)));
    s32 result;
    /* matching device: reading the old flag keeps its next assignment after this test, in the branch delay slot. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~packed), "r"(ready));
    return result;
}

static inline bool same(const s128 &a, const s128 &b) { return emptyName(a) && emptyName(b); }

/* Sets the ready flag, then tests the first name with the same variable. */
static inline bool beginEmpty(Object *self, const s128 &lo, const s128 &hi)
{
    bool flag = true;
    self->ready = flag;
    s32 low = equalZeroAfter(lo, flag);
    flag = false;
    if (low)
        flag = emptyName(hi);
    return flag;
}

static inline s128 scale(Vec v, f32 s)
{
    return (s128)__builtin_mips5900_vmulf(15, v, s, __builtin_mips5900_vpromotef(s));
}

/* Finds the objects at both ends of the ray and makes its model between them; called before the first drawing, when
 * all objects exist. */
extern "C" void InfraredRaysEntity_start(Object *self)
{
    if (!beginEmpty(self, self->firstTarget.lo, self->firstTarget.hi))
        self->first = entities_find(&self->firstTarget);
    else
        self->first = 0;
    if (!same(self->secondTarget.lo, self->secondTarget.hi))
        self->second = entities_find(&self->secondTarget);
    else
        self->second = 0;
    Config config;
    EntityModelSettings_construct(&config, self);
    Model **body = &self->body;
    config.model.hi = self->model.hi;
    config.model.lo = self->model.lo;
    Vec start = (Vec)InfraredRaysEntity_getEndPoint(self, 0);
    Vec end = (Vec)InfraredRaysEntity_getEndPoint(self, 1);
    config.pose.rows[0] = scale(__builtin_mips5900_vadd(15, start, end, start), 0.5f);
    Model *model = new Model;
    EntityModel_construct(model, &config);
    self->body = model;
    vector_pushBack_EntityModel(&self->models, body);
}
