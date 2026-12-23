/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector builtins. */
// func_00484CF4: step of a boss state machine. State 0 finds the angle from the facing of a model joint to the wanted
// direction and starts a turn or a straight run; the others brake, wait for an animation or time out. Field names are
// inferred from their use.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 is the constant vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

static inline s128 Q(v4sf a) { return (s128)a; }
static inline v4sf F(s128 a) { return (v4sf)a; }

static inline s128 MakeVec(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: each inner pack takes the low words of two scalar inputs. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

static inline v4sf Add(v4sf a, v4sf b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline v4sf Sub(v4sf a, v4sf b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline v4sf Normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

/* The vector with its height set to zero. */
static inline s128 Flat(s128 v)
{
    s128 xy;
    /* matching device: put zero over the y lane and keep x. */
    __asm__("pextlw %0,%1,%2" : "=r"(xy) : "r"(0.0f), "r"(v));
    return (s128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), (v2di)xy);
}

extern "C" void func_00441F40(void *);
struct Matrix {
    s128 row[4];
};

static inline v4sf Transform(const Matrix &m, v4sf v)
{
    v4sf acc = __builtin_mips5900_vmulbc(15, F(m.row[0]), v, 1, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, F(m.row[1]), v, 2, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, F(m.row[2]), v, 4, v);
    return __builtin_mips5900_vmaddbc(15, acc, F(m.row[3]), v, 8, v);
}

struct Name {
    s128 a, b;
    Name(const char *text);
};
struct Model { u8 pad[0xFC]; void *motion; };
struct Node { u8 pad[0x50]; Matrix matrix; };
struct Boss;
struct Methods { void *slot[11]; Matrix (*transform)(Boss *); };
struct Boss {
    Methods *methods;
    u8 pad4[0x58];
    s32 next, state;
    u8 pad64[8];
    f32 timer, duration;
    s32 count;
    bool locked;
    u8 pad79[2];
    bool active;
    f32 delay;
    u8 pad80[0x60];
    void *model;
    u8 padE4[12];
    s128 position, direction;
    u8 pad110[16];
    f32 dt;
    u8 pad124[0x1C];
    f32 left;
    u8 pad144[0x1C];
    f32 right;
    u8 pad164[0x2C];
    Node *node;
    u8 event[0x54];
    bool started;
    u8 pad1E9[0x37];
    f32 rest;
    u8 pad224[0x70C];
    u8 sound930[0xE0], effect[0xE0], soundAF0[0xD50], sound1840[0x80], sound18C0[0x990], shield[0x40];
    s128 wanted;
};

extern "C" {
extern const char D_006C1378[], D_006C1380[], D_006C13A0[], D_006C13C0[], D_006C13E0[], D_006C1790[];
void func_001043E8(Boss *, s32, u8);
static inline void SetNext(Boss *self, s32 next, bool reset = true) { func_001043E8(self, next, reset); }
void func_00104434(Boss *, s32);
void func_00104470(Boss *, s32);
f32 func_001044B8(Boss *, s32);
f32 func_00106E84(s128, s128);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010CD14(void *);
void func_0010CD64(void *, f32);
/* matching device: the definition takes the matrix by value; the caller passes the address of its own copy. */
void func_0010D0CC(void *, const Matrix *);
bool func_0010E7F0(void *, const char *);
void func_0010EFE0(void *, const char *);
/* matching device: the definition takes the second argument as a plain word; the call passes a name. */
void func_0010F1B0(void *, const char *);
Model *func_0010F894(void *);
void func_0020C0F8(f32, f32, f32, f32);
void func_0020D244(s128, s128, f32, f32);
void func_00239630(void *);
s32 func_0023C194(void *, const Name &, s32);
/* matching device: the definition returns the address as a plain word. */
Matrix *func_0023CE90(void *);
void Octaword_fromText(void *, const char *);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
}

inline Name::Name(const char *text) { Octaword_fromText(this, text); }

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}

static inline void Brake(Boss *self)
{
    self->left = (self->left + -self->left * self->dt) * 0.95f;
    self->right = (self->right + -self->right * self->dt) * 0.95f;
}

static inline void SetShield(Boss *self, s32 on, s32 hit)
{
    func_0010A73C(self->shield, on);
    func_0010A744(self->shield, hit);
}

extern "C" void func_00484CF4(Boss *self)
{
    s32 state = -1;
    if (!self->locked && !(self->timer > 0.0f))
        state = self->state;
    switch (state) {
    case 0: {
        self->active = false;
        void *motion = func_0010F894(self->model)->motion;
        s32 joint = func_0023C194(motion, Name(D_006C1790), 0);
        Matrix world = self->methods->transform(self) * func_0023CE90(func_0010F894(self->model)->motion)[joint];
        s128 facing = Q(Transform(world, F(MakeVec(0.0f, -1.0f, 0.0f, 0.0f))));
        f32 angle = func_00106E84(Q(Normalized(F(Flat(facing)))), self->wanted);
        if (angle < -2.8f || angle >= 2.8f) {
            func_0010EFE0(self->model, D_006C1378);
            self->started = false;
            self->left *= 2.0f;
            self->right *= 2.0f;
            func_00104434(self, 3);
            func_0010CD64(self->sound930, 0.6f);
            func_0010CD64(self->sound1840, 0.4f);
            func_0010CD64(self->soundAF0, 0.6f);
            func_0010CD14(self->effect);
            Matrix matrix = self->node->matrix;
            func_0010D0CC(self->effect, &matrix);
        } else {
            if (angle < -1.0f)
                func_0010F1B0(self->model, D_006C13C0);
            else if (angle < 1.0f)
                func_0010F1B0(self->model, D_006C13A0);
            else if (angle < 2.8f)
                func_0010F1B0(self->model, D_006C13E0);
            func_0010CD14(self->soundAF0);
            func_00104470(self, 1);
        }
        break;
    }
    case 1:
        Brake(self);
        if (func_0010E7F0(self->model, 0)) {
            self->delay = 1.0f;
            func_00104470(self, 1);
        }
        break;
    case 2:
        SetNext(self, self->next);
        break;
    case 3:
        func_0020D244(Q(Add(F(self->position), F(MakeVec(0.0f, 60.0f, 0.0f, 0.0f)))),
                      Q(Sub(Sub(vz, vz), F(self->direction))), 6.0f, 6.0f);
        Brake(self);
        func_00239630(self->event);
        if (func_001044B8(self, 1) > 0.2f)
            func_00104470(self, 1);
        break;
    case 4:
        self->duration = 0.2f;
        func_00104470(self, 1);
        func_0020C0F8(10.0f, 0.0f, 0.5f, 0.2f);
        break;
    case 5:
        Brake(self);
        if (func_0010E7F0(self->model, 0)) {
            func_00104470(self, 1);
            self->timer = 0.5f;
        }
        break;
    case 6:
        func_0010EFE0(self->model, D_006C1380);
        func_0010CD64(self->sound18C0, 0.5f);
        self->active = true;
        func_00104470(self, 1);
        self->timer = self->rest;
        SetShield(self, 0, 0);
        break;
    case 7:
        func_00104470(self, 1);
        self->count = 0;
        self->locked = true;
        self->active = true;
        SetShield(self, 0, 0);
        break;
    case 8:
        SetShield(self, 1, 0);
        self->started = true;
        self->delay = 2.0f;
        SetNext(self, 1);
        break;
    }
}
