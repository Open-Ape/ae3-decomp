#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
struct Name { s128 lo, hi; };
struct Matrix { Vec row[4]; };
struct Option { const char *name, *value; };
struct Effect;
struct EffectOps {
    void *unused[2];
    void (*configure)(Effect *, s32, const Option *);
    void *unusedC;
    void (*setOwner)(Effect *, void *);
    void *(*getOwner)(Effect *);
    void *unused18;
    void (*start)(Effect *);
};
struct Effect { EffectOps *ops; };
struct Object;
struct ObjectOps {
    void *unused[2];
    Effect *(*lookup)(Object *, s128);
};
struct Object { ObjectOps *ops; };

/* Inferred from the owner comparison, spawn limit and transform reads. */
struct Settings {
    u8 pad[0x20];
    Name type;
    u8 pad40[0x28];
    f32 interval, offset, parameter;
    u8 pad74[8];
    s32 limit;
};
struct Model {
    u8 pad[0x40];
    Vec position, direction;
};
struct Spawner {
    u8 pad[0x14];
    u8 owner[0x10];
    Settings *settings;
    Model *model;
    u8 pad2C[0x360 - 0x2C];
    u8 trace[0x6D0 - 0x360];
    f32 timer;
};

extern "C" {
extern f32 D_00635488;
extern const Name D_00735240, D_006D5CB0, D_006D5D00;
extern const s128 D_006D56D0;
extern const Option D_0063F5E8, D_006D5CF8;
extern const char D_006D5D20[];
Object *func_00181598(Object *);
Matrix func_00277E6C(Model *, const Name &);
Object *EnemyEntity_create(const Name &, const Name &, s32, Vec, Vec, Vec);
s32 snprintf(char *, u32, const char *, ...);
Vec func_00187254(void *, Vec);
void *func_00271710();
void func_003714F4(void *, const Name &, const Name &);
}

extern "C" s32 func_001B7380(Spawner *self)
{
    if (!self->settings)
        return 0;

    Object *obj = 0;
    s32 count = 0;
    while ((obj = func_00181598(obj))) {
        Effect *effect = obj->ops->lookup(obj, D_006D56D0);
        if (effect->ops->getOwner(effect) == self->owner)
            ++count;
    }
    if (count >= self->settings->limit)
        return 0;
    self->timer -= D_00635488;
    if (self->timer > 0.0f)
        return 0;

    /* matching device: -mvu0-use-vf1-vf31 and vf0 supply the zero vector. */
    register Vec z asm("vf0");
    Vec zero = __builtin_mips5900_vsub(15, z, z, z);
    /* matching device: load the model into the matrix call argument register. */
    register Model *body asm("a1") = self->model;
    /* matching device: retain the settings pointer from the limit comparison. */
    register Settings *cfg asm("t6") = self->settings;
    /* matching device: issue the model load before resetting the timer. */
    asm("" : "+r"(cfg) : "r"(body));
    self->timer = cfg->interval;
    Vec dir = body->direction;
    Vec back = __builtin_mips5900_vsub(15, zero, dir, zero);
    Words pair;
    /* matching device: pack the two unit components before duplicating them. */
    __asm__("ppacw %0,%1,%1" : "=r"(pair) : "r"(1.0f));
    Vec scale = (Vec)__builtin_mips5900_ppacw(pair, pair);
    Matrix m = func_00277E6C(body, D_00735240);
    union { Name name; char text[32]; } tmp;
    tmp.name = D_006D5CB0;
    obj = EnemyEntity_create(tmp.name, self->settings->type, 0, m.row[3], back, scale);
    Effect *effect = obj->ops->lookup(obj, D_006D56D0);
    effect->ops->setOwner(effect, self->owner);
    effect->ops->configure(effect, 2, &D_0063F5E8);
    f32 parameter = self->settings->parameter;
    Option opt = D_006D5CF8;
    snprintf(tmp.text, sizeof(tmp.text), D_006D5D20, parameter);
    opt.value = tmp.text;
    effect->ops->configure(effect, 2, &opt);

    Model *model = self->model;
    Vec delta = __builtin_mips5900_vmulf(15, model->direction, self->settings->offset, model->direction);
    Vec point = __builtin_mips5900_vsub(15, model->position, delta, model->position);
    Vec hit = func_00187254(self->trace, point);
    void *table = func_00271710();
    struct { Name key, value; } data;
    data.value.lo = (s128)hit;
    data.key = D_006D5D00;
    data.value.hi = 0;
    func_003714F4(table, data.key, data.value);
    effect->ops->start(effect);
    return 0;
}
