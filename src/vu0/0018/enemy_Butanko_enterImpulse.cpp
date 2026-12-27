/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
// enemy_Butanko_enterImpulse: starts an attack state. Type 2 probes ahead in a random direction, starts the mover and two effects;
// the other types prepare the hit message and start two effects from the model's joints.
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline Vec asVec(s128 q) { return (Vec)q; }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

struct Row { s128 q; };
struct Matrix {
    Row r[4];
};
/* matching device: writing the stack copy through a union orders it after the owner's loads. */
union Half { char text[16]; s128 q; };
struct Name {
    s128 lo, hi;
    Name(const Name &o) { ((Half *)&lo)->q = o.lo; ((Half *)&hi)->q = o.hi; }
};
struct StepState { const void *table; };
struct Model { u8 pad0[0x40]; s128 pos; };
struct Params {
    u8 pad0[0x1F8];
    f32 accel, unknown, speed;
    u8 pad204[4];
    f32 turn;
};
inline void *operator new(__SIZE_TYPE__, void *p) { return p; }
struct Message {
    s128 direction, position;
    f32 strength;
    s128 key;
    s64 serial;
    Message(s128 direction, s128 position, f32 strength, s128 key, s64 serial)
        : direction(direction), position(position), strength(strength), key(key), serial(serial) {}
};
struct Info { const char *names[5]; };
struct Self {
    Self();
    u8 pad[0x1C];
    Params *params;
    Model *model;
    s32 index;
    u8 pad28[0x380 - 0x28];
    Message message;
    u8 pad3D0[0x80];
    u8 mover[0x5C];
    s32 mode;
    u8 pad4B0[4];
    f32 speed;
    bool active, enabled;
    u8 pad4BA[0xE];
    StepState *handler;
    u8 pad4CC[8];
    u8 steps[0x5E4 - 0x4D4];
    void *item;
    u8 pad5E8[4];
    s32 timer;
    bool flag, pad5F1, playing;
    u8 pad5F3[9];
    StepState *action;
    u8 pad600[8];
    u8 next[0x780 - 0x608];
    s128 hit;
    u8 pad790[0x18];
    s32 type;
    u8 pad7AC[4];
    f32 value;
    u8 pad7B4[0xC];
    bool skip;
    u8 pad7C1[0xCE8 - 0x7C1];
    u8 data[0xD60 - 0xCE8];
    s32 effects[4];
    u8 padD70[0x28];
    Info *info;
};

extern "C" {
extern u8 gameRandom[];
extern u8 enemy_Butanko_ImpulseMoveContinuation_vtable[], enemy_Butanko_ImpulseAnimContinuation_vtable[], enemy_Butanko_ImpulseWanderContinuation_vtable[];
extern StepState D_00732BB8, D_00732BC0, D_00732BC8;
extern s8 D_00732BA0, D_00732BA8, D_00732BB0;
extern s64 D_006A2F28;
extern s128 D_006D1010;
extern Name D_006D0FD0, D_006D0FF0, D_006D1020, D_006D1040, D_006D1060, D_006D1080;
extern u8 D_00732930[], D_007327F0[], D_006D1580[];
s128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
f32 fastSin(f32);
f32 fastCos(f32);
f32 Random_nextFloat(void *);
void enemy_Move_begin(void *, f32, f32, f32);
s32 enemy_ActionMachine_dispatch(void *, s32);
Matrix *Puppet_getMatrix(Model *);
s32 enemyEffect_playWithMatrix(void *, const Name &, const Matrix &, s32);
s128 butanko_findGround(const s128 *);
Name Octaword_fromText(const char *);
void butanko_playSound(const Name &, s128, f32);
void Puppet_getNodeMatrix(Matrix *, Model *, s32);
void Matrix_construct(Matrix *);
void Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void ClutAnimation_setClip(void *, void *);
Matrix Puppet_markMatrixByName(Model *, const Name &);
s32 enemy_Butanko_enterImpulse(Self *self);
}

static inline void rotateY(Matrix &m, f32 a)
{
    Matrix_construct(&m);
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    s128 r0 = m2c_ee_vec4_bits(c, 0.0f, -s, 0.0f), r1 = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = simd_Vector_make(s, 0.0f, c, 0.0f), r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
}

static inline Vec apply(const Matrix &m, Vec p)
{
    Vec t;
    t = __builtin_mips5900_vmulbc(15, asVec(m.r[0].q), p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, asVec(m.r[1].q), p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, asVec(m.r[2].q), p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, asVec(m.r[3].q), p, 8, t);
}

static inline void translation(Matrix &m, s128 delta)
{
    Matrix_construct(&m);
    s128 w = (s128)unit;
    s128 y = m2c_ee_pcpyud(m2c_ee_pcpyud(0, m2c_ee_prot3w(w)), 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    Vec pos;
    pos = __builtin_mips5900_vmove(7, (Vec)delta, pos);
    pos = __builtin_mips5900_vmove(8, unit, pos);
    m.r[0].q = x;
    m.r[1].q = y;
    m.r[3].q = (s128)pos;
    m.r[2].q = z;
}

static inline void select(Self *self, void *entry)
{
    self->item = entry;
    self->timer = 0;
    self->flag = false;
    self->playing = false;
}

s32 enemy_Butanko_enterImpulse(Self *self)
{
    if (!D_00732BA0) {
        D_00732BB8.table = enemy_Butanko_ImpulseMoveContinuation_vtable;
        D_00732BA0 = 1;
    }
    if (!D_00732BA8) {
        D_00732BC0.table = enemy_Butanko_ImpulseAnimContinuation_vtable;
        D_00732BA8 = 1;
    }
    Matrix base, world, offset, effect;
    if (self->type == 2) {
        if (!D_00732BB0) {
            D_00732BC8.table = enemy_Butanko_ImpulseWanderContinuation_vtable;
            D_00732BB0 = 1;
        }
        s128 ahead = m2c_ee_vec4_bits(0.0f, 0.0f, 10.0f, 1.0f);
        rotateY(world, Random_nextFloat(gameRandom) * 6.283185482f);
        base = world;
        Vec sum = add((Vec)self->model->pos, apply(base, (Vec)ahead));
        s128 probe = (s128)sum;
        self->hit = butanko_findGround(&probe);
        Params *p = self->params;
        f32 turn = p->turn * 0.01745329052f;
        self->enabled = true;
        self->mode = 2;
        enemy_Move_begin(self->mover, p->speed * 2.0f, p->accel, turn);
        self->active = false;
        self->speed = 0.5f;
        self->handler = &D_00732BC8;
        enemy_ActionMachine_dispatch(self->steps, 3);
        select(self, D_00732930);
        Puppet_getNodeMatrix(&base, self->model, self->index);
        translation(effect, m2c_ee_vec4_bits(0.0f, 6.2f, -0.7f, 1.0f));
        offset = effect;
        Matrix_construct(&world);
        Matrix_multiply(&world, &base, &offset);
        enemyEffect_playWithMatrix(&self->effects[1], Name(D_006D0FD0), world, 3);
        s128 pos = (s128)self->model->pos;
        butanko_playSound(Octaword_fromText(self->info->names[0]), pos, 1.0f);
        {
            Name joint(D_006D0FF0);
            enemyEffect_playWithMatrix(&self->effects[0], joint, *Puppet_getMatrix(self->model), 3);
        }
        ClutAnimation_setClip(self->data, D_006D1580);
        if (!self->skip)
            self->value = 0.0f;
        self->skip = false;
    } else {
        self->handler = 0;
        enemy_ActionMachine_dispatch(self->steps, 1);
        self->handler = &D_00732BB8;
        s128 pos = self->model->pos;
        butanko_playSound(Octaword_fromText(self->info->names[4]), pos, 1.0f);
        self->message = Message(0, 0, 10.0f, D_006D1010, D_006A2F28++);
        select(self, D_007327F0);
        /* matching device: the joint matrices reuse the slot of the effect matrix. */
        enemyEffect_playWithMatrix(&self->effects[2], Name(D_006D1040),
                      *new (&effect) Matrix(Puppet_markMatrixByName(self->model, Name(D_006D1020))), 3);
        enemyEffect_playWithMatrix(&self->effects[3], Name(D_006D1080),
                      *new (&effect) Matrix(Puppet_markMatrixByName(self->model, Name(D_006D1060))), 3);
    }
    self->action = &D_00732BC0;
    enemy_ActionMachine_dispatch(self->next, 3);
    return 0;
}
