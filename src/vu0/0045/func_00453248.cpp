#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 point interpolation. */
typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: keep the three delay nops before mtsab and extract the selected word with qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* matching device: replace w with one while preserving the other three lanes. */
static inline Vec Point(v4si v)
{
    v4si tmp;
    asm("ppacw %0,%1,%2" : "=r"(tmp) : "r"(1.0f), "r"(v));
    tmp = __builtin_mips5900_prot3w(tmp);
    return (Vec)__builtin_mips5900_pcpyld((v2di)tmp, (v2di)v);
}

/* matching device: keep both weighted inputs on VU0 through the final add. */
static inline Vec Blend(v4si a, v4si b, f32 t)
{
    Vec start = Point(a);
    Vec end = Point(b);
    Vec x = __builtin_mips5900_vmulf(15, start, 1.0f - t, start);
    Vec y = __builtin_mips5900_vmulf(15, end, t, end);
    return __builtin_mips5900_vadd(15, x, y, x);
}

/* Both named objects supply two rows at the same offsets as the output. */
struct Name { u128 part[2]; };
struct Item { u8 pad[0x30]; v4si a, b; };
struct Object { u8 pad[0x30]; Vec a, b; };

extern "C" {
extern const char D_006BA4D0[], D_006BA4C0[];
Vec4 func_00108830();
f32 func_001065E0(f32, f32, f32);
Name Octaword_fromText(const char *);
Item *func_0020BAE8(const Name &);

void func_00453248(Object *p)
{
    f32 t = func_001065E0(func_00108830()[0], -200.0f, -100.0f);
    Item *from = func_0020BAE8(Octaword_fromText(D_006BA4D0));
    Item *to = func_0020BAE8(Octaword_fromText(D_006BA4C0));
    if (from && to) {
        Vec a = Blend(from->a, to->a, t);
        p->b = Blend(from->b, to->b, t);
        p->a = a;
    }
}
}
