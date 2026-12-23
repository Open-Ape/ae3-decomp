#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

/* matching device: ppacw asm builds the vector constant in GPRs as retail does */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

struct Name {
    u128 a;
    u128 b;
    Name(const Name &o) : a(o.a), b(o.b) {}
};

typedef struct Cam {
    u8 pad0[0x30];
    v4sf pos;
} Cam;

typedef struct Obj {
    u8 pad0[4];
    const char *name;
} Obj;

extern "C" {
Cam *getPlayer(void);
Name Octaword_fromText(const char *);
struct Ret16 {
    u128 v;
    Ret16(const Ret16 &o) : v(o.v) {}
};
Ret16 func_00165578(Name, v4sf);
}

/* matching device: identity reference helper forces the by-value copy of the temporary (retail lq/sq copy) */
static inline const Name &Ref(const Name &n)
{
    return n;
}

extern "C" void func_0044FCC8(Obj *self)
{
    v4sf pos = __builtin_mips5900_vadd(15, getPlayer()->pos, (v4sf)MakeVec4(0.0f, 20.0f, 20.0f, 0.0f), pos);
    func_00165578(Ref(Octaword_fromText(self->name)), pos);
}
