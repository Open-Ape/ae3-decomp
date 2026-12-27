/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack lane pairs with ppacw. */
static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

/* matching device: bind the VU constant vector. */
register v4sf vz asm("vf0");

typedef struct { v4sf r[4]; } Matrix;
struct Object;
typedef struct { void *slot0, *slot4, *slot8; s32 (*getMatrix)(struct Object *, v4si, Matrix *); } VTable;
typedef struct Object { VTable *vt; } Object;

extern v4si D_00719270;
/* matching device: the second routine returns an object pointer; its definition returns the same value as an int. */
void Matrix_construct(Matrix *);
Object *getPlayer(void);

/* Returns the normalised forward direction of the current object, or +Z when there is none. */
v4sf getPlayerForward(void)
{
    Matrix m;
    Object *object = getPlayer();
    if (object) {
        v4sf forward, t, out, d;
        f32 inv;
        Matrix_construct(&m);
        object->vt->getMatrix(object, D_00719270, &m);
        forward = (v4sf)MakeVec4(0.0f, 0.0f, 1.0f, 0.0f);
        t = __builtin_mips5900_vmulbc(15, m.r[0], forward, 1, t);
        t = __builtin_mips5900_vmaddbc(15, t, m.r[1], forward, 2, t);
        t = __builtin_mips5900_vmaddbc(15, t, m.r[2], forward, 4, t);
        out = __builtin_mips5900_vmaddbc(15, t, m.r[3], forward, 8, out);
        d = __builtin_mips5900_vmul(15, out, out, d);
        d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
        d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
        inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
        return __builtin_mips5900_vmulf(15, out, inv, out);
    }
    return (v4sf)MakeVec4(0.0f, 0.0f, 1.0f, 0.0f);
}
