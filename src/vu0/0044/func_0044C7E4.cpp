#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack each pair of scalar words before combining the halves. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

struct Name { s128 part[2]; };
struct Matrix { s128 row[4]; };
struct Handle { u8 data[4]; };
struct Lane { s128 *v; s32 index; };
struct Motion {
    f32 y, end, duration, start, height, speed;
};
struct Ray { s128 point, normal; u8 pad[12]; u8 hit; };

/* Inferred from the constructor at 0x0044BF30 and the timed effect at 0x0044C618. */
struct boss_Dinamite {
    u8 pad[0xDC];
    void *handle;
    u8 gapE0[0x10];
    s128 pos;
    u8 gap100[0x20];
    f32 dt;
    u8 gap124[12];
    s128 dest;
    s128 start;
    u8 gap150[4];
    f32 timer, initial;
    u8 gap15C[4];
    Matrix turn, spin;
    bool scatter;
    u8 gap1E1[0x1F];
    f32 height, duration, radius;
    u8 gap20C[8];
    Handle effect;
    u8 gap218[0x368];
    Motion motion;
    u8 gap598[8];
    s128 velocity;
    u8 gap5B0[0x10];
    boss_Dinamite() throw();
};

extern "C" {
extern const char D_006B81A0[], D_006B9800[];
f32 func_001044B8(boss_Dinamite *, s32);
s32 func_001651E4(Handle *);
Name Octaword_fromText(const char *);
Matrix func_00105710(void *, const char *);
Handle *func_00165578(Handle *, Name *, s128);
f32 func_0044BD5C(s128, s32);
void func_00105E98(Motion *, s32);
void func_0044BDCC(Lane *, s128 *, s32);
s128 func_0044BD80(s128, s32, f32);
void func_001043E8(boss_Dinamite *, s32, s32);
void boss_Dinamite_construct(boss_Dinamite *) throw();
s128 func_00108830();
Vec func_00359D08();
void Entity_kill(boss_Dinamite *);
void func_0028FFB0(Ray *, s128, s128, void *, f32, s32, s32);
void func_00441F40(Matrix *);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
}

inline boss_Dinamite::boss_Dinamite() throw() { boss_Dinamite_construct(this); }

/* matching device: the compiler rejects a direct cast of an inlined vector result. */
static inline s128 Bits(Vec v) { return (s128)v; }

static inline f32 Low(s128 v)
{
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

/* One word of a vector in memory. The const members let the compiler reuse the address after a call. */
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

/* matching device: a reference, so the read waits for the store to dest. */
static inline f32 Y(const s128 &v) { return Low((s128)__builtin_mips5900_prot3w((v4si)v)); }

static inline Vec Scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }
static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

static inline Vec Dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

/* Launch from start towards dest, as the timed effect at 0x0044C618 does.
   matching device: always_inline here and below, because the bodies are over the size limit. */
static inline void Throw(boss_Dinamite *p) __attribute__((always_inline));
static inline void Throw(boss_Dinamite *p)
{
    s128 start = p->start;
    p->pos = start;
    Motion *motion = &p->motion;
    p->motion.end = 0.0f;
    p->motion.start = p->initial;
    p->motion.height = p->height;
    Lane source = { &p->start, 1 };
    p->motion.y = func_0044BD5C(start, source.index);
    p->motion.duration = p->duration;
    func_00105E98(motion, 2);
    Vec diff = __builtin_mips5900_vsub(15, (Vec)p->dest, (Vec)p->start, (Vec)p->dest);
    p->velocity = (s128)__builtin_mips5900_vmulf(15, diff, 1.0f / p->motion.duration, diff);
    Lane lane;
    func_0044BDCC(&lane, &p->velocity, 1);
    s32 index = lane.index;
    s128 *velocity = lane.v;
    *velocity = func_0044BD80(*velocity, index, p->motion.speed);
    func_001043E8(p, 2, 1);
}

/* Replace the object with five smaller ones thrown to random places nearby. */
static inline void Scatter(boss_Dinamite *p) __attribute__((always_inline));
static inline void Scatter(boss_Dinamite *p)
{
    for (s32 i = 0; i < 5; i++) {
        boss_Dinamite *o = new boss_Dinamite;
        o->timer = 0.0f;
        o->start = o->pos = p->pos;
        /* matching device: both branches share the base point, which keeps it apart from the sum. */
        Vec base;
        if (i == 0) {
            base = (Vec)func_00108830();
            o->dest = Bits(Add(base, Scale(func_00359D08(), 10.0f)));
        } else {
            base = (Vec)func_00108830();
            o->dest = Bits(Add(base, Scale(func_00359D08(), 80.0f)));
        }
        o->initial = Y(p->pos) + 10.0f;
        Throw(o);
    }
    Entity_kill(p);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}

/* matching device: -mvu0-use-vf1-vf31 enables the vector calculations. */
extern "C" void func_0044C7E4(boss_Dinamite *p)
{
    struct { Handle effect; Name name; } local;
    Handle *effect = &p->effect;
    if (!func_001651E4(effect)) {
        local.name = Octaword_fromText(D_006B81A0);
        s128 pos = !p->handle ? Pack(0.0f, 0.0f, 0.0f, 0.0f)
                              : func_00105710(p->handle, D_006B9800).row[3];
        func_00165578(&local.effect, &local.name, pos);
        *effect = local.effect;
    }
    if (p->scatter && func_001044B8(p, 1) >= 1.0f) {
        Scatter(p);
        return;
    }

    s128 velocity = p->velocity;
    Word(&p->pos, 3) = 1.0f;
    Word(&velocity, 3) = 0.0f;
    Vec pos = (Vec)p->pos;
    s128 step = velocity;
    Vec end = Add(pos, Scale((Vec)step, p->dt));
    Ray ray;
    func_0028FFB0(&ray, (s128)pos, (s128)end, 0, p->radius, 0, 0);
    if (ray.hit) {
        s128 point = ray.point;
        f32 rest = 1.0f - Word(&point, 3);
        f32 left = 1.0f - rest;
        pos = Add((Vec)p->pos, Scale(Scale((Vec)velocity, rest), p->dt));
        p->pos = (s128)pos;
        f32 bounce = Low(Bits(Dot((Vec)ray.normal, (Vec)velocity))) * -2.0f;
        Vec next = Scale(Add((Vec)velocity, Scale((Vec)ray.normal, bounce)), 0.4f);
        velocity = (s128)next;
        p->velocity = (s128)next;
        pos = Add(pos, Scale(Scale(next, left), p->dt));
        p->pos = (s128)pos;
        if (__builtin_sqrtf(Low(Bits(Dot(next, next)))) < 10.0f) {
            func_001043E8(p, 3, 1);
            return;
        }
    } else {
        f32 dt = p->dt;
        p->pos = Bits(Add((Vec)p->pos, Scale((Vec)p->velocity, dt)));
    }
    Word(&p->velocity, 1) = Word(&p->velocity, 1) - p->height * p->dt;
    p->turn = p->turn * p->spin;
}
