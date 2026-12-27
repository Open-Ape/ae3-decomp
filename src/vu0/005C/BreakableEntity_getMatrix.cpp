/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
#include "game/entity/BreakableEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin. */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct Matrix { s128 x, y, z, w; };

struct Work {
    Matrix joint, result;
    Name name;
    Matrix base, offset, temp;
    Name alternate;
};

extern "C" {
extern s128 D_007161A0, D_007161B0, D_007161C0, D_007161D0, D_00716200, D_00716230, D_00716280;
extern Name D_007161E0, D_00716210, D_00716240, D_00716260, D_00716290;
extern const char D_007162B0[];
void Matrix_construct(Matrix *);
Vec *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void *Model_getMarks(void *);
s32 LocatorSet_find(void *, const Name &);
s32 LocatorSet_getMatrix(void *, s32, Matrix *);
void luaParam_setNamespaceFromName(const Name *);
void luaParam_setNamespaceFromEntity(BreakableEntity *);
f32 luaParam_getNumber(const char *, f32);
}

static inline void translate(Matrix &copy, Matrix &m, s128 position)
{
    Vec w;
    /* matching device: reserve a destination for the two masked moves. */
    asm volatile("" : "=j"(w));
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

extern "C" bool BreakableEntity_getMatrix(BreakableEntity *self, s128 key, Matrix *out)
{
    Work w;
    if (sameName(key, D_007161A0) || sameName(key, D_007161B0) || sameName(key, D_007161C0)) {
        Matrix_construct(&w.joint);
        if (!self->model)
            return false;
        void *parts = Model_getMarks(self->model);
        if (!parts) {
            w.result = (Matrix &)self->world[0];
            *out = w.result;
            return true;
        }
        if (sameName(key, D_007161D0))
            w.name = D_007161E0;
        else if (sameName(key, D_00716200))
            w.name = D_00716210;
        else if (sameName(key, D_00716230))
            w.name = D_00716240;
        else
            w.name = D_00716260;
        s32 index = LocatorSet_find(parts, w.name);
        if (index < 0) {
            Matrix *result = &w.result;
            /* matching device: prepare a0 while copying the first three rows. */
            register Matrix *temp asm("a0") = &w.temp;
            s128 rw = self->world[3];
            s128 rx = self->world[0];
            s128 ry = self->world[1];
            /* matching device: keep the last load in t7 until the four rows are ready. */
            register s128 rz asm("t7") = self->world[2];
            /* matching device: keep the first three rows live with the destination. */
            asm("" : : "r"(temp), "r"(rw), "r"(rx), "r"(ry));
            /* matching device: complete the loads before the first store. */
            asm("" : "+r"(rx), "+r"(ry), "+r"(rz) : "r"(rw));
            w.base.x = rx;
            w.base.y = ry;
            w.base.z = rz;
            w.base.w = rw;
            /* matching device: finish the matrix copy before packing the offset. */
            asm("" : "+m"(w.base));
            s128 offset = m2c_ee_vec4_bits(0, 30, 0, 0);
            Matrix_construct(temp);
            translate(w.offset, w.temp, offset);
            Matrix_construct(result);
            Matrix_multiply(result, &w.base, &w.offset);
            *out = w.result;
            return true;
        }
        LocatorSet_getMatrix(parts, index, &w.joint);
        *out = w.joint;
        return true;
    }
    if (sameName(key, D_00716280)) {
        w.alternate = D_00716290;
        void *parts = Model_getMarks(self->model);
        if (parts) {
            /* matching device: set up the name in a1 before moving the model parts. */
            register Name *name asm("a1") = &w.alternate;
            /* matching device: finish setting up the alternate name before the call. */
            asm("" : "+r"(name));
            s32 index = LocatorSet_find(parts, *name);
            if (index >= 0) {
                LocatorSet_getMatrix(parts, index, out);
                goto found;
            }
        }
        {
            bool empty = emptyName(self->settings.section.lo) && emptyName(self->settings.section.hi);
            /* matching device: reuse s0 for the default value and both packed pairs. */
            register f32 zero asm("s0") = 0.0f;
            s32 present = !empty;
            if (present) {
                w.name = (Name &)self->settings.section;
                luaParam_setNamespaceFromName(&w.name);
            } else {
                luaParam_setNamespaceFromEntity(self);
            }
            s128 pos = self->position;
            f32 height = luaParam_getNumber(D_007162B0, zero);
            /* matching device: pack XY before ZW to preserve the transfer from f0. */
            s128 xy = m2c_ee_ppacw_bits(height, zero);
            s128 zw = m2c_ee_ppacw_bits(zero, zero);
            Vec shift = (Vec)m2c_ee_ppacw(zw, xy);
            Vec sum = __builtin_mips5900_vadd(15, (Vec)pos, shift, shift);
            Matrix_construct(&w.offset);
            translate(w.temp, w.offset, (s128)sum);
            *out = w.temp;
        }
    found:
        return true;
    }
    return false;
}
