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

extern u8 ShieldRobot_IdleMoveContinuation_vtable[];
extern s8 D_00733FF0;
extern StepState D_00733FF8;

struct Model {
    u8 pad0[0x40];
    v4sf f40;
};

struct Params {
    u8 pad0[0x1C0];
    f32 f1C0;
    u8 pad1C4[0x58];
    f32 f21C;
    f32 f220;
    f32 f224;
    f32 f228;
    f32 f22C;
    f32 f230;
    u8 pad234[4];
    f32 f238;
    u8 pad23C[0x1C];
    s32 f258;
};

struct Anim {
    u8 pad0[0x38];
    s32 *f38;
    s32 f3C;
    s32 Get(s32 i) { return i < f3C ? f38[i] : 0; }
};

struct Name { s128 a, b; };
extern const Name D_006D33F0;
extern "C" s32 enemySound_playAt(s32 *, Name *, s128 *, f32);
struct Self {
    u8 pad[0xC];
    Params *params;
    Model *model;
    u8 padBody[0x70 - 0x14];
    Anim *anim;
    u8 padAnim[0x3E0 - 0x74];
    u8 mover[4];
    Model *body;
    u8 pad3E8[0x3C];
    f32 value;
    u8 pad428[0x14];
    s32 mode;
    u8 pad440[4];
    f32 speed;
    u8 flag;
    bool enabled;
    u8 pad44A[0xE];
    StepState *handler;
    u8 pad45C[8];
    u8 steps[0x654 - 0x464];
    f32 angle, x, y, z;
    bool state;
    u8 padState[0xF];
    u8 *current;
    bool active;
    u8 padActive[3];
    u8 next[0x6A0 - 0x67C];
    u128 hit;
    u8 pad6B0[0x1C];
    s32 substate;
    u8 pad6D0[0x14];
    f32 turn;
    u8 pad6E8[0xCD0 - 0x6E8];
    s32 handle;
};

extern u8 gameRandom[];

extern "C" {
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
f32 fastSin(f32);
f32 fastCos(f32);
f32 Random_nextFloat(void *);
u128 shieldRobot_findGround(v4sf *);
void enemy_Move_begin(void *, f32, f32, f32);
s32 enemy_ActionMachine_dispatch(void *, s32);
void Puppet_play(Model *, s32, s32, s32);
s32 ShieldRobot_enterIdle(Self *self);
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

/* Starts the movement sound, configures sight and moves toward a randomly chosen, vertically probed destination while
 * idle. */
s32 ShieldRobot_enterIdle(Self *self)
{
    if (!D_00733FF0) {
        D_00733FF8.table = ShieldRobot_IdleMoveContinuation_vtable;
        D_00733FF0 = 1;
    }
    s128 position;
    Name name;
    position = (s128)self->model->f40;
    s128 *pos = &position;
    name = D_006D33F0;
    enemySound_playAt(&self->handle, &name, pos, 1.0f);
    Params *p = self->params;
    self->current = self->next;
    f32 angle = p->f21C * 0.01745329052f;
    bool flag = p->f258 == 0;
    f32 z = p->f1C0;
    self->x = p->f220;
    self->y = 40.0f;
    self->angle = angle;
    self->z = z;
    self->state = flag;
    self->active = false;
    u128 v = m2c_ee_vec4_bits(0.0f, 0.0f, p->f22C, 1.0f);
    Matrix m = RotY(Random_nextFloat(gameRandom) * 6.283185482f);
    v4sf w = __builtin_mips5900_vadd(15, self->model->f40, Apply(m, F(v)), self->model->f40);
    self->hit = shieldRobot_findGround(&w);
    Params *q = self->params;
    self->body = self->model;
    self->mode = 2;
    self->enabled = true;
    enemy_Move_begin(self->mover, q->f230, q->f224, q->f238 * 0.01745329052f);
    self->speed = 0.0f;
    self->flag = 1;
    self->handler = &D_00733FF8;
    enemy_ActionMachine_dispatch(self->steps, 3);
    Puppet_play(self->model, self->anim->Get(3), 0, 0);
    self->substate = 0;
    self->turn = 3.141592741f;
    return 0;
}
