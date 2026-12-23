#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: -mvu0-use-vf1-vf31 exposes the unit vector in vf0. */
register v4sf vz asm("vf0");

extern "C" void func_00441F40(void *);

/* Row order follows the quadword stores to the two stack matrices. */
struct Matrix {
    v4si x, y, z, w;
};

/* matching device: -fno-schedule-insns keeps the two sets of row stores interleaved. */
static inline void Identity(Matrix &out)
{
    Matrix m;
    func_00441F40(&m);
    v2di z = (v2di)(s128)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    out.w = (v4si)r3;
    out.y = (v4si)r1;
    m.y = (v4si)r1;
    out.z = (v4si)r2;
    out.x = (v4si)r0;
    m.w = (v4si)r3;
    m.x = (v4si)r0;
    m.z = (v4si)r2;
}

struct Name { s128 a, b; };
extern "C" {
void *func_00281870();
void *func_00281994(void *);
const char *lua_tostring(void *, int);
void Octaword_fromText(Name *, const char *);
void *func_0027F8CC(void *, Name *, void *, int);
}

extern "C" int script_create_bg(void *state)
{
    Name name;
    void *ctx = func_00281994(func_00281870());
    Octaword_fromText(&name, lua_tostring(state, 1));
    Matrix out;
    Identity(out);
    /* matching device: prepare the matrix address before the name argument. */
    register Matrix *matrix asm("a2") = &out;
    func_0027F8CC(ctx, &name, matrix, 1);
    return 0;
}
