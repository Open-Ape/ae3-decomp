/* matching device: -mvu0-use-vf1-vf31 enables vf0 and --param max-pending-list-length=8
 * preserves the order of the output and temporary matrix stores. */
#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"
typedef float Vec __attribute__((vector_size(16)));

/* The four aligned rows are inferred from the identity fallback. */
typedef struct { s128 x, y, z, w; } Matrix;
void Matrix_construct(void *);

typedef s32 (*Method)(void *, s128, Matrix *);
extern s128 D_0071C940;
void **getPlayer(void);

/* Matrix of the place where the player stands, or one without any movement if there is no player. */
void snapPlayer_getPlayerBase(s32 unused, Matrix *out)
{
    struct { Matrix copy, tmp; } work;
    Method **obj = (Method **)getPlayer();
    if (obj) {
        (*obj)[3](obj, D_0071C940, out);
    } else {
        Matrix_construct(&work.tmp);
        /* matching device: read the unit W lane from vf0. */
        register Vec origin asm("vf0");
        s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)origin));
        s128 y = m2c_ee_pcpyud(w, 0);
        /* matching device: store Y before rotating the remaining rows. */
        ((volatile Matrix *)out)->y = y;

        s128 x = m2c_ee_prot3w(y);
        s128 z = m2c_ee_prot3w(x);
        /* matching device: delay the W store until the Z rotation is ready. */
        asm("" : "+r"(w) : "r"(z), "m"(out->y));
        M2C_FIELD(&work.tmp, s128 *, 16) = y;
        out->x = x;
        /* matching device: keep the W write between the two rotated rows. */
        M2C_FIELD(out, volatile s128 *, 48) = w;
        M2C_FIELD(out, s128 *, 32) = z;
        work.tmp.w = w;
        work.tmp.x = x;
        work.tmp.z = z;
        work.copy = work.tmp;
    }
}
