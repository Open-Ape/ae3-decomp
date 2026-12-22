#include "common.h"
/* matching device: this folder has no VU0 registers to allocate; the draws of the Japanese version name theirs. */
#define RANDOM_RANGE_REGISTER "vf1"
#include "random_range.h"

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
extern f32 D_00635488;
extern const char D_00712C88[];
extern const Event D_00697C80[];
extern const Motions D_00712C38;
void func_00168968(f32, f32, f32);
s32 func_00352868(void *);
s32 func_00221668(s32);
s32 func_0034AB70();
s32 func_00350988();
void func_003497A8(void *, s32);

/* A line of the player's voice. The later versions have one more line before it in the table. */
#ifdef VERSION_SCPS_15096
enum { VOICE_LINE = 32 };
#else
enum { VOICE_LINE = 33 };
#endif

void func_0034D9D4(Action *self)
{
    self->total = randomRange(50.0f, 54.0f) * D_00635488;
    self->ratio = 0.22f;
    self->turns = randomRange(5.23598671f, 6.63225031f);
    self->angle = 30.0f;
    self->tilt = randomRange(-10.0f, 30.0f);
    self->spread = randomRange(40.0f, 70.0f);
    /* These three come from the shared function in all versions. */
    f32 a = func_0036F548(&D_00698E48, 0.2f, 0.6f);
    f32 b = func_0036F548(&D_00698E48, -5.0f, 10.0f);
    f32 c = func_0036F548(&D_00698E48, -5.0f, 2.0f);
    func_00168968(a, b, c);
    self->left = self->total;
    self->first = randomRange(0.57f, 0.999f);
    self->last = randomRange(0.4f, 0.48f);
    self->hit = randomRange(0.08f, 0.12f);
    Body *body = self->body;
    self->stage = 0;
    self->effect = D_00712C88;
    self->event = D_00697C80;
    if (func_00221668(func_00352868(body->group->items[body->group->index]))) {
        func_003497A8(body->sound, VOICE_LINE);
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
