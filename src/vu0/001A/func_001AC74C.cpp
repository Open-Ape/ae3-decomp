/* matching device: -mvu0-use-vf1-vf31 enables VU0 vector arithmetic. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

/* matching device: VU constant register */
register v4sf vz asm("vf0");

struct Matrix {
    u128 r[4];
};

extern "C" {
void func_00441F40(void *);
v4sf *func_00441F70(void *, const void *, const void *);
u128 func_0044BD3C(f32, f32, f32, f32);
}

struct ScaleMatrix {
    v4sf r[4];
    ScaleMatrix() {}
    /* matching device: copy the three scale rows and supply the last row from vf0. */
    ScaleMatrix(const ScaleMatrix &m)
    {
        r[0] = m.r[0];
        r[1] = m.r[1];
        r[2] = m.r[2];
        r[3] = vz;
    }
};

static inline ScaleMatrix Scale(f32 k)
{
    ScaleMatrix m;
    func_00441F40(&m);
    v4sf v = (v4sf)func_0044BD3C(k, k, k, 0.0f);
    m.r[0] = __builtin_mips5900_vsub(14, v, v, v);
    m.r[1] = __builtin_mips5900_vsub(13, v, v, v);
    m.r[2] = __builtin_mips5900_vsub(11, v, v, v);
    ScaleMatrix result = m;
    /* matching device: finish the temporary as well as its returned copy. */
    m.r[3] = vz;
    return result;
}

static inline Matrix operator*(const Matrix &a, const ScaleMatrix &b)
{
    Matrix r;
    func_00441F40(&r);
    func_00441F70(&r, &a, &b);
    return r;
}

/* Layout inferred from the matrix and model accesses. */
struct Object {
    u8 pad[0xA4];
    void *handle;
    u8 gap[4];
    f32 scale;
};
extern "C" void func_00184F64(Object *, Matrix *);
extern "C" void func_00267F8C(void *, const Matrix &);

static inline f32 length(v4sf v)
{
    v4sf square = __builtin_mips5900_vmul(15, v, v, v);
    v4sf sum = __builtin_mips5900_vaddbc(11, square, square, 2, square);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    f32 x;
    /* matching device: read the low word of the sum as a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(sum));
    return __builtin_sqrtf(x);
}

extern "C" void func_001AC74C(Object *self, const Matrix &input)
{
    if (self->handle) {
        if (self->scale != 0.0f) {
            f32 k = length((v4sf)input.r[0]);
            Matrix base;
            func_00441F40(&base);
            func_00184F64(self, &base);
            func_00267F8C(self->handle, base * Scale(k));
        } else {
            func_00267F8C(self->handle, input);
        }
    }
}
