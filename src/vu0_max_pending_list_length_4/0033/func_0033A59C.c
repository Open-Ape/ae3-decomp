#include "common.h"
#include "m2c_macros.h"

/* matching device: enable VU0 and limit the pending list to four for the row stores. */
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

/* The index scales by 64 bytes and the fallback holds four packed rows. */
typedef struct { u128 rows[4]; } Matrix;
/* matching device: keep the unit vector in VF0. */
register v4sf vz asm("vf0");
extern Matrix D_00741EB0;
extern s8 D_00741EA0;
void func_00441F40(void *);
s32 func_0023CDB4(void *);

static inline u128 rotate(u128 v)
{
    return (u128)__builtin_mips5900_prot3w((v4si)v);
}

static inline u128 pack(u128 a, u128 b)
{
    return (u128)__builtin_mips5900_pcpyud((v2di)a, (v2di)b);
}

Matrix *func_0033A59C(void **self, s32 i)
{
    if (!D_00741EA0) {
        Matrix m;
        u128 x, z;
        /* matching device: hold the two packed rows in t6 and t7 during rotation. */
        register u128 y asm("t6");
        register u128 w asm("t7");

        func_00441F40(&m);
        /* matching device: retain the guard store before packing the rows. */
        *(volatile s8 *)&D_00741EA0 = 1;
        u128 unit = rotate((u128)vz);
        w = pack(0, unit);
        y = pack(w, 0);
        /* matching device: hold both packed rows through the first rotation. */
        asm("" : "+r"(w) : "r"(y));
        D_00741EB0.rows[1] = y;
        /* matching device: complete the global store before rotating the row. */
        asm("" : "+r"(y) : "m"(D_00741EB0.rows[1]));
        x = rotate(y);
        z = rotate(x);
        /* matching device: finish rotating before copying the local row. */
        asm("" : "+r"(y) : "r"(z));
        m.rows[1] = y;
        D_00741EB0.rows[2] = z;
        D_00741EB0.rows[3] = w;
        /* matching device: publish the first row last. */
        asm("" : "+r"(x) : "m"(D_00741EB0.rows[3]));
        D_00741EB0.rows[0] = x;
        m.rows[3] = w;
        m.rows[0] = x;
        m.rows[2] = z;
    }
    if (!*self || i < 0)
        return &D_00741EB0;
    return (Matrix *)func_0023CDB4(M2C_FIELD(*self, void **, 0xFC)) + i;
}
