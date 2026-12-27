#include "common.h"
#include "game/entity/parts.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
struct Name { s128 lo, hi; };
struct Matrix { Vec row[4]; };
struct Option { const char *name, *value; };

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
extern f32 game_pictureTime;
extern const Name D_00735240, D_006D5CB0, D_006D5D00;
extern const s128 D_006D56D0; /* "enemy" */
extern const Option D_0063F5E8, D_006D5CF8;
extern const char D_006D5D20[];
Entity *enemy_next(Entity *);
Matrix Puppet_markMatrixByName(Model *, const Name &);
Entity *EnemyEntity_create(const Name &, const Name &, s32, Vec, Vec, Vec);
s32 snprintf(char *, u32, const char *, ...);
Vec NavMover_limit(void *, Vec);
void *getStageValues();
void Variables_setText(void *, const Name &, const Name &);
}

/* When the interval expires below the spawn limit, creates an enemy at the boarding mark and supplies a navigation-
 * limited landing point behind the elephant. */
extern "C" s32 Elephant_updatePunishment(Spawner *self)
{
    if (!self->settings)
        return 0;

    Entity *obj = 0;
    s32 count = 0;
    while ((obj = enemy_next(obj))) {
        EnemyPart *effect = (EnemyPart *)obj->query(D_006D56D0);
        if (effect->getListener() == self->owner)
            ++count;
    }
    if (count >= self->settings->limit)
        return 0;
    self->timer -= game_pictureTime;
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
    Matrix m = Puppet_markMatrixByName(body, D_00735240);
    union { Name name; char text[32]; } tmp;
    tmp.name = D_006D5CB0;
    obj = EnemyEntity_create(tmp.name, self->settings->type, 0, m.row[3], back, scale);
    EnemyPart *effect = (EnemyPart *)obj->query(D_006D56D0);
    effect->setListener(self->owner);
    effect->setOptions(2, &D_0063F5E8);
    f32 parameter = self->settings->parameter;
    Option opt = D_006D5CF8;
    snprintf(tmp.text, sizeof(tmp.text), D_006D5D20, parameter);
    opt.value = tmp.text;
    effect->setOptions(2, &opt);

    Model *model = self->model;
    Vec delta = __builtin_mips5900_vmulf(15, model->direction, self->settings->offset, model->direction);
    Vec point = __builtin_mips5900_vsub(15, model->position, delta, model->position);
    Vec hit = NavMover_limit(self->trace, point);
    void *table = getStageValues();
    struct { Name key, value; } data;
    data.value.lo = (s128)hit;
    data.key = D_006D5D00;
    data.value.hi = 0;
    Variables_setText(table, data.key, data.value);
    effect->start();
    return 0;
}
