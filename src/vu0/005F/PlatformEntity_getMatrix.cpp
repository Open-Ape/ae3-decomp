#include "game/entity/PlatformEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin. */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct Matrix { s128 x, y, z, w; };

extern "C" {
extern s128 D_0071AA80, D_0071AA90, D_0071AAA0, D_0071AAB0, D_0071AAC0, D_0071AAD0;
extern s128 D_0071AB00, D_0071AB30, D_0071AB80, D_0071AB90, D_0071ABA0;
extern Name D_0071AAE0, D_0071AB10, D_0071AB40, D_0071AB60, D_0071ABB0;
extern const char D_0071ABD0[];
void Matrix_construct(Matrix *);
Vec *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
s128 simd_Vector_make(f32, f32, f32, f32);
void *Model_getMarks(void *);
s32 LocatorSet_find(void *, const Name &);
s32 LocatorSet_getMatrix(void *, s32, Matrix *);
Matrix *PathMotion_getMatrix(void *);
void luaParam_setNamespaceFromEntity(PlatformEntity *);
s32 luaParam_getFlag(const char *);
s32 SnapPlayer_getMatrix(void *, Matrix *);
}

static inline void translate(Matrix &copy, Matrix &m, s128 position)
{
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)position, w);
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

static inline void multiply(Matrix &result, const Matrix &a, const Matrix &b)
{
    Matrix_construct(&result);
    Matrix_multiply(&result, &a, &b);
}

static inline void scale(Matrix &m, s128 v)
{
    Vec d = (Vec)v;
    m.x = (s128)__builtin_mips5900_vsub(14, d, d, d);
    m.y = (s128)__builtin_mips5900_vsub(13, d, d, d);
    m.z = (s128)__builtin_mips5900_vsub(11, d, d, d);
    m.w = (s128)unit;
}

extern "C" s32 PlatformEntity_getMatrix(PlatformEntity *self, s128 key, Matrix *out)
{
    Matrix joint;
    Name name;
    Matrix result, offset, temp;

    if (sameName(key, D_0071AA80) && (self->frames < 2 || self->updates < 2)) {
        *out = *PathMotion_getMatrix(self->mover);
        return true;
    }
    if (sameName(key, D_0071AA90))
    {
        *out = *(Matrix *)self->local;
        return true;
    }
    if (sameName(key, D_0071AAA0) || sameName(key, D_0071AAB0) || sameName(key, D_0071AAC0)) {
        if (self->updates >= 4 && self->frames >= 4) {
            Matrix_construct(&joint);
            if (!self->model)
                return false;
            void *parts = Model_getMarks(self->model);
            if (!parts)
            {
                *out = *(Matrix *)self->local;
                return true;
            }
            if (sameName(key, D_0071AAD0))
                name = D_0071AAE0;
            else if (sameName(key, D_0071AB00))
                name = D_0071AB10;
            else if (sameName(key, D_0071AB30))
                name = D_0071AB40;
            else
                name = D_0071AB60;
            s32 index = LocatorSet_find(parts, name);
            if (index < 0) {
                s128 shift = m2c_ee_vec4_bits(0, 30, 0, 0);
                Matrix_construct(&temp);
                translate(offset, temp, shift);
                multiply(result, *(Matrix *)self->local, offset);
                *out = result;
                return true;
            }
            LocatorSet_getMatrix(parts, index, &joint);
            *out = joint;
            return true;
        }
        Matrix_construct(&offset);
        scale(offset, simd_Vector_make(0, 0, 0, 0));
        temp = offset;
        *out = temp;
        return true;
    }
    if (self->updates > 0 && self->frames > 0) {
        if (sameName(key, D_0071AB80)) {
            luaParam_setNamespaceFromEntity(self);
            if (luaParam_getFlag(D_0071ABD0))
                return false;
            if (!self->snap) {
                *out = *(Matrix *)self->change;
                return true;
            }
            return SnapPlayer_getMatrix(self->snap, out);
        }
        if (sameName(key, D_0071AB90)) {
            *out = *(Matrix *)self->base;
            return true;
        }
        if (sameName(key, D_0071ABA0)) {
            Matrix_construct(&temp);
            if (!self->model)
                return false;
            void *parts = Model_getMarks(self->model);
            if (parts) {
                name = D_0071ABB0;
                s32 index = LocatorSet_find(parts, name);
                if (index >= 0) {
                    LocatorSet_getMatrix(parts, index, &temp);
                    *out = temp;
                    return true;
                }
            }
            *out = *(Matrix *)self->local;
            return true;
        }
        return false;
    }
    *out = *PathMotion_getMatrix(self->mover);
    return false;
}
