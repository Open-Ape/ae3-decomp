#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector calculations. */
typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant basis vector. */
register Vec unit asm("vf0");

static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pack each pair of scalar words before combining the halves. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

struct Matrix {
    s128 row[4];
    Matrix() {}
    Matrix(const Matrix &m)
    {
        row[0] = m.row[0];
        row[1] = m.row[1];
        row[2] = m.row[2];
        row[3] = m.row[3];
    }
};

struct Timeline { u8 pad[0x24]; f32 time; };
struct Camera { u8 pad[0x80]; f32 fov; };
struct boss_CameraCtrl {
    u8 pad[0x120];
    f32 dt;
    Timeline *timeline;
    s32 root, eye, target;
    u8 gap134[12];
    s128 sway;
    f32 loopStart, loopEnd;
    bool started;
};

extern "C" {
extern Matrix D_0072DD10, D_0072DD50;
Matrix func_0010771C(Timeline *, s32);
s128 func_0010764C(Timeline *, s32);
Matrix func_00107670(Timeline *, s32);
s128 func_001076F8(Timeline *, s32);
f32 func_00107440(Timeline *);
void func_00441F40(Matrix *);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_00359F44(Matrix *, const Matrix *);
void *func_00281870();
void *func_00281994(void *);
s32 func_0027F804(void *);
char *func_002801A8(void *, s32);
char *strstr(const char *, const char *);
void func_00267F8C(char *, const Matrix *);
s128 func_00108830();
s128 func_0044BD80(s128, s32, f32);
void func_0010F89C(s128);
void func_0010F8AC(s128);
Camera *func_0020BA94();
}

/* matching device: the compiler rejects a direct cast of an inlined vector result. */
static inline s128 Bits(Vec v) { return (s128)v; }

static inline f32 Low(s128 v)
{
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

/* One word of a vector in memory. */
struct Word {
    s128 *const v;
    const s32 index;
    Word(s128 *vector, s32 i) : v(vector), index(i) {}
    void operator=(f32 f)
    {
        s128 &q = *v;
        q = func_0044BD80(q, index, f);
    }
    operator f32() const
    {
        s128 t;
        /* matching device: select a word with the EE shift sequence. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(*v));
        return Low(t);
    }
};

static inline Vec Scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }
static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

static inline Vec Transform(const Matrix &m, Vec v)
{
    Vec a = __builtin_mips5900_vmulbc(15, (Vec)m.row[0], v, 1, (Vec)m.row[0]);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec)m.row[1], v, 2, (Vec)m.row[1]);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec)m.row[2], v, 4, (Vec)m.row[2]);
    return __builtin_mips5900_vmaddbc(15, a, (Vec)m.row[3], v, 8, (Vec)m.row[3]);
}

static inline Vec Normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline Matrix Translate(s128 t)
{
    Matrix m;
    func_00441F40(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)unit));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.row[3] = (s128)w;
    m.row[0] = (s128)r0;
    m.row[1] = (s128)r1;
    m.row[2] = (s128)r2;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}

static inline Matrix Inverse(const Matrix &a)
{
    Matrix m;
    func_00441F40(&m);
    return Matrix(*func_00359F44(&m, &a));
}

static inline bool StartsWith(const char *s, const char *prefix) { return strstr(s, prefix) == s; }

extern "C" void boss_CameraCtrl_doUpdate(boss_CameraCtrl *self)
{
    Matrix world = func_0010771C(self->timeline, self->root);
    s128 position = func_0010764C(self->timeline, self->root);
    Matrix turn = func_00107670(self->timeline, self->root);
    Vec x = Normalize(Transform(turn, (Vec)Pack(1.0f, 0.0f, 0.0f, 0.0f)));
    Vec y = Normalize(Transform(turn, (Vec)Pack(0.0f, 1.0f, 0.0f, 0.0f)));
    Vec z = Normalize(Transform(turn, (Vec)Pack(0.0f, 0.0f, 1.0f, 0.0f)));
    turn.row[0] = (s128)x;
    turn.row[1] = (s128)y;
    turn.row[2] = (s128)z;
    turn.row[3] = Pack(0.0f, 0.0f, 0.0f, 1.0f);
    world = Translate(position) * turn;
    D_0072DD50 = world;
    world = Inverse(world);
    D_0072DD10 = world;

    void *scene = func_00281994(func_00281870());
    for (s32 i = 0; i < func_0027F804(scene); i++) {
        char *name = func_002801A8(scene, i);
        if (StartsWith(name, "pl_") || StartsWith(name, "bos_ga1_finger") || StartsWith(name, "zak_"))
            continue;
        func_00267F8C(func_002801A8(scene, i), &world);
    }

    s128 eye = func_0010764C(self->timeline, self->eye);
    s128 lens = func_001076F8(self->timeline, self->eye);
    Vec from = Transform(D_0072DD10, (Vec)eye);
    s128 target = func_0010764C(self->timeline, self->target);
    Vec to = Transform(D_0072DD10, (Vec)target);
    s128 player = func_00108830();
    Word(&player, 1) = Word(&player, 1) - 14.0f;
    s128 now = player;
    Vec step = __builtin_mips5900_vsub(15, (Vec)now, (Vec)self->sway, (Vec)now);
    self->sway = Bits(Add((Vec)self->sway, Scale(Scale(step, self->dt), 4.0f)));
    if (!self->started) {
        self->started = true;
        self->sway = Pack(0.0f, 0.0f, 0.0f, 0.0f);
    }
    func_0010F89C(Bits(Add(from, (Vec)self->sway)));
    func_0010F8AC((s128)to);
    f32 half = Word(&lens, 2) * 0.00872664526f;
    f32 fov = half + half - 6.28318548f;
    func_0020BA94()->fov = fov;
    func_00107440(self->timeline);
    if (self->timeline->time >= self->loopEnd)
        self->timeline->time = self->loopStart;
}
