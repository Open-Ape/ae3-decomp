/* DbgDraw::initialize(): builds an identity matrix from vf0 with qmfc2/prot3w/pcpyud (MMI builtins, default
   -Os -G0), stores it in D_00649310 through a local Matrix (out-of-line ctor at 0x00441F40, named _ZN6MatrixC1Ev in
   config/cpp_symbols.txt) and a returned M44 copy, then allocates the 0x4000-byte primitive buffer.
   vf0 is a file-scope register variable (a local one is folded into the prot3w by combine). The rows are a union of
   v4si/v2di: rows 0-2 are written as v2di and row 3 as v4si, which gives r3 and r0 the mode-change copies retail had;
   these decide local-alloc's register choice (r3 in t7) and sched1's order (the global's row 0 stored last). */
// DbgDraw::initialize(): resets the debug-draw matrix to identity and allocates the primitive buffer.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct M44 {
    v2di r0;
    v2di r1;
    v2di r2;
    v4si r3;
};

register v4sf vz asm("vf0");

struct Vec4 {
    union { v4si v; v2di d; };
    Vec4() {}
};

struct Matrix {
    Vec4 r[4];
    Matrix();
    Matrix &operator=(const M44 &o) { r[0].d = o.r0; r[1].d = o.r1; r[2].d = o.r2; r[3].v = o.r3; return *this; }
    void unit()
    {
        v2di z = (v2di)(__int128_t)0;
        v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
        v2di r1 = __builtin_mips5900_pcpyud(r3, z);
        v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
        v4si r2 = __builtin_mips5900_prot3w(r0);
        r[1].d = (v2di)r1;
        r[0].d = (v2di)r0;
        r[2].d = (v2di)r2;
        r[3].v = (v4si)r3;
    }
};

extern "C" {
extern Matrix D_00649310;
extern void *D_00649390;
extern void *D_00649394;
extern char D_006EADC0[];
extern char D_006EADE8[];
void *MemoryManager_allocate(s32 size, const char *file, const char *func);
}

static inline M44 Identity()
{
    Matrix m;
    M44 t;
    m.unit();
    t.r0 = m.r[0].d;
    t.r1 = m.r[1].d;
    t.r2 = m.r[2].d;
    t.r3 = m.r[3].v;
    return t;
}

struct DbgDraw { static void initialize(); };

void DbgDraw::initialize()
{
    Matrix &g = D_00649310;
    g = Identity();
    D_00649390 = D_00649394 = MemoryManager_allocate(0x4000, D_006EADE8, D_006EADC0);
}
