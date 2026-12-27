/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for this instruction order. */
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((vector_size(16)));
static inline v4sf F(u128 a) { return (v4sf)a; }

struct Vec4 {
    u128 q;
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

/* Layouts inferred from the motion setup and animation table lookups. */
struct StepState {
    void *table;
};

struct Model {
    u8 pad0[0x40];
    v4sf f40;
};

struct Params {
    u8 pad0[0x1F8];
    f32 accel, unknown, speed;
    u8 pad204[4];
    f32 turn;
};
extern u8 gameRandom[];

extern "C" {
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
f32 fastSin(f32);
f32 fastCos(f32);
f32 Random_nextFloat(void *);
void enemy_Move_begin(void *, f32, f32, f32);
s32 enemy_ActionMachine_dispatch(void *, s32);
}

static inline v4sf Apply(const Matrix &m, v4sf p)
{
    v4sf t = p;
    t = __builtin_mips5900_vmulbc(15, F(m.r[0].q), p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[1].q), p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[2].q), p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, F(m.r[3].q), p, 8, t);
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = m2c_ee_vec4_bits(c, 0.0f, -s, 0.0f), r1 = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = simd_Vector_make(s, 0.0f, c, 0.0f), r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

/* matching device: VU0's homogeneous origin. */
register v4sf unit asm("vf0");
struct Name { u128 a, b; };
extern "C" void *Puppet_getMatrix(Model *);
extern "C" s32 enemyEffect_playWithMatrix(void *, const Name &, void *, s32);
struct Table {
    u8 pad[0x38];
    void **entries;
    int size;
    void *get(int i) const { return i < size ? entries[i] : 0; }
};
struct State {
    u8 pad[0x20];
    void *item;
    s32 timer;
    bool flag, pad29, active;
};

struct Entry {s32 type; void *object;};
struct Results {Entry *items; s32 count; u8 pad[8];};
extern "C" void FoundObjects_constructInSphere(Results *, s128, f32, void *, u8);
extern "C" int chipItems_getKind(s32, void *);
extern "C" v4sf chipItems_getPosition(void *);
extern "C" void EntityHitList_destruct(Results *);
extern "C" u128 thief_findGround(const v4sf *);
extern const Name D_006D19D0;
extern s8 D_00732EF0, D_00732EF8;
extern StepState D_00732F00, D_00732F08;
extern u8 enemy_Thief_CollectionMoveContinuation_vtable[], enemy_Thief_CollectionTimerContinuation_vtable[];
struct Self {
    u8 pad[4];
    void *owner;
    u8 pad8[0x20];
    Params *params;
    Model *model;
    u8 pad30[0x70];
    Table *table;
    u8 padA4[0x3FC - 0xA4];
    bool flag;
    u8 pad3FD[0x23];
    u8 mover[0x5C];
    s32 mode;
    u8 pad480[8];
    bool active, enabled;
    u8 pad48A[0xE];
    StepState *handler;
    u8 pad49C[8];
    u8 steps[0x598 - 0x4A4];
    State state;
    u8 pad5C4[8];
    StepState *action;
    u8 pad5D0[8];
    u8 next[0x690 - 0x5D8];
    f32 start, end;
    s32 value;
    u8 pad69C[8];
    StepState *stage;
    u8 stageSteps[0x700 - 0x6A8];
    u128 hit;
    u8 pad710[0x10];
    v4sf center;
    u8 pad730[8];
    s32 kind;
    u8 pad73C[0x904 - 0x73C];
    u8 effect[4];
};
/* Starts a three-second collection run and, if matching items are found within 100 units, uses their average position
 * as the collection center. */
extern "C" int enemy_Thief_enterCollection(Self *self)
{
    if (!D_00732EF0) {
        D_00732F00.table = enemy_Thief_CollectionMoveContinuation_vtable;
        D_00732EF0 = 1;
    }
    if (!D_00732EF8) {
        D_00732F08.table = enemy_Thief_CollectionTimerContinuation_vtable;
        D_00732EF8 = 1;
    }
    u128 v = m2c_ee_vec4_bits(0.0f, 0.0f, 20.0f, 1.0f);
    Matrix m = RotY(Random_nextFloat(gameRandom) * 6.283185482f);
    Results hits;
    Name name;
    v4sf probe = __builtin_mips5900_vadd(15, self->model->f40, Apply(m, F(v)), self->model->f40);
    self->hit = thief_findGround(&probe);
    Params *p = self->params;
    f32 angle = p->turn * 0.01745329052f;
    self->enabled = true;
    self->mode = 2;
    enemy_Move_begin(self->mover, p->speed * 2.0f, p->accel, angle);
    self->active = false;
    self->handler = &D_00732F00;
    enemy_ActionMachine_dispatch(self->steps, 3);
    State *state = &self->state;
    state->item = self->table->get(4);
    state->active = true;
    state->flag = false;
    state->timer = 0;
    self->action = 0;
    enemy_ActionMachine_dispatch(self->next, 3);
    self->value = 1;
    self->end = 3.0f;
    self->start = 3.0f;
    self->stage = &D_00732F08;
    enemy_ActionMachine_dispatch(self->stageSteps, 3);
    self->flag = false;
    FoundObjects_constructInSphere(&hits, (s128)self->center, 100.0f, self->owner, 1);
    u128 sum = (u128)unit;
    int count = 0;
    for (int i = 0; i < hits.count; ++i) {
        /* matching device: put the scaled index first in the EE address addition. */
        Entry *e = (Entry *)(i * sizeof(Entry) + (u32)hits.items);
        int kind = chipItems_getKind(e->type, e->object);
        bool take = false;
        switch (kind) {
        case 0: take = self->kind == 0; break;
        case 10: take = self->kind == 1; break;
        case 9: take = self->kind == 2; break;
        }
        if (take) {
            ++count;
            v4sf pos = chipItems_getPosition(hits.items[i].object);
            sum = (u128)__builtin_mips5900_vadd(15, (v4sf)sum, pos, pos);
        }
    }
    if (count)
        self->center = __builtin_mips5900_vmulf(15, (v4sf)sum, 1.0f / count, (v4sf)sum);
    name = D_006D19D0;
    enemyEffect_playWithMatrix(self->effect, name, Puppet_getMatrix(self->model), 1);
    EntityHitList_destruct(&hits);
    return 0;
}
