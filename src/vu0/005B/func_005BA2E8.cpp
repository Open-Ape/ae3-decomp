/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 is the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 bits) { q = bits; }
    Vec4(f32 x, f32 y, f32 z, f32 w)
    {
        u128 xy, zw;
        /* matching device: pack the scalar pairs before joining them into one quadword. */
        asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        q = (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
    }
    f32 y() const { return low((u128)__builtin_mips5900_prot3w((Words)q)); }
    Vec4 withY(f32 y) const
    {
        Pair hi = __builtin_mips5900_pcpyud((Pair)q, (Pair)q);
        Pair lo;
        /* matching device: insert Y into the low pair while preserving X. */
        asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(q));
        return Vec4((u128)__builtin_mips5900_pcpyld(hi, lo));
    }
private:
    static f32 low(u128 v)
    {
        f32 f;
        /* matching device: extract the low word before the FPU transfer. */
        asm("sll %0,%1,0" : "=r"(f) : "r"(v));
        return f;
    }
};

static inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    Vec o;
    o = __builtin_mips5900_vsub(15, (Vec)a.q, (Vec)b.q, o);
    return Vec4((u128)o);
}

static inline Vec4 operator*(const Vec4 &a, f32 s)
{
    Vec o;
    o = __builtin_mips5900_vmulf(15, (Vec)a.q, s, o);
    return Vec4((u128)o);
}

static inline Vec dot(const Vec4 &a, const Vec4 &b)
{
    Vec d;
    d = __builtin_mips5900_vmul(15, (Vec)a.q, (Vec)b.q, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 length(const Vec4 &v)
{
    f32 r;
    /* matching device: extract the low word before the FPU transfer. */
    asm("sll %0,%1,0" : "=r"(r) : "r"(dot(v, v)));
    return __builtin_sqrtf(r);
}

static inline Vec4 normalize(const Vec4 &v)
{
    Vec d;
    d = __builtin_mips5900_vmul(15, (Vec)v.q, (Vec)v.q, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, (Vec)v.q, inv, d);
    return Vec4((u128)d);
}

struct Matrix {
    u128 x, y, z, w;
    Matrix() throw();
};

struct Node {
    void (**vt)(Node *, const Matrix &, s32);
};

struct Player {
    Node *(**vt)(Player *, u128);
    u8 pad4[0x30 - 4];
    Vec4 position;
};

struct Zone {
    u8 pad[0xC0];
    f32 radius, height, force;
    u8 padCC[4];
    Vec4 position;
};

extern "C" {
extern const u128 D_00715880;
Player *func_00221644() throw();
void func_00441F40(Matrix *) throw();
void func_003794F8(u128, u128, f32) throw();
void func_005BA2E8(Zone *self);
}

inline Matrix::Matrix() throw() { func_00441F40(this); }

/* An identity rotation and a position. */
static inline Matrix Translate(const Vec4 &t)
{
    Matrix m;
    Pair zero = (Pair)(__int128_t)0;
    Pair r3 = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair r1 = __builtin_mips5900_pcpyud(r3, zero);
    Words r0 = __builtin_mips5900_prot3w((Words)r1);
    Words r2 = __builtin_mips5900_prot3w(r0);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t.q, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    m.w = (u128)w;
    m.x = (u128)r0;
    m.y = (u128)r1;
    m.z = (u128)r2;
    return Matrix(m);
}

static inline bool less(f32 a, f32 b) { return a < b; }

void func_005BA2E8(Zone *self)
{
    Player *player = func_00221644();
    if (!player)
        return;
    Vec4 there = player->position;
    Vec4 here = self->position;
    if (less(length(there.withY(0.0f) - here.withY(0.0f)), self->radius)) {
        f32 y = there.y();
        f32 base = here.y();
        if (base <= y && y <= base + self->height) {
            Vec4 delta = here - there;
            f32 force = self->force;
            Vec4 push = normalize(delta) * force;
            func_003794F8(there.q, Vec4(0.0f, 1.0f, 0.0f, 1.0f).q, 10.0f);
            Player *target = func_00221644();
            Node *node = target->vt[2](target, D_00715880);
            node->vt[0](node, Translate(push), 3);
        }
    }
}
