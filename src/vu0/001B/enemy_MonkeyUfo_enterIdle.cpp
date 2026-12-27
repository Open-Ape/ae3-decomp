/* matching device: -mvu0-use-vf1-vf31 enables VU0 register allocation. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

struct Name { s128 lo, hi; };

/* Reads the packed row into a vector register. */
struct Row {
    u128 q;
    Vec get() const { u128 t = q; return (Vec)t; }
};
struct Matrix {
    Row x, y, z, pos;
    Matrix();
};
struct Table {
    u8 pad[0x38];
    void **entries;
    s32 count;
    void *get(s32 i) const { return i >= 0 && i < count ? entries[i] : 0; }
};

struct Handler { const void *table; };

/* Layouts inferred from the turn, the two step counters and the clip start. */
struct Model { u8 pad[0x40]; s128 position; Vec direction; };
struct State {
    u8 pad[0x20];
    void *item;
    s32 timer;
    bool flag, pad29, active;
};
struct Actor {
    u8 pad[0x24];
    Model *model;
    u8 pad28[0x48];
    Table *clips;
    u8 pad74[0x4EC];
    u8 turn[0x48];
    Handler *handler;
    u8 turnSteps[0xC];
    State state;
    u8 pad5E4[8];
    s32 count;
    u8 pad5F0[8];
    u8 steps[0x1354];
    u8 sound[4];
};

extern "C" {
extern const void *enemy_MonkeyUfo_IdleLookAtContinuation_vtable;
extern s8 D_00735070;
extern Handler D_00735078;
extern s32 D_006D51F0[];
extern f32 D_006D51C0[];
extern const Name D_006D4D00;
s32 sufo_pickByWeight(s32 *, s32);
f32 fastSin(f32);
f32 fastCos(f32);
s128 simd_Vector_make(f32, f32, f32, f32);
s32 enemy_ActionMachine_dispatch(void *, s32);
void enemy_LookAt_begin(void *, const Vec *, f32);
void enemySound_playAt(void *, const Name *, const s128 *, f32);
void Matrix_construct(Matrix *);
}

inline Matrix::Matrix() { Matrix_construct(this); }

static inline Vec transform(const Matrix &m, Vec p)
{
    Vec t = p;
    t = __builtin_mips5900_vmulbc(15, m.x.get(), p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.y.get(), p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.z.get(), p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, m.pos.get(), p, 8, t);
}

static inline u128 pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: form the two pairs in integer registers before the final vector pack. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* A rotation about Y by one of the table fractions of a half turn. */
static inline Matrix tableTurn(s32 pick, f32 one)
{
    f32 angle = D_006D51C0[pick] * 3.1415927f;
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = pack(c, 0.0f, -s, 0.0f);
    u128 y = (u128)simd_Vector_make(0.0f, one, 0.0f, 0.0f);
    u128 z = (u128)simd_Vector_make(s, 0.0f, c, 0.0f);
    u128 pos = (u128)simd_Vector_make(0.0f, 0.0f, 0.0f, one);
    m.x.q = x;
    m.y.q = y;
    m.z.q = z;
    m.pos.q = pos;
    return Matrix(m);
}

/* Turns by a random table angle, then starts clip 2 and its sound. */
extern "C" s32 enemy_MonkeyUfo_enterIdle(Actor *self)
{
    if (!D_00735070) {
        D_00735078.table = &enemy_MonkeyUfo_IdleLookAtContinuation_vtable;
        D_00735070 = 1;
    }
    /* matching device: name the constant so it is loaded before the table index is chosen. */
    f32 one = 1.0f;
    Matrix turn = tableTurn(sufo_pickByWeight(D_006D51F0, 8), one);
    Vec direction = transform(turn, self->model->direction);
    enemy_ActionMachine_dispatch(self->turnSteps, 1);
    enemy_LookAt_begin(self->turn, &direction, 10.0f);
    self->handler = &D_00735078;
    enemy_ActionMachine_dispatch(self->turnSteps, 3);
    State *state = &self->state;
    state->item = self->clips->get(2);
    state->timer = 0;
    state->active = true;
    state->flag = false;
    self->count = 0;
    enemy_ActionMachine_dispatch(self->steps, 3);
    s128 position = self->model->position;
    const s128 *where = &position;
    Name name;
    name = D_006D4D00;
    enemySound_playAt(self->sound, &name, where, 1.0f);
    return 0;
}
