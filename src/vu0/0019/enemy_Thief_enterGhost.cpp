/* matching device: -mvu0-use-vf1-vf31 keeps vector calculations in VU0. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
struct Name { s128 a, b; };
struct Result { s16 index, id; };
struct Param { u8 pad[0x254]; s32 id; };
struct Model_001936D0 {
    u8 pad[0x40];
    s128 position;
    u8 pad50[0x52];
    bool flag;
    u8 padA3;
    s32 state;
};
struct Owner { u8 pad[0x10]; u8 member[4]; };

struct Matrix { s128 rows[4]; Matrix(); };

extern "C" {
void dropItems(Vec *, s32, s32, s32);
void Puppet_show(Model_001936D0 *, s32);
void *getAreaValues();
void Variables_setNumber(void *, void *, s32);
void *enemy_getCenterMarkName();
s32 Puppet_getMarkMatrixByName(Model_001936D0 *, void *, Matrix *);
Result *effects_playAt(Result *, Name *, s128);
s32 thief_playSound(Name *, s128, f32);
void enemy_Thief_dropLoot(void *, s128, s128, s32, u8);
extern const Name D_00732D60, D_006D1A80;
}

/* matching device: use vf0 for the up vector and pack each pair of scalar lanes. */
register Vec vz asm("vf0");
typedef int Words __attribute__((vector_size(16)));
static inline Vec offset(f32 w)
{
    Words xy, zw;
    /* matching device: pack the horizontal and vertical offsets. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(10.0f), "r"(0.0f));
    /* matching device: pack the homogeneous pair in a general register. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(0.0f));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

/* Offsets inferred from model access and the two state updates. */
struct Actor_001936D0 {
    u8 pad0[0x4];
    Owner *owner;
    u8 pad8[0x20];
    Param *param;
    Model_001936D0 *model;
    u8 pad30[0x720];
    bool active, flag;
    u8 pad752[0x2];
    s32 count, extra;
};

/* Plays defeat effects, hides the thief, drops what it collected plus the balance and its normal items, records the
 * defeat in the area variables and has the entity removed. */
extern "C" s32 enemy_Thief_enterGhost(Actor_001936D0 *self)
{
    f32 scale = 1.0f;
    Matrix m;
    Puppet_getMarkMatrixByName(self->model, enemy_getCenterMarkName(), &m);
    Result result;
    Name first = D_00732D60;
    effects_playAt(&result, &first, m.rows[3]);
    s128 origin = self->model->position;
    Name second;
    second = D_006D1A80;
    thief_playSound(&second, origin, scale);
    Puppet_show(self->model, 0);
    self->model->flag = false;
    self->model->state = 0;
    if (self->count) {
        Vec up;
        /* matching device: the two masked operations overwrite all lanes before use. */
        asm("" : "=j"(up));
        up = __builtin_mips5900_vsub(13, vz, vz, up);
        up = __builtin_mips5900_vaddbc(2, vz, vz, 8, up);
        enemy_Thief_dropLoot(self, m.rows[3], (s128)up, self->count + self->extra, 0);
    }
    Vec pos = __builtin_mips5900_vadd(15, (Vec)m.rows[3], offset(scale), (Vec)m.rows[3]);
    /* matching device: form the position pointer before setting the remaining arguments. */
    Vec *arg = &pos;
    dropItems(arg, 0, self->param->id, 0);
    self->flag = false;
    Variables_setNumber(getAreaValues(), self->owner->member, 1);
    self->active = false;
    return 0;
}
