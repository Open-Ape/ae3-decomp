/* Builds a stage object with its model and glow, and stores the placement values its owner passes in. */
#include "game/entity/MGSHostageEntity.h"
#include "m2c_ee_packed.h"

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

/* matching device: the halves of the kept motion name are 64-bit pairs, so their copies do not alias the 128-bit
 * position stores and the compiler can interleave the two. */
struct NameHalf { s64 lo, hi; } __attribute__((aligned(16)));
struct MotionName { NameHalf first, second; };

struct Matrix { s128 rows[4]; };
/* One row of the object table: the parts are attached to the model one by one. */
struct Entry {
    Name name;
    Name model;
    const Name *parts;
    s32 count;
};

struct Model;
extern "C" {
extern const char D_006FA510[];
extern const Name D_006FA4D0, D_006FA4F0;
extern void *MGSHostageEntity_vtable[];
void *_Znwj(__SIZE_TYPE__) throw();
void Entity_construct_base(void *, const char *, s32, const Name &, s32) throw();
void Puppet_construct(Model *, void *, s128, s128, const Name &, const Name &) throw();
void Puppet_addShapes(Model *, Name) throw();
void Puppet_setDetailRange(Model *, s32, f32, f32) throw();
s32 Puppet_setShadowMark(Model *, Name) throw();
s32 Puppet_attachModel(Model *, const Name &) throw();
Entry *mgsHostage_findType(const Name &) throw();
void Matrix_construct(Matrix *) throw();
void mgsHostage_setLampColor(MGSHostageEffect *, Model *, s32) throw();
}

struct Model {
    u8 pad[0x80];
    s128 color;         /* 80 */
    u8 pad90[0x1D];
    bool visible;       /* AD */
    u8 padAE[2];
    f32 rate;           /* B0 */
    u8 padB4[0xCC];
    Model(void *owner, s128 position, s128 rotation, const Name &key, const Name &motion) throw()
    {
        Puppet_construct(this, owner, position, rotation, key, motion);
    }
};

static inline s128 color4(f32 r, f32 g, f32 b, f32 a)
{
    /* matching device: the red and green pack comes before the blue and alpha pack. */
    s128 xy = m2c_ee_ppacw_bits(g, r);
    s128 zw = m2c_ee_ppacw_bits(a, b);
    return m2c_ee_ppacw(zw, xy);
}

extern "C" void MGSHostageEntity_construct(MGSHostageEntity *self, const Name &name, s32 index, s128 position, s128 rotation, s128 e0,
                              s128 d0, s128 v100, const Name &key, const Name &modelMotion, const MotionName &motion)
{
    Entity_construct_base(self, D_006FA510, sizeof(MGSHostageEntity), name, 4);
    *(void ***)self = MGSHostageEntity_vtable;
    Matrix_construct((Matrix *)self->effect.matrix);
    self->effect.id = -1;
    self->effect.generation = -1;
    self->effect.kind = -1;
    self->model = 0;

    Entry *entry = mgsHostage_findType(key);
    Model *model = new Model(self, position, rotation, entry->model, modelMotion);
    self->model = model;
    Puppet_addShapes(model, D_006FA4D0);
    for (s32 i = 0; i < entry->count; i++)
        Puppet_attachModel(model, entry->parts[i]);
    Puppet_setShadowMark(model, D_006FA4F0);
    model->rate = 5.0f;
    model->visible = true;
    model->color = color4(1.1f, 1.1f, 1.1f, 1.0f);
    Puppet_setDetailRange(model, 0, 0.0f, 300.0f);

    self->position = position;
    self->start = position;
    self->flags = 0;
    ((MotionName *)&self->freedMotion)->first = motion.first;
    ((MotionName *)&self->freedMotion)->second = motion.second;
    mgsHostage_setLampColor(&self->effect, model, 1);
    self->vectorD0 = d0;
    self->exit = e0;
    self->vector100 = v100;
    self->leaveDistance = 900.0f;
    self->index = index;
}
