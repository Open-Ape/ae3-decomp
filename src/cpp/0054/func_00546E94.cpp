/* Builds a stage object with its model and glow, and stores the placement values its owner passes in. */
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
struct Handle { s16 index, generation; };
struct Effect {
    Matrix matrix;
    Handle handle;
    s32 state;
};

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
extern void *D_006B05D8[];
void *_Znwj(__SIZE_TYPE__) throw();
void func_0020AE70(void *, const char *, s32, const Name &, s32) throw();
void func_00275460(Model *, void *, s128, s128, const Name &, const Name &) throw();
void func_00275DD8(Model *, Name) throw();
void func_00275EA0(Model *, s32, f32, f32) throw();
s32 func_00276320(Model *, Name) throw();
s32 func_00276780(Model *, const Name &) throw();
Entry *func_002C40DC(const Name &) throw();
void func_00441F40(Matrix *) throw();
void func_005470B4(Effect *, Model *, s32) throw();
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
        func_00275460(this, owner, position, rotation, key, motion);
    }
};

struct Object {
    void *vt;
    u8 pad4[0x2C];
    s128 position;      /* 30 */
    u8 pad40[0x20];
    Effect effect;      /* 60 */
    MotionName motion;  /* B0 */
    s128 valueD0, valueE0;
    s128 start;         /* F0 */
    s128 value100;
    f32 range;          /* 110 */
    Model *model;       /* 114 */
    s32 flags;          /* 118 */
    s32 index;          /* 11C */
};

static inline s128 color4(f32 r, f32 g, f32 b, f32 a)
{
    /* matching device: the red and green pack comes before the blue and alpha pack. */
    s128 xy = m2c_ee_ppacw_bits(g, r);
    s128 zw = m2c_ee_ppacw_bits(a, b);
    return m2c_ee_ppacw(zw, xy);
}

extern "C" void func_00546E94(Object *self, const Name &name, s32 index, s128 position, s128 rotation, s128 e0,
                              s128 d0, s128 v100, const Name &key, const Name &modelMotion, const MotionName &motion)
{
    func_0020AE70(self, D_006FA510, sizeof(Object), name, 4);
    self->vt = D_006B05D8;
    func_00441F40(&self->effect.matrix);
    self->effect.handle.index = -1;
    self->effect.handle.generation = -1;
    self->effect.state = -1;
    self->model = 0;

    Entry *entry = func_002C40DC(key);
    Model *model = new Model(self, position, rotation, entry->model, modelMotion);
    self->model = model;
    func_00275DD8(model, D_006FA4D0);
    for (s32 i = 0; i < entry->count; i++)
        func_00276780(model, entry->parts[i]);
    func_00276320(model, D_006FA4F0);
    model->rate = 5.0f;
    model->visible = true;
    model->color = color4(1.1f, 1.1f, 1.1f, 1.0f);
    func_00275EA0(model, 0, 0.0f, 300.0f);

    self->position = position;
    self->start = position;
    self->flags = 0;
    self->motion.first = motion.first;
    self->motion.second = motion.second;
    func_005470B4(&self->effect, model, 1);
    self->valueD0 = d0;
    self->valueE0 = e0;
    self->value100 = v100;
    self->range = 900.0f;
    self->index = index;
}
