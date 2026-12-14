#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

typedef long long v2di __attribute__((vector_size(16)));

static inline v4si SetW(v4si v, f32 w)
{
    v4si tmp;
    __asm__("ppacw %0,%1,%2" : "=r"(tmp) : "r"(w), "r"(v));
    tmp = __builtin_mips5900_prot3w(tmp);
    return (v4si)__builtin_mips5900_pcpyld((v2di)tmp, (v2di)v);
}

extern "C" {
void func_00441F40(void *);
void func_003A0038(void *, f32, f32, f32, f32);
}

struct B_0039FEC8 {
    u128 pos, dir, m[4], n[4], a[3], b[3];
    int id;
    f32 speed, range;
    B_0039FEC8();
};

B_0039FEC8::B_0039FEC8()
{
    func_00441F40(m);
    func_00441F40(n);
    pos = Q(SetW((v4si)(u128)0, 1.0f));
    dir = 0;
    func_003A0038(this, 1.0f, 1.0f, 1.0f, 1.0f);
    a[0] = 0;
    a[1] = 0;
    a[2] = 0;
    b[0] = 0;
    b[1] = 0;
    b[2] = 0;
    speed = 277.77771f;
    range = 400.0f;
}
