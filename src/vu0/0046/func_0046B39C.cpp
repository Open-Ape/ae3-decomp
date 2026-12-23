#include "common.h"

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    u128 operator=(f32 f) const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

extern "C" u128 func_0044BD80(u128, s32, f32);

inline u128 ElemRef::operator=(f32 f) const
{
    return p->q = func_0044BD80(p->q, i, f);
}

typedef float Vec __attribute__((vector_size(16)));

/* matching device: -mvu0-use-vf1-vf31 enables vector arithmetic and the length reduction. */
static inline f32 Length(Vec v)
{
    Vec sum = __builtin_mips5900_vmul(15, v, v, v);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    f32 n;
    /* matching device: extract the low scalar word from the packed sum. */
    asm("sll %0,%1,0" : "=r"(n) : "r"(sum));
    return __builtin_sqrtf(n);
}

/* The two positions are compared after clearing their vertical component. */
struct Name { u128 data[2]; };
struct Object {
    u8 pad[0x30];
    Vec4 origin;
    u8 gap[0xB0];
    Vec4 pos;
    u8 gap100[0x20];
    f32 dt;
    u8 gap124[0x4C0];
    f32 radius;
};

extern "C" {
extern const char D_006BE248[];
s32 sprintf(char *, const char *, ...);
Name Octaword_fromText(const char *);
Object *entities_find_0020B130(const Name &);

void func_0046B39C(Object *p)
{
    char buf[32];
    for (s32 i = 0; i < 10; ++i) {
        sprintf(buf, D_006BE248, i);
        Object *other = entities_find_0020B130(Octaword_fromText(buf));
        if (other && other != p) {
            Vec4 a = other->origin;
            Vec4 b = p->pos;
            a[1] = 0.0f;
            Vec y = (Vec)(b[1] = 0.0f);
            Vec x = (Vec)a.q;
            f32 dist = Length(__builtin_mips5900_vsub(15, x, y, x));
            f32 diameter = p->radius * 2.0f;
            if (dist < diameter) {
                /* Every product is a new value (retail uses a new register for each); a full-mask operation
                   needs no merge source, so the new variable is its own. Only the difference reuses y. */
                Vec t = __builtin_mips5900_vsub(15, y, x, y);
                Vec push;
                push = __builtin_mips5900_vmulf(15, t, diameter, push);
                Vec r;
                r = __builtin_mips5900_vmulf(15, push, 1.0f / dist, r);
                r = __builtin_mips5900_vmulf(15, r, p->dt, r);
                p->pos.q = (u128)__builtin_mips5900_vadd(15, (Vec)p->pos.q, r, (Vec)p->pos.q);
            }
        }
    }
}
}
