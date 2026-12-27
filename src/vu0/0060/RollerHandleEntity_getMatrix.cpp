/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
#include "game/entity/RollerHandleEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin. */
register Vec unit asm("vf0");

typedef simd::Octaword Name;
struct Matrix { s128 x, y, z, w; };

struct Work {
    Matrix base, joint, result;
    Name name;
    Matrix offset, temp;
};

extern "C" {
extern s128 D_0071BE60, D_0071BE70, D_0071BE80, D_0071BE90, D_0071BEA0, D_0071BED0, D_0071BF00;
extern Name D_0071BEB0, D_0071BEE0, D_0071BF10, D_0071BF30;
extern const char D_0071BF50[];
extern Vec D_00745200;
void Matrix_construct(Matrix *);
Vec *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void *Model_getMarks(Model *);
s32 LocatorSet_find(void *, const Name &);
s32 LocatorSet_getMatrix(void *, s32, Matrix *);
void luaParam_setNamespaceFromEntity(RollerHandleEntity *);
f32 luaParam_getNumber(const char *, f32);
}

static inline void translate(Matrix &copy, Matrix &m, s128 position, bool lifted = false)
{
    Matrix_construct(&m);
    Vec w;
    /* matching device: reserve a destination for the two masked moves. */
    if (lifted) {
        asm volatile("" : "=j"(w) : "r"(position));
        /* matching device: the second translation uses vf3 for its input. */
        register Vec source asm("vf3") = (Vec)position;
        w = __builtin_mips5900_vmove(7, source, w);
    } else {
        /* matching device: reserve the first translation destination without a move. */
        asm volatile("" : "=j"(w));
        w = __builtin_mips5900_vmove(7, (Vec)position, w);
    }
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 row = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(row, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = (s128)w;
    m.x = x;
    m.y = y;
    m.z = z;
    copy = m;
}

static inline s128 point(s128 pos)
{
    /* matching device: insert 1.0 into W while preserving XYZ. */
    s128 pair = m2c_ee_ppacw_bits(1.0f, pos);
    return m2c_ee_pcpyld(m2c_ee_prot3w(pair), pos);
}

static inline s128 transform(RollerHandleEntity *self, Vec p)
{
    Vec acc = __builtin_mips5900_vmulbc(15, self->secondMatrix[0], p, 1, self->secondMatrix[0]);
    acc = __builtin_mips5900_vmaddbc(15, acc, self->secondMatrix[1], p, 2, self->secondMatrix[1]);
    acc = __builtin_mips5900_vmaddbc(15, acc, self->secondMatrix[2], p, 4, self->secondMatrix[2]);
    return (s128)__builtin_mips5900_vmaddbc(15, acc, self->secondMatrix[3], p, 8, self->secondMatrix[3]);
}

extern "C" bool RollerHandleEntity_getMatrix(RollerHandleEntity *self, s128 key, Matrix *out)
{
    Work w;
    if (!self->secondModel) {
        translate(w.base, w.joint, self->position);
        *out = w.base;
        return true;
    }
    if (sameName(key, D_0071BE60)) {
        luaParam_setNamespaceFromEntity(self);
        f32 scale = luaParam_getNumber(D_0071BF50, 1.0f);
        Vec delta = __builtin_mips5900_vmulf(15, D_00745200, scale, D_00745200);
        s128 pos = transform(self, (Vec)point((s128)delta));
        translate(w.joint, w.base, point(pos));
        *out = w.joint;
        return true;
    }
    if (sameName(key, D_0071BE70) || sameName(key, D_0071BE80) || sameName(key, D_0071BE90)) {
        Matrix *joint = &w.joint;
        Matrix_construct(joint);
        if (!self->model)
            return false;
        void *parts = Model_getMarks(self->model);
        if (!parts) {
            translate(w.base, w.result, self->position);
            *out = w.base;
            return true;
        }
        /* matching device: keep the key and parts pointer in distinct registers. */
        asm("" : : "r"(parts));
        if (sameName(key, D_0071BEA0))
            w.name = D_0071BEB0;
        else if (sameName(key, D_0071BED0))
            w.name = D_0071BEE0;
        else if (sameName(key, D_0071BF00))
            w.name = D_0071BF10;
        else
            w.name = D_0071BF30;
        s32 index = LocatorSet_find(parts, w.name);
        if (index < 0) {
            Matrix *result = &w.result;
            Matrix *offset = &w.offset;
            translate(w.base, *offset, self->position);
            /* matching device: stage the constant pairs while the base is still being stored. */
            register f32 zero asm("t5") = 0.0f;
            /* matching device: hold the fallback height in the XY destination. */
            register f32 height asm("t4") = 30.0f;
            s128 xy;
            s128 zw;
            /* matching device: pack XY in t4 and ZW in s0 before combining the pairs. */
            asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(height), "r"(zero));
            /* matching device: reuse the zero word for both Z and W. */
            asm("ppacw %0,%1,%1" : "=r"(zw) : "r"(zero));
            translate(*offset, w.temp, m2c_ee_ppacw(zw, xy), true);
            Matrix_construct(result);
            Matrix_multiply(result, &w.base, offset);
            *out = w.result;
            return true;
        }
        LocatorSet_getMatrix(parts, index, joint);
        *out = w.joint;
        return true;
    }
    return false;
}
