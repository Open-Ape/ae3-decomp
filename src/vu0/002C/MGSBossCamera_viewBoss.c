#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

typedef struct {
    v4sf r[4];
} Matrix;

typedef struct Obj Obj;
typedef struct {
    u8 pad[0xC];
    s32 (*getMatrix)(Obj *, u128, Matrix *);
} ObjVt;
struct Obj {
    ObjVt *vt;
};

typedef struct {
    v4sf a;
    v4sf b;
} Out;

extern u128 D_006F9980;
extern void Matrix_construct(Matrix *);

/* matching device: the game's inline Vec4(x, y, z, w) */
static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

/* Calculates the camera place that shows the elephant itself, used while it holds the player. */
void MGSBossCamera_viewBoss(Out *out, Obj *obj)
{
    Matrix m;

    Matrix_construct(&m);
    if (obj != 0 && (u8)obj->vt->getMatrix(obj, D_006F9980, &m)) {
        v4sf p = m.r[3];
        out->a = __builtin_mips5900_vadd(15, p, (v4sf)MakeVec4(0.0f, 50.0f, -140.0f, 0.0f), out->a);
        out->b = __builtin_mips5900_vadd(15, p, (v4sf)MakeVec4(0.0f, -20.0f, -30.0f, 0.0f), out->b);
    }
}
