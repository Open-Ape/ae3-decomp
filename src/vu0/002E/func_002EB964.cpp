/* Places the model of a recorded ape: builds the world matrix from the parent, moves the model there and, while
   recording, writes the local pose and the pending events to a ring buffer of 300 frames. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: -mvu0-use-vf1-vf31 and the constant unit vector in vf0. */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline u128 Q(v2di a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: interleave scalar pairs before packing all four lanes. */
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

struct Vec4;

/* One lane of a vector. The index is not const: its stores stay ordered with the word loads that follow. */
struct ElemRef {
    Vec4 *const p;
    s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    /* matching device: retain the EE shift latency and extract the low float word. */
    u128 t;
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Matrix {
    Vec4 r[4];
    Matrix();
};

struct Name { u128 a, b; };

/* The offsets follow the model calls and the 300-entry recording loop. */
struct Frame {
    f32 p[3], yaw, time;
    s32 state, event, value;
    const Name *motion;
};
struct Model {
    u8 pad0[0xF0];
    u8 playing;
    u8 padF1[0xF];
    f32 time;
    u8 pad104[0x1D];
    u8 enabled;
};
struct Parent {
    u8 pad0[0x50];
    Vec4 position, rotation;
};
struct Recorder {
    u8 pad0[0x24C];
    f32 speed;
    Model *model;
    u8 pad254[0xC];
    Vec4 position, rotation;
    u8 pad280[0x14];
    s32 state;
    u8 queue[4];
    f32 rate;
    u8 pad2A0[0x20];
    Parent *parent;
    s32 cursor, count;
    f32 previous;
    Frame frames[300];
    s32 timer, duration, slots[3];
    u8 pad2D14[0x10];
    const Name *motion;
    s32 event, value;
    u8 pad2D30[2];
    u8 recording;
};

extern "C" {
extern const Name D_007017B0;
s128 func_0044BD3C(f32, f32, f32, f32);
/* matching device: matrix pointers instead of vector pointers. */
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
void func_00277118(Model *, u32, f32);
/* matching device: the position is passed by reference. */
void func_00276234(Model *, const Vec4 &);
/* matching device: the byte result is not used. */
void func_00276598(Model *, f32);
void func_00278014(Model *);
void func_002782D0(Model *);
void func_002782E0(Model *);
void func_00278550(Model *);
Matrix func_00277E6C(Model *, const Name &);
void *func_001652A8(void *);
/* matching device: the matrix is passed by reference. */
void func_0015DF6C(void *, const Matrix &);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline Vec4 operator*(const Matrix &m, Vec4 p)
{
    v4sf t, o;
    t = __builtin_mips5900_vmulbc(15, F(m.r[0].q), F(p.q), 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[1].q), F(p.q), 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[2].q), F(p.q), 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, F(m.r[3].q), F(p.q), 8, o);
    return Vec4(Q(o));
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f);
    u128 r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    u128 r2 = func_0044BD3C(s, 0.0f, c, 0.0f);
    u128 r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix RotX(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = MakeVec4(1.0f, 0.0f, 0.0f, 0.0f);
    u128 r1 = func_0044BD3C(0.0f, c, s, 0.0f);
    u128 r2 = func_0044BD3C(0.0f, -s, c, 0.0f);
    u128 r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix RotZ(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = MakeVec4(c, s, 0.0f, 0.0f);
    u128 r1 = func_0044BD3C(-s, c, 0.0f, 0.0f);
    u128 r2 = func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f);
    u128 r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix Translate(Vec4 t)
{
    Matrix m;
    /* matching device: take XYZ from the parent and W from the VU unit vector. */
    v4sf w;
    w = __builtin_mips5900_vmove(7, F(t.q), w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 r1 = (u128)__builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.r[3].q = Q(w);
    m.r[0].q = Q(r0);
    m.r[1].q = (u128)r1;
    m.r[2].q = Q(r2);
    return Matrix(m);
}

static inline void refresh(Recorder *self)
{
    func_00278014(self->model);
    func_002782D0(self->model);
    func_002782E0(self->model);
    func_00278550(self->model);
}

extern "C" void func_002EB964(Recorder *self)
{
    if (!self->model)
        return;
    Matrix world;
    world = Translate(self->parent->position);
    world = world * RotY(self->parent->rotation[1]) * RotX(self->parent->rotation[0]) *
            RotZ(self->parent->rotation[2]);
    Vec4 position = world * self->position;
    func_00277118(self->model, 0, self->speed * self->rate);
    func_00276234(self->model, position);
    func_00276598(self->model, self->rotation[1]);
    refresh(self);
    world = func_00277E6C(self->model, Name(D_007017B0));
    func_0015DF6C(func_001652A8(self->queue), world);

    /* Record the local pose and consume the pending events once. */
    if (self->recording) {
        self->frames[self->cursor].motion = self->motion;
        self->frames[self->cursor].time = self->model->time;
        self->frames[self->cursor].p[0] = self->position[0];
        self->frames[self->cursor].p[1] = self->position[1];
        self->frames[self->cursor].p[2] = self->position[2];
        self->frames[self->cursor].yaw = self->rotation[1];
        self->frames[self->cursor].state = self->state;
        self->frames[self->cursor].event = self->event;
        self->frames[self->cursor].value = self->value;
        self->event = 0;
        self->value = 0;
        if (++self->cursor >= 300)
            self->cursor = 0;
        if (++self->count > 300)
            self->count = 300;
    }
}
