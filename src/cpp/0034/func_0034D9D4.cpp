#include "common.h"

namespace {

/* Layouts inferred from the field accesses below. */
struct Item {
    u8 pad[0x70];
    s32 type;
};
struct Group {
    u8 pad[4];
    Item **items;
    s32 count;
    u8 padC[0x10];
    s32 index;
};
struct Body {
    u8 pad[0x3D0];
    u8 sound[0x3C];
    Group *group;
    u8 pad410[0x42C];
    f32 weight;
};
struct Event {
    f32 time;
    s32 motion;
};
struct Action {
    u8 pad[0x20];
    Body *body;
    u8 pad24[0x3C];
    f32 spread, tilt, angle;
    u8 pad6C[0x30];
    f32 ratio;
    s32 stage;
    f32 first, last, hit, turns, total, left;
    u8 padBC[4];
    const char *effect;
    const Event *event;
    u8 padC8[0xB8];
    s32 kind;
};
static inline s32 level(Body *body)
{
    f32 weight = body->weight;
    if (weight >= 1.5f)
        return weight < 2.0f ? 1 : 0;
    return 2;
}
/* One row of motions per hit kind, one column per variation. */
struct Motions { s32 id[5][4]; };

}

extern "C" {
extern u32 D_00698E48;
extern f32 D_00635488;
extern const char D_00712C88[];
extern const Event D_00697C80[];
extern const Motions D_00712C38;
f32 func_0036F548(void *, f32, f32);
s32 func_0036F508(void *, s32, s32);
void func_00168968(f32, f32, f32);
s32 func_00352868(void *);
s32 func_00221668(s32);
s32 func_0034AB70();
s32 func_00350988();
void func_003497A8(void *, s32);

#ifdef VERSION_SCPS_15096
/* The older code draws its random numbers from the VU0 generator, inline. */
typedef float VuFloats __attribute__((vector_size(16)));
static inline f32 Random(f32 low, f32 high)
{
    /* matching device: this file has no VU0 registers to allocate, so the two registers are named. */
    register VuFloats one asm("vf0");
    register VuFloats r asm("vf1");
    f32 x;
    /* matching device: the draw changes the generator, so nothing may move across it. */
    asm volatile("vrnext.x %0,R" : "=j"(r));
    r = __builtin_mips5900_vsubbc(1, r, one, 8, r);
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(r));
    return x * (high - low) + low;
}
#endif

void func_0034D9D4(Action *self)
{
#ifdef VERSION_SCPS_15096
    self->total = Random(50.0f, 54.0f) * D_00635488;
#else
    self->total = func_0036F548(&D_00698E48, 50.0f, 54.0f) * D_00635488;
#endif
    self->ratio = 0.22f;
#ifdef VERSION_SCPS_15096
    self->turns = Random(5.23598671f, 6.63225031f);
#else
    self->turns = func_0036F548(&D_00698E48, 5.23598671f, 6.63225031f);
#endif
    self->angle = 30.0f;
#ifdef VERSION_SCPS_15096
    self->tilt = Random(-10.0f, 30.0f);
    self->spread = Random(40.0f, 70.0f);
#else
    self->tilt = func_0036F548(&D_00698E48, -10.0f, 30.0f);
    self->spread = func_0036F548(&D_00698E48, 40.0f, 70.0f);
#endif
    f32 a = func_0036F548(&D_00698E48, 0.2f, 0.6f);
    f32 b = func_0036F548(&D_00698E48, -5.0f, 10.0f);
    f32 c = func_0036F548(&D_00698E48, -5.0f, 2.0f);
    func_00168968(a, b, c);
    self->left = self->total;
#ifdef VERSION_SCPS_15096
    self->first = Random(0.57f, 0.999f);
    self->last = Random(0.4f, 0.48f);
    self->hit = Random(0.08f, 0.12f);
#else
    self->first = func_0036F548(&D_00698E48, 0.57f, 0.999f);
    self->last = func_0036F548(&D_00698E48, 0.4f, 0.48f);
    self->hit = func_0036F548(&D_00698E48, 0.08f, 0.12f);
#endif
    Body *body = self->body;
    self->stage = 0;
    self->effect = D_00712C88;
    self->event = D_00697C80;
    if (func_00221668(func_00352868(body->group->items[body->group->index]))) {
#ifdef VERSION_SCPS_15096
        func_003497A8(body->sound, 32);
#else
        func_003497A8(body->sound, 33);
#endif
        return;
    }
    Motions motions = D_00712C38;
    bool strong = !func_0034AB70() && self->kind == 2;
    s32 row;
    if (self->kind == 3) {
        row = 4;
    } else if (strong) {
        row = 3;
    } else {
        row = level(body);
    }
    s32 pick = func_0036F508(&D_00698E48, 0, 4);
    s32 column = func_00350988() != 5 ? pick : -1;
    if (column >= 0)
        func_003497A8(body->sound, motions.id[row][column]);
}
}
