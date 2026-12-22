#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables vector arithmetic. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: pack the scalar lanes without a memory round trip. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the scalar lanes without a memory round trip. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

struct Vec4;
extern "C" u128 func_0044BD80(u128, s32, f32);

/* A lane of a vector: the read shifts it down, the write goes through the out-of-line setter. */
struct ElemRef {
    Vec4 *const p;
    s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
    void operator=(f32 v) const;
};

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: preserve the shift latency before extracting the selected lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: move the low word into a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void ElemRef::operator=(f32 v) const
{
    p->q = func_0044BD80(p->q, i, v);
}

/* matching device: single in-place clamp instructions, scheduled after the lane references are stored. */
static inline f32 Max(f32 a, f32 b)
{
    asm("max.s %0,%0,%1" : "+f"(a) : "f"(b));
    return a;
}
static inline f32 Min(f32 a, f32 b)
{
    asm("min.s %0,%0,%1" : "+f"(a) : "f"(b));
    return a;
}

struct Matrix {
    Vec4 r[4];
    Matrix();
};

/* Fields inferred from the dispatch, the leap towards one side of the arena and the target choice. */
struct Actor {
    u8 pad0[0x60];
    s32 state;
    u8 pad64[8];
    f32 delay;
    u8 pad70[4];
    s32 step;
    bool blocked;
    u8 pad79[2];
    bool chosen;
    u8 pad7C[0x64];
    void *model;
    u8 padE4[0xC];
    Vec4 position;
    Vec4 direction;
    u8 pad110[0x10];
    f32 elapsed;
    u8 pad124[0x28];
    f32 health;
    u8 pad150[0x24];
    f32 maxTime;
    f32 minTime;
    f32 speed;
    u8 pad180[0x28];
    f32 threshold;
    u8 pad1AC[0x2674 - 0x1AC];
    f32 life;
    u8 pad2678[4];
    f32 fullLife;
    u8 pad2680[0x50];
    u8 part[0xBEC];
    f32 duration;
    Vec4 velocity;
};

extern "C" {
void func_001043E8(Actor *, s32, u8);
void func_00104470(Actor *, s32);
f32 func_001044B8(Actor *, s32);
s32 func_001058B4(s32);
/* matching device: u128 here; the definition uses s128. */
u128 func_001063BC(u128);
s32 func_00106610(s32, s32, f32);
/* matching device: the result is used here; the definition returns nothing and takes vectors. */
s32 func_00106668(u128, u128, s32);
/* matching device: u128 here; the definition uses float vectors. */
u128 func_001066C0(u128, u128, f32);
/* matching device: u128 here; the definition returns s128. */
u128 func_00108830();
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010EFE0(void *, const char *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
f32 func_0036F548(void *, f32, f32);
s128 func_0044BD3C(f32, f32, f32, f32);
/* matching device: u128 here; the definition returns s128. */
u128 func_00495A60(Actor *);
extern u8 D_00698E48[];
extern const char D_006C3088[], D_006C30A8[];
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f), r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = func_0044BD3C(s, 0.0f, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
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
static inline Vec4 operator*(Vec4 v, f32 f) { return Vec4(Q(__builtin_mips5900_vmulf(15, F(v.q), f, F(v.q)))); }
static inline Vec4 operator+(Vec4 a, Vec4 b) { return Vec4(Q(__builtin_mips5900_vadd(15, F(a.q), F(b.q), F(a.q)))); }
static inline Vec4 operator-(Vec4 a, Vec4 b) { return Vec4(Q(__builtin_mips5900_vsub(15, F(a.q), F(b.q), F(a.q)))); }

/* Both bounds are read before the call is set up. */
static inline f32 randomIn(f32 lo, f32 hi) { return func_0036F548(D_00698E48, lo, hi); }

static inline f32 Length(Vec4 v)
{
    v4sf d = F(v.q);
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 f;
    /* matching device: move the low word into a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(d));
    return __builtin_sqrtf(f);
}

/* State 0 picks the longer side step within the arena, 1 moves along it, 2 ends it, 3 chooses the next attack. */
extern "C" void func_004933EC(Actor *self)
{
    s32 state = -1;
    if (!self->blocked && !(self->delay > 0.0f))
        state = self->state;
    switch (state) {
    case -1:
        break;
    case 0: {
        func_0010A73C(self->part, 1);
        func_0010A744(self->part, 1);
        u128 forward = func_00495A60(self);
        Vec4 left = RotY(1.5707964f) * Vec4(forward);
        Vec4 right = RotY(-1.5707964f) * Vec4(forward);
        f32 time = randomIn(self->minTime, self->maxTime);
        left = left * self->speed * time + self->position;
        right = right * self->speed * time + self->position;
        left[0] = Max(-105.0f, left[0]);
        left[0] = Min(105.0f, left[0]);
        left[2] = Max(-55.0f, left[2]);
        left[2] = Min(65.0f, left[2]);
        right[0] = Max(-105.0f, right[0]);
        right[0] = Min(105.0f, right[0]);
        right[2] = Max(-55.0f, right[2]);
        right[2] = Min(65.0f, right[2]);
        f32 leftLength = Length(left - Vec4(func_00108830()));
        f32 rightLength = Length(right - Vec4(func_00108830()));
        if (leftLength > rightLength) {
            self->velocity = (left - self->position) * (1.0f / time);
            func_0010EFE0(self->model, D_006C3088);
        } else {
            self->velocity = (right - self->position) * (1.0f / time);
            func_0010EFE0(self->model, D_006C30A8);
        }
        self->duration = time;
        func_00104470(self, 1);
        break;
    }
    case 1:
        self->position = self->position + self->velocity * self->elapsed;
        self->direction = func_001066C0(self->direction.q, func_001063BC(self->position.q), 2.0f);
        if (func_001044B8(self, 1) > self->duration)
            func_00104470(self, 1);
        break;
    case 2:
        func_00104470(self, 1);
        self->step = 0;
        self->blocked = true;
        break;
    case 3:
        s32 offset = 2 - func_00106668(self->position.q, func_00108830(), 0);
        s32 index = func_001058B4(func_00106610(0, 3, self->life / self->fullLife) * 3 + offset);
        s32 choices[] = {5, 6, 7, 2, 3, 4};
        func_001043E8(self, choices[index], 1);
        self->chosen = true;
        if (self->health >= self->threshold)
            func_001043E8(self, 7, 1);
        break;
    }
}
