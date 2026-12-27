/* matching device: -mvu0-use-vf1-vf31 enables VU0 register allocation; -fno-expensive-optimizations keeps
   the snprintf argument order. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct Matrix { s128 x, y, z, pos; };
/* matching device: the direction is stored as a plain quadword, so the parent load can pass it. */
struct Placement { s128 scale; u128 facing; };

/* Layouts inferred from the rider model, the seat matrix and the two status bytes. */
struct Model {
    u8 pad[0x40];
    s128 position;
    u8 pad50[0x30];
    s128 scale;
    u8 pad90[0x12];
    bool flagA2;
    u8 padA3;
    s32 timer;
};
struct Rider { u8 pad[8]; Model *model; };
struct Actor {
    u8 pad[0x10];
    u8 motion[4];
    void *parent;
    u8 pad18[0x30];
    Model *model;
    u8 pad4C[0x7D0 - 0x4C];
    bool ridden, moving, pad7D2, active;
    u8 pad7D4[0xAA0 - 0x7D4];
    Name firstName, secondName;
    u8 task[0x10];
    Rider rider;
};
struct Self { void *unused; Actor *actor; };

extern "C" {
extern const Name D_00734250;
const char *stage_getAreaName();
s32 snprintf(char *, u32, const char *, ...);
void *getGameValues();
void Octaword_fromText(Name *, const char *);
s32 Variables_getNumber(void *, const Name &);
/* matching device: the definition returns s32 and types the fifth argument as a quadword pointer. */
bool enemy_MonkeyRider_initialize(Rider *, void *, const Name *, const Name *, const Name *, const u128 *, const s128 *, s32);
s32 monkey_rider_Machine_dispatch(void *, s32);
void enemy_MonkeyRider_dismount(Rider *);
void enemy_MonkeyRobot_show(void *, s32);
/* matching device: the definition returns s32, which is not used here. */
void Puppet_setMatrix(Model *, const Matrix *);
void Matrix_construct(Matrix *);
}

static inline s128 rotateLanes(s128 a) { return (s128)__builtin_mips5900_prot3w((Words)a); }
static inline s128 upperHalves(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyud((Pair)a, (Pair)b); }

/* Builds the identity in a scratch matrix and copies it out. */
static inline void setIdentity(Matrix &m, Matrix &out)
{
    Matrix_construct(&m);
    s128 zero = 0;
    s128 pos = upperHalves(zero, rotateLanes((s128)unit));
    s128 y = upperHalves(pos, zero);
    s128 x = rotateLanes(y);
    s128 z = rotateLanes(x);
    m.pos = pos;
    m.y = y;
    m.x = x;
    m.z = z;
    out = m;
}

static inline Vec forward()
{
    Vec v;
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    v = __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
    return v;
}

/* Loads the ridden model by name; a known model waits, a new one is placed on the seat at once. */
extern "C" void enemy_MonkeyRobotEnemyPart_start(Self *self)
{
    Matrix frame, seat;
    Name name;
    char path[32];
    snprintf(path, sizeof(path), "monkeyrobot_%s", stage_getAreaName());
    /* matching device: the empty loop keeps the name address below the snprintf call. */
    while (0) {}
    Name *key = &name;
    void *db = getGameValues();
    Octaword_fromText(key, path);
    u8 known = Variables_getNumber(db, *key);
    Actor *actor = self->actor;
    Placement place;
    place.scale = actor->model->scale;
    Vec facing = forward();
    place.facing = (u128)facing;
    actor->ridden = enemy_MonkeyRider_initialize(&actor->rider, actor->parent, &actor->firstName,
        known ? &actor->secondName : &actor->firstName, &D_00734250, &place.facing, &place.scale, 0);
    if (self->actor->ridden && !known) {
        monkey_rider_Machine_dispatch(self->actor->task, 2);
        return;
    }
    if (self->actor->ridden) {
        setIdentity(frame, seat);
        seat.pos = self->actor->model->position;
        Puppet_setMatrix(self->actor->rider.model, &seat);
        enemy_MonkeyRider_dismount(&self->actor->rider);
    }
    self->actor->active = true;
    self->actor->moving = false;
    enemy_MonkeyRobot_show(self->actor->motion, 0);
    Model *model = self->actor->model;
    model->timer = 0;
    model->flagA2 = false;
}
