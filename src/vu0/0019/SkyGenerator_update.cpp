#include "common.h"

namespace {
/* Layout inferred from the state queries and virtual call offsets. */
struct Event;
struct State;
struct StateOps {
    u8 pad[8];
    s32 (*kind)(State *);
    u8 padC[0x10];
    s32 (*advance)(State *, Event *, s32);
};
struct State { StateOps *ops; };
struct Event {
    s32 value;
    State *state;
    s32 kind() { return state->ops->kind(state); }
};
struct Part;
struct Handler;
struct Methods {
    u8 pad[0x40];
    s32 (*update)(Handler *, Part *);
};
struct Handler { Methods *ops; };
struct Part {
    Handler *handler;
    void update() { handler->ops->update(handler, this); }
};
struct Model { u8 pad[0x40]; u128 position; u8 pad50[0x30]; u128 scale; };

typedef int Words __attribute__((vector_size(16)));

/* matching device: form the two pairs in integer registers before the final vector pack. */
static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}
}

struct Matrix {
    u128 row[4];
    Matrix();
};

extern "C" {
s128 simd_Vector_make(f32, f32, f32, f32);
f32 fastSin(f32);
f32 fastCos(f32);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
Matrix *Puppet_getLocalMatrices(Model *);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix result;
    Matrix_multiply(&result, &a, &b);
    return result;
}

static inline Matrix RotX(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = Pack(1.0f, 0.0f, 0.0f, 0.0f);
    u128 y = simd_Vector_make(0.0f, c, s, 0.0f);
    u128 z = simd_Vector_make(0.0f, -s, c, 0.0f);
    u128 pos = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = pos;
    return Matrix(m);
}

/* matching device: -mvu0-use-vf1-vf31 enables the scale and distance operations. */
typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

static inline Matrix Scale(u128 scale)
{
    Matrix m;
    /* matching device: vf0 provides the homogeneous row. */
    register Vec unit asm("vf0");
    Vec s = (Vec)scale;
    m.row[0] = (u128)__builtin_mips5900_vsub(14, s, s, s);
    m.row[1] = (u128)__builtin_mips5900_vsub(13, s, s, s);
    m.row[2] = (u128)__builtin_mips5900_vsub(11, s, s, s);
    m.row[3] = (u128)unit;
    return Matrix(m);
}

static inline u128 Position(u128 v)
{
    /* matching device: pack Z with the homogeneous component before copying X and Y. */
    Words zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(1.0f), "r"(v));
    zw = __builtin_mips5900_prot3w(zw);
    return (u128)__builtin_mips5900_pcpyld((Pair)zw, (Pair)v);
}

static inline f32 Distance(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vsub(15, a, b, a);
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    /* matching device: read the squared length from the low word. */
    f32 length2;
    asm("sll %0,%1,0" : "=r"(length2) : "r"(d));
    return __builtin_sqrtf(length2);
}

namespace {
/* The component stride is 0xD0. Its output feeds the first palette animation. */
struct Animation {
    u8 pad[0x50];
    f32 input;
    u8 pad54[4];
};
struct Component {
    u8 pad[0xAC];
    f32 value;
    u8 padB0[0x20];
};
struct Path {
    s128 position;
    u8 pad10[0x40];
    s128 direction;
    f32 blend;
    u8 pad64[8];
    bool done;
    u8 pad6D[3];
};
struct Actor {
    u8 pad[0x14];
    Model *model;
    u8 pad18[0x3DC];
    Part part3F4;
    u8 pad3F8[0x48];
    Part part440;
    u8 pad444[0x2C];
    Part part470;
    u8 pad474[0x3C];
    void *link;
    u8 pad4B4[0x2C];
    Component components[2];
    Animation first;
    Animation second, third;
    u8 pad788[0xA0];
    s32 count;
    void *slots[16];
    u8 pad86C[0x14];
    Path path;
    u8 cursor[0x40];
    s128 history[6];
    u128 from, to;
    s32 index;
    f32 speed, target, step;
    u8 pad9C0[4];
    s32 bone;
    u8 pad9C8[8];
    Matrix local;
    f32 angle, rate;
    void **targets;
    u8 padA1C[4];
    bool active, reset;
    u8 padA22[2];
    f32 distance;
};
}

extern "C" {
extern f32 game_pictureTime;
Matrix *EntityHandle_get(void **);
void *enemyPoints_findContainingTriangle(void **, u128 *);
s32 CurvePath_moveBy(Path *, f32);
void Puppet_setDirection(s32, s128);
void Puppet_setPosition(void *, s128 *);
void Puppet_update(Model *);
void Zenmai_update(Component *);
void ClutAnimation_update(Animation *);
void Puppet_onLocalMatricesChanged(void *);
u128 Quaternion_slerp(u128 *, u128 *, f32);
Matrix *Matrix_fromQuaternion(Matrix *, u128);
Matrix *Puppet_getMatrix(Model *);
void Puppet_setMatrix(Model *, Matrix *);
void ThrownEnemy_update(void *);
void CurvePath_start(Path *);
void SkyGeneratorPathSource_beginFirstSegment(void *);
void zak_gen_Machine_dispatch(Event *, s32);

/* Once active, advances the state, path, puppet and projectiles each frame and restarts the path when both the restart
 * and last-segment flags are set. */
s32 SkyGenerator_update(Actor *self, Event *event)
{
    if (!self->active) {
        if (!self->targets)
            return 0;
        u128 pos = EntityHandle_get(&self->link)->row[3];
        if (!enemyPoints_findContainingTriangle(self->targets, &pos))
            return 0;
        self->active = true;
    }
    event->state->ops->advance(event->state, event, event->value);
    self->part440.update();
    self->part3F4.update();
    self->part470.update();
    if (self->speed != self->target) {
        if (self->step == 0.0f) {
            self->speed = self->target;
        } else if (self->speed < self->target) {
            self->speed += self->step;
            if (self->target < self->speed)
                self->speed = self->target;
        } else {
            self->speed = self->target >? (self->speed - self->step);
        }
    }
    Path *path = &self->path;
    CurvePath_moveBy(path, self->speed);
    s32 index = self->index++;
    self->history[index] = self->path.position;
    if (self->index >= 6)
        self->index = 0;

    Puppet_setDirection((s32)self->model, self->path.direction);
    Puppet_setPosition(self->model, &path->position);
    Puppet_update(self->model);
    for (s32 i = 0; i < 2; ++i)
        Zenmai_update(&self->components[i]);
    self->first.input = self->components[0].value;
    ClutAnimation_update(&self->first);
    ClutAnimation_update(&self->second);
    ClutAnimation_update(&self->third);
    Matrix *matrices = Puppet_getLocalMatrices(self->model);
    /* matching device: form the matrix offset before adding the matrix base. */
    Matrix *dst = (Matrix *)(((u32)self->bone << 6) + (u32)matrices);
    *dst = self->local * RotX(self->angle);
    self->angle += self->rate * game_pictureTime;
    if (self->angle < -1.5707964f)
        self->angle = -1.5707964f;
    if (self->angle > 0.0f)
        self->angle = 0.0f;
    Puppet_onLocalMatricesChanged(self->model);

    Matrix m;
    Matrix_fromQuaternion(&m, Quaternion_slerp(&self->from, &self->to, self->path.blend));
    m = m * Scale(self->model->scale);
    m.row[3] = Position(self->model->position);
    if (event->kind() != 2) {
        self->distance = Distance((Vec)Puppet_getMatrix(self->model)->row[3], (Vec)m.row[3]);
        Puppet_setMatrix(self->model, &m);
    }

    for (s32 i = 0; self->count && i < 16; ++i) {
        if (self->slots[i])
            ThrownEnemy_update(self->slots[i]);
    }
    if (self->reset && self->path.done) {
        self->step = self->speed = self->target = 0.0f;
        CurvePath_start(path);
        SkyGeneratorPathSource_beginFirstSegment(self->cursor);
        self->rate = self->angle = 0.0f;
        zak_gen_Machine_dispatch(event, 4);
    }
    return 0;
}
}
