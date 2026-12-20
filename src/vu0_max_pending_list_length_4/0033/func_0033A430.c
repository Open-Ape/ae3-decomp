#include "m2c_ee_packed.h"

/* matching device: enable VU0 and limit the pending list to four for the row stores. */
typedef float v4sf __attribute__((vector_size(16)));

/* The fallback matrix holds four packed rows. */
typedef struct { u128 rows[4]; } Matrix;
/* matching device: keep the unit vector in VF0. */
register v4sf vz asm("vf0");
extern Matrix D_00741E60;
extern s8 D_00741E50;
void func_00441F40(void *);

Matrix *func_0033A430(u8 **self)
{
    if (!D_00741E50) {
        Matrix m;
        u128 x, z;
        /* matching device: hold the two packed rows in t6 and t7 during rotation. */
        register u128 y asm("t6");
        register u128 w asm("t7");

        func_00441F40(&m);
        /* matching device: retain the guard store before packing the rows. */
        *(volatile s8 *)&D_00741E50 = 1;
        u128 unit = m2c_ee_prot3w((u128)vz);
        w = m2c_ee_pcpyud(0, unit);
        y = m2c_ee_pcpyud(w, 0);
        /* matching device: hold both packed rows through the first rotation. */
        asm("" : "+r"(w) : "r"(y));
        D_00741E60.rows[1] = y;
        /* matching device: complete the global store before rotating the row. */
        asm("" : "+r"(y) : "m"(D_00741E60.rows[1]));
        x = m2c_ee_prot3w(y);
        z = m2c_ee_prot3w(x);
        /* matching device: finish rotating before copying the local row. */
        asm("" : "+r"(y) : "r"(z));
        m.rows[1] = y;
        D_00741E60.rows[2] = z;
        D_00741E60.rows[3] = w;
        D_00741E60.rows[0] = x;
        m.rows[3] = w;
        m.rows[0] = x;
        m.rows[2] = z;
    }
    return *self ? (Matrix *)(*self + 0x50) : &D_00741E60;
}
