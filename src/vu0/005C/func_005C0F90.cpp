/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin. */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct Matrix { s128 x, y, z, w; };

/* Layout inferred from the position, name, model and fallback matrix accesses. */
struct Actor {
    u8 pad[0x30];
    Vec position;
    u8 pad40[0x400];
    Name settings;
    u8 pad460[0xE0];
    void *model;
    u8 pad544[0x17C];
    Matrix world;
};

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
void func_00441F40(Matrix *);
Vec *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void *func_00268AA4(void *);
s32 func_00256444(void *, const Name &);
s32 func_00256490(void *, s32, Matrix *);
void func_0037C27C(const Name *);
void func_0037C384(Actor *);
f32 func_0037B960(const char *, f32);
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

static inline s32 equalZero(s128 v)
{
    u64 inv = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(v, 0));
    s32 result;
    /* matching device: reduce the packed zero test to a single flag. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(inv));
    return result;
}

extern "C" bool func_005C0F90(Actor *self, s128 key, Matrix *out)
{
    Work w;
    if (m2c_ee_eq128(key, D_007161A0) || m2c_ee_eq128(key, D_007161B0) || m2c_ee_eq128(key, D_007161C0)) {
        func_00441F40(&w.joint);
        if (!self->model)
            return false;
        void *parts = func_00268AA4(self->model);
        if (!parts) {
            w.result = self->world;
            *out = w.result;
            return true;
        }
        if (m2c_ee_eq128(key, D_007161D0))
            w.name = D_007161E0;
        else if (m2c_ee_eq128(key, D_00716200))
            w.name = D_00716210;
        else if (m2c_ee_eq128(key, D_00716230))
            w.name = D_00716240;
        else
            w.name = D_00716260;
        s32 index = func_00256444(parts, w.name);
        if (index < 0) {
            Matrix *result = &w.result;
            /* matching device: prepare a0 while copying the first three rows. */
            register Matrix *temp asm("a0") = &w.temp;
            s128 rw = self->world.w;
            s128 rx = self->world.x;
            s128 ry = self->world.y;
            /* matching device: keep the last load in t7 until the four rows are ready. */
            register s128 rz asm("t7") = self->world.z;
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
            func_00441F40(temp);
            translate(w.offset, w.temp, offset);
            func_00441F40(result);
            func_00441F70(result, &w.base, &w.offset);
            *out = w.result;
            return true;
        }
        func_00256490(parts, index, &w.joint);
        *out = w.joint;
        return true;
    }
    if (m2c_ee_eq128(key, D_00716280)) {
        w.alternate = D_00716290;
        void *parts = func_00268AA4(self->model);
        if (parts) {
            /* matching device: set up the name in a1 before moving the model parts. */
            register Name *name asm("a1") = &w.alternate;
            /* matching device: finish setting up the alternate name before the call. */
            asm("" : "+r"(name));
            s32 index = func_00256444(parts, *name);
            if (index >= 0) {
                func_00256490(parts, index, out);
                goto found;
            }
        }
        {
            bool empty = equalZero(self->settings.lo) && equalZero(self->settings.hi);
            /* matching device: reuse s0 for the default value and both packed pairs. */
            register f32 zero asm("s0") = 0.0f;
            s32 present = !empty;
            if (present) {
                w.name = self->settings;
                func_0037C27C(&w.name);
            } else {
                func_0037C384(self);
            }
            s128 pos = (s128)self->position;
            f32 height = func_0037B960(D_007162B0, zero);
            /* matching device: pack XY before ZW to preserve the transfer from f0. */
            s128 xy = m2c_ee_ppacw_bits(height, zero);
            s128 zw = m2c_ee_ppacw_bits(zero, zero);
            Vec shift = (Vec)m2c_ee_ppacw(zw, xy);
            Vec sum = __builtin_mips5900_vadd(15, (Vec)pos, shift, shift);
            func_00441F40(&w.offset);
            translate(w.temp, w.offset, (s128)sum);
            *out = w.temp;
        }
    found:
        return true;
    }
    return false;
}
