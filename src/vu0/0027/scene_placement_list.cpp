/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: vf0 supplies zero in XYZ and one in W. */
register Vec unit asm("vf0");

/* Layouts inferred from the placement loop. */
struct SceneName { s128 lo, hi; };
struct SceneItem {
    SceneName name;
    u8 pad20[0x12];
    u8 flag32, flag33;
};
struct SceneOwner;

struct Matrix {
    Words x, y, z;
    Vec w;
    Matrix() throw();
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    Matrix(Vec a, Vec b, Vec c, Vec d) { (Vec &)x = a; (Vec &)y = b; (Vec &)z = c; w = d; }
    void operator=(const Matrix &m)
    {
        (s128 &)x = (const s128 &)m.x;
        (s128 &)y = (const s128 &)m.y;
        (s128 &)z = (const s128 &)m.z;
        (s128 &)w = (const s128 &)m.w;
    }
};

struct Placement {
    SceneName name;
    s128 position, rotation, scale;
};
struct PlacementList {
    u32 magic;
    s32 unk4, unk8;
    s32 count;
    Placement entry[1];
};

extern "C" {
Matrix *func_00359E74(Matrix *, s128);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
SceneItem *func_0027F8CC(SceneOwner *, const SceneName &, const Matrix &, s32);
s32 func_0026B660(SceneItem *);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    func_00441F70(&m, &a, &b);
    return m;
}

static inline Matrix translation(s128 t)
{
    Matrix m;
    /* The two masked moves write all four lanes. */
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair zero = (Pair)(s128)0;
    Pair r3 = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair r1 = __builtin_mips5900_pcpyud(r3, zero);
    Words r0 = __builtin_mips5900_prot3w((Words)r1);
    Words r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = r0;
    m.y = (Words)r1;
    m.z = r2;
    return Matrix(m);
}

static inline Matrix scaling(s128 v)
{
    Matrix m;
    Vec s = (Vec)v;
    Vec z = __builtin_mips5900_vsub(11, s, s, s);
    Vec x = __builtin_mips5900_vsub(14, s, s, s);
    s = __builtin_mips5900_vsub(13, s, s, s);
    Vec one = unit;
    (Vec &)m.x = x; (Vec &)m.y = s; (Vec &)m.z = z; m.w = one;
    return Matrix((Vec)m.x, (Vec)m.y, (Vec)m.z, m.w);
}

extern "C" s32 func_0027FF84(SceneOwner *self, const SceneName &name, const PlacementList *list)
{
    if ((list->magic & 0xFFFFFF) != 0x53504F)
        return -1;
    const Placement *p = list->entry;
    for (s32 i = 0; i < list->count; ++i, ++p) {
        Matrix rotation, world;
        func_00359E74(&rotation, p->rotation);
        world = translation(p->position) * rotation * scaling(p->scale);
        SceneItem *item = func_0027F8CC(self, name, world, 0);
        item->name = p->name;
        item->flag32 = 1;
        item->flag33 = 0;
        func_0026B660(item);
    }
    return 0;
}
