/* matching device: -mvu0-use-vf1-vf31 keeps vector calculations in VU0. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Quad __attribute__((vector_size(16)));
struct Name { s128 a, b; };
struct Result { s16 index, id; };
struct Param { u8 pad[0x254]; s32 id; };
struct Model {
    u8 pad[0x40];
    s128 position;
    u8 pad50[0x52];
    bool flag;
    u8 padA3;
    s32 state;
};
struct Owner { u8 pad[0x10]; u8 member[4]; };

extern "C" {
void dropItems(Vec *, s32, s32, s32);
void Puppet_show(Model *, s32);
void *getAreaValues();
void Variables_setNumber(void *, void *, s32);
struct Matrix { s128 x, y, z; Vec pos; };
Matrix *Puppet_getMatrix(Model *);
s128 randomDirectionInSpace();
Result *effects_playWithMatrix(Result *, Name *, Matrix *);
s32 skyGenerator_playSound(Name *, s128, f32);
s32 enemySound_clearHandle(void *);
extern const Name D_00733060, D_006D23E0, D_006D2400;
}

/* Offsets inferred from the actor model and effect calls. */
struct Actor {
    u8 pad0[0x14];
    Owner *owner;
    u8 pad18[0x8];
    Param *param;
    Model *model;
    u8 pad28[0x474];
    s32 state;
    u8 pad4A0[0x784];
    u8 effect[4];
};

/* Plays an explosion at a random offset and a sound each tick, adding a central blast, dropping items and hiding the
 * puppet when the count reaches zero. */
extern "C" void SkyGenerator_DestructionTimerContinuation_run(s32, s32, Actor *self)
{
    Model *model = self->model;
    Matrix *src = Puppet_getMatrix(model);
    Matrix m;
    __builtin_memcpy(&m, src, 48);

    m.pos = src->pos;
    Vec start = m.pos;
    Vec dir = (Vec)randomDirectionInSpace();
    Vec delta = __builtin_mips5900_vmulf(15, dir, 20.0f, dir);
    m.pos = __builtin_mips5900_vadd(15, start, delta, start);
    Result result;
    Name first;
    first = D_00733060;
    effects_playWithMatrix(&result, &first, &m);
    s128 origin = model->position;
    Name name = D_006D23E0;
    skyGenerator_playSound(&name, origin, 1.0f);
    if (!self->state) {
        name = D_006D2400;
        Name copy = name;
        effects_playWithMatrix(&result, &copy, Puppet_getMatrix(model));
        dropItems(&Puppet_getMatrix(self->model)->pos, 0, self->param->id, 0);
        enemySound_clearHandle(self->effect);
        Puppet_show(model, 0);
        model->state = 0;
        model->flag = false;
        Variables_setNumber(getAreaValues(), self->owner->member, 1);
    }
}
