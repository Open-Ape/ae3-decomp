/* matching device: -mvu0-use-vf1-vf31 for the rotated target position. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

static inline Vec F(u128 a) { return (Vec)a; }

struct Vec4 { u128 q; };
struct Matrix {
    Vec4 r[4];
    Matrix();
};

/* Layouts inferred from the motion setup and the animation lookups. */
struct Table {
    u8 pad[0x38];
    void **entries;
    s32 size;
    void *get(s32 i) const { return i < size ? entries[i] : 0; }
};
struct Body {
    u8 pad[0x40];
    s128 position;
};
struct Header {
    u8 pad[0x1C0];
    f32 radius;
    u8 pad1C4[0x21C - 0x1C4];
    f32 angle, rate;
    f32 boost, limit, reach, speed;
    u8 pad234[4];
    f32 turn;
    u8 pad23C[0x258 - 0x23C];
    s32 fixed;
};
struct Handler { const void *vt; };
struct Motion {
    void *vt;
    Body *body;
    u8 pad08[0x3C];
    f32 limit;
    u8 pad48[0x14];
    s32 mode;
    f32 elapsed;
    f32 duration;
    bool flag, enabled;
};
struct State {
    void *vt;
    Body *body;
    u8 data[0x18];
    void *item;
    s32 timer;
    bool flag, pad29, active;
    void set(void *value)
    {
        item = value;
        timer = 0;
        flag = false;
        active = true;
    }
};
struct Sweep {
    f32 angle, rate, limit, radius;
    bool loose;
};
struct Self {
    u8 pad[0x30];
    Header *header;
    Body *body;
    u8 pad38[0x90 - 0x38];
    Table *table;
    u8 pad94[0x4C0 - 0x94];
    Motion motion;
    u8 pad52C[0x538 - 0x52C];
    Handler *handler;
    u8 pad53C[8];
    u8 steps[0x638 - 0x544];
    State state;
    u8 pad664[8];
    Handler *action;
    u8 pad670[8];
    u8 nextSteps[0x7AC - 0x678];
    Sweep sweep;
    u8 pad7C0[0x7CC - 0x7C0];
    void *current;
    bool swept;
    u8 pad7D1[3];
    u8 buffer[0x800 - 0x7D4];
    s128 target;
    u8 pad810[0x829 - 0x810];
    bool alternate;
};

extern "C" {
extern const void *D_006A6260;
extern s8 D_00731FC0;
extern Handler D_00731FC8;
extern s32 D_00698E48;
s32 func_0018B5E8(void *, s32);
s128 func_0016F584(const s128 *);
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
f32 func_0036F4D4(void *);
void func_0017E988(Motion *, f32, f32, f32);
}

static inline Vec Apply(const Matrix &m, Vec p)
{
    Vec t = p;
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
    u128 r0 = m2c_ee_vec4_bits(c, 0.0f, -s, 0.0f);
    u128 r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    u128 r2 = func_0044BD3C(s, 0.0f, c, 0.0f);
    u128 r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

/* Alternates between animation 23 and a move to a random point around the body. */
extern "C" s32 func_001710A8(Self *self)
{
    if (!D_00731FC0) {
        D_00731FC8.vt = &D_006A6260;
        D_00731FC0 = 1;
    }
    Header *header = self->header;
    f32 radius = header->radius;
    f32 angle = header->angle * 0.0174532905f;
    bool loose = header->fixed == 0;
    self->sweep.rate = header->rate;
    self->sweep.limit = 40.0f;
    self->sweep.loose = loose;
    self->swept = false;
    self->sweep.angle = angle;
    self->sweep.radius = radius;
    self->current = self->buffer;
    if (self->alternate && self->table->get(23)) {
        self->state.set(self->table->get(23));
        self->action = &D_00731FC8;
        func_0018B5E8(self->nextSteps, 3);
        self->handler = 0;
        func_0018B5E8(self->steps, 1);
    } else {
        u128 ahead = m2c_ee_vec4_bits(0.0f, 0.0f, header->reach, 1.0f);
        f32 turn = func_0036F4D4(&D_00698E48) * 6.2831855f;
        Matrix m = RotY(turn);
        s128 point = (s128)__builtin_mips5900_vadd(15, (Vec)self->body->position, Apply(m, F(ahead)),
                                                         (Vec)self->body->position);
        self->target = func_0016F584(&point);
        Header *next = self->header;
        self->motion.body = self->body;
        self->motion.mode = 2;
        self->motion.enabled = true;
        func_0017E988(&self->motion, next->speed, next->boost, next->turn * 0.0174532905f);
        self->motion.limit = self->header->limit;
        self->motion.flag = true;
        self->motion.duration = 0.0f;
        self->handler = &D_00731FC8;
        func_0018B5E8(self->steps, 3);
        if (!self->table->get(3))
            self->state.set(self->table->get(2));
        else
            self->state.set(self->table->get(3));
        self->action = 0;
        func_0018B5E8(self->nextSteps, 3);
    }
    self->alternate = !self->alternate;
    return 0;
}
