/* matching device: -mvu0-use-vf1-vf31 enables the identity matrix rows read from vf0. */
#include "game/entity/BulletEntity_Cannon.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: read the VU zero and unit lanes from vf0. */
register Vec vz asm("vf0");

struct Name { s128 a, b; };

/* The identity matrix is built in a local before its rows are copied to the call. */
struct Vec4 {
    union { Words v; Pair d; };
};

struct Matrix {
    Vec4 r[4];
    Matrix();
    void unit()
    {
        Pair z = (Pair)(s128)0;
        Pair r3 = __builtin_mips5900_pcpyud(z, (Pair)__builtin_mips5900_prot3w((Words)vz));
        r[3].v = (Words)r3;
        Pair r1 = __builtin_mips5900_pcpyud(r3, z);
        r[1].d = r1;
        Words r0 = __builtin_mips5900_prot3w((Words)r1);
        r[0].d = (Pair)r0;
        Words r2 = __builtin_mips5900_prot3w(r0);
        r[2].d = (Pair)r2;
    }
};

struct M44 {
    Pair r0;
    Pair r1;
    Pair r2;
    Words r3;
};

static inline M44 Unit()
{
    Matrix m;
    M44 t;

    m.unit();
    t.r0 = m.r[0].d;
    t.r1 = m.r[1].d;
    t.r2 = m.r[2].d;
    t.r3 = m.r[3].v;
    return t;
}

struct Model {
    u8 pad[0x30];
    u8 visible;
};

/* first: the first half of the model name is empty. */
static inline bool unnamed(BulletEntity_Cannon *self, s64 first)
{
    if (!first)
        return false;
    /* matching device: empty; a second use of first, so its test stays a separate flag. */
    asm("" : "+m"(self->settings.model.hi) : "r"(first));
    return emptyName(self->settings.model.hi);
}

extern "C" {
extern const char D_00716900[], D_00716908[];
extern const void *const BulletEntity_Cannon_vtable[];
void Entity_construct_base(BulletEntity_Cannon *, const char *, s32, const BulletEntity_CannonSettings *, s32);
void EntityTransform_construct(void *);
s128 BulletEntity_Cannon_getGravity();
void Timer_set(f32 *, f32);
void *getSceneManager();
void *SceneManager_find(void *, const Name *);
void Octaword_fromText(Name *, const char *);
Model *Scene_createModel(void *, const Name *, const M44 &, s32);
void *EntityTransform_makeMatrix(void *);
void Model_setMatrix(Model *, void *);

/* Sets up a cannon ball with position, velocity and gravity; its model stays hidden until the first drawing. */
void BulletEntity_Cannon_construct(BulletEntity_Cannon *self, const BulletEntity_CannonSettings *settings)
{
    Entity_construct_base(self, D_00716900, sizeof(BulletEntity_Cannon), settings, 5);
    *(const void *const **)self = BulletEntity_Cannon_vtable;
    self->settings = *settings;
    const Name *model = (const Name *)&self->settings.model;
    EntityTransform_construct(&self->transform);
    self->gravity = BulletEntity_Cannon_getGravity();
    self->frames = 0;
    Timer_set(&self->time, 0.0f);
    s128 name0 = self->settings.model.lo;
    /* matching device: empty; ends the known value of delta before it is set. */
    asm("" : "+m"(self->movement));
    s128 still = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 1.0f);
    s128 from = self->settings.position;
    s128 eq = m2c_ee_pceqw(name0, 0);
    u64 half;
    /* matching device: ppach as a single instruction, which the scheduler issues alone. */
    __asm__("ppach %0,$0,%1" : "=r"(half) : "r"(eq));
    u64 lanes = ~half;
    self->moved = 0;
    self->lastPosition = still;
    self->movement = still;
    /* matching device: empty; keeps the store of delta ahead of the lane test. */
    asm("" : "+r"(lanes) : "m"(self->movement));
    s128 size = self->settings.velocity;
    s64 first = lanes == 0;
    self->transform.position = from;
    self->velocity = size;
    self->model = 0;
    if (!unnamed(self, first)) {
        void *models = getSceneManager();
        Name name;
        Octaword_fromText(&name, D_00716908);
        void *group = SceneManager_find(models, &name);
        self->model = Scene_createModel(group, model, Unit(), 0);
        if (self->model) {
            void *matrix = EntityTransform_makeMatrix(&self->transform);
            Model_setMatrix((Model *)self->model, matrix);
            ((Model *)self->model)->visible = 0;
        }
    }
}
}
