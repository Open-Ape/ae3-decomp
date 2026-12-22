/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

struct Point { Vec position, delta; };

/* Twelve points around a center, with the three edge lengths of the solid. */
struct Piece {
    Point points[12];
    Vec center, previous;
    u8 pad1A0[0x10];
    f32 radius, near, middle, far;
};

extern "C" {
/* For each point: five near neighbors, five middle ones and the opposite point, with the pair numbers. */
extern const s8 D_006CFFF8[12][11];
extern const s8 D_006D0080[12][11];
void *memset(void *, s32, u32);
}

static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec Sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec Scale(Vec v, f32 s) { return __builtin_mips5900_vmulf(15, v, s, v); }

static inline f32 Dot(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vmul(15, a, b, a);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    f32 x;
    /* matching device: extract the low word of the dot product. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

/* matching device: replace the W lane with one while preserving XYZ. */
static inline Vec WithOne(Vec v)
{
    s128 high = m2c_ee_ppacw_bits(1.0f, v);
    return (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(high), (s128)v);
}

static inline void Relax(Piece *p, s32 i, s32 j, f32 length, f32 rate)
{
    Vec d = Sub(p->points[j].position, p->points[i].position);
    length -= __builtin_sqrtf(Dot(d, d));
    d = Scale(d, length * rate);
    p->points[i].position = Sub(p->points[i].position, d);
    p->points[j].position = Add(p->points[j].position, d);
}

extern "C" void func_0018544C(Piece *self, f32 rate)
{
    s8 done[66];
    memset(done, 0, sizeof(done));
    for (s32 n = 0; n < 12; ++n) {
        s32 i = 0;
        if (n)
            i = D_006CFFF8[0][n - 1];
        for (s32 k = 0; k < 5; ++k) {
            s32 j = D_006D0080[i][k];
            if (done[j])
                continue;
            done[j] = 1;
            j = D_006CFFF8[i][k];
            Relax(self, i, j, self->near, rate);
        }
        for (s32 k = 5; k < 10; ++k) {
            s32 j = D_006D0080[i][k];
            if (done[j])
                continue;
            done[j] = 1;
            j = D_006CFFF8[i][k];
            Relax(self, i, j, self->middle, rate);
        }
        s32 j = D_006D0080[i][10];
        if (done[j])
            continue;
        done[j] = 1;
        j = D_006CFFF8[i][10];
        Relax(self, i, j, self->far, rate);
    }
    Vec half = Scale(Add(self->points[0].position, self->points[11].position), 0.5f);
    /* matching device: hold the offset as a quadword so that it gets its own register across the loop. */
    s128 middle = (s128)half;
    for (s32 i = 0; i < 12; ++i)
        self->points[i].position = Sub(self->points[i].position, (Vec)middle);
    self->center = WithOne(Add(self->center, (Vec)middle));
}
