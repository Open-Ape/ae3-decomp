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
extern u8 D_00698E48[];

extern "C" {
u128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
f32 func_0036F4D4(void *);
void func_0017E988(void *, f32, f32, f32);
s32 func_0018B5E8(void *, s32);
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
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = m2c_ee_vec4_bits(c, 0.0f, -s, 0.0f), r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = func_0044BD3C(s, 0.0f, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

/* matching device: VU0's homogeneous origin. */
register v4sf unit asm("vf0");
struct Name { u128 a, b; };
extern "C" void *func_00275FF8(Model *);
extern "C" s32 func_0018BEDC(void *, const Name &, void *, s32);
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
extern "C" void func_0028552C(Results *, s128, f32, void *, u8);
extern "C" int func_00207694(s32, void *);
extern "C" v4sf func_002076BC(void *);
extern "C" void func_0044BE94(Results *);
extern "C" u128 func_00190900(const v4sf *);
extern const Name D_006D19D0;
extern s8 D_00732EF0, D_00732EF8;
extern StepState D_00732F00, D_00732F08;
extern u8 D_006AAF28[], D_006AAF18[];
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
extern "C" int func_00192C9C(Self *self)
{
    if (!D_00732EF0) {
        D_00732F00.table = D_006AAF28;
        D_00732EF0 = 1;
    }
    if (!D_00732EF8) {
        D_00732F08.table = D_006AAF18;
        D_00732EF8 = 1;
    }
    u128 v = m2c_ee_vec4_bits(0.0f, 0.0f, 20.0f, 1.0f);
    Matrix m = RotY(func_0036F4D4(D_00698E48) * 6.283185482f);
    Results hits;
    Name name;
    v4sf probe = __builtin_mips5900_vadd(15, self->model->f40, Apply(m, F(v)), self->model->f40);
    self->hit = func_00190900(&probe);
    Params *p = self->params;
    f32 angle = p->turn * 0.01745329052f;
    self->enabled = true;
    self->mode = 2;
    func_0017E988(self->mover, p->speed * 2.0f, p->accel, angle);
    self->active = false;
    self->handler = &D_00732F00;
    func_0018B5E8(self->steps, 3);
    State *state = &self->state;
    state->item = self->table->get(4);
    state->active = true;
    state->flag = false;
    state->timer = 0;
    self->action = 0;
    func_0018B5E8(self->next, 3);
    self->value = 1;
    self->end = 3.0f;
    self->start = 3.0f;
    self->stage = &D_00732F08;
    func_0018B5E8(self->stageSteps, 3);
    self->flag = false;
    func_0028552C(&hits, (s128)self->center, 100.0f, self->owner, 1);
    u128 sum = (u128)unit;
    int count = 0;
    for (int i = 0; i < hits.count; ++i) {
        /* matching device: put the scaled index first in the EE address addition. */
        Entry *e = (Entry *)(i * sizeof(Entry) + (u32)hits.items);
        int kind = func_00207694(e->type, e->object);
        bool take = false;
        switch (kind) {
        case 0: take = self->kind == 0; break;
        case 10: take = self->kind == 1; break;
        case 9: take = self->kind == 2; break;
        }
        if (take) {
            ++count;
            v4sf pos = func_002076BC(hits.items[i].object);
            sum = (u128)__builtin_mips5900_vadd(15, (v4sf)sum, pos, pos);
        }
    }
    if (count)
        self->center = __builtin_mips5900_vmulf(15, (v4sf)sum, 1.0f / count, (v4sf)sum);
    name = D_006D19D0;
    func_0018BEDC(self->effect, name, func_00275FF8(self->model), 1);
    func_0044BE94(&hits);
    return 0;
}
