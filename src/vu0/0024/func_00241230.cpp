#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
typedef float Vec __attribute__((vector_size(16)));

struct Matrix { Vec row[4]; };

/* matching device: vf0 supplies the zero vector. */
register Vec zero asm("vf0");

static inline Vec transform(const Matrix &m, const Vec &v)
{
    Vec t;
    t = __builtin_mips5900_vmulbc(15, m.row[0], v, 1, zero);
    t = __builtin_mips5900_vmaddbc(15, t, m.row[1], v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.row[2], v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, m.row[3], v, 8, zero);
}

/* Moves the cube from -1 to 1 by the matrix and returns the center and the half size of its bounding box. */
extern "C" void func_00241230(Matrix m, Vec *center, Vec *extent)
{
    s128 corners[8];
    corners[0] = m2c_ee_vec4_bits(-1.0f, -1.0f, -1.0f, 1.0f);
    corners[1] = m2c_ee_vec4_bits(1.0f, -1.0f, -1.0f, 1.0f);
    corners[2] = m2c_ee_vec4_bits(-1.0f, -1.0f, 1.0f, 1.0f);
    corners[3] = m2c_ee_vec4_bits(1.0f, -1.0f, 1.0f, 1.0f);
    corners[4] = m2c_ee_vec4_bits(-1.0f, 1.0f, -1.0f, 1.0f);
    corners[5] = m2c_ee_vec4_bits(1.0f, 1.0f, -1.0f, 1.0f);
    corners[6] = m2c_ee_vec4_bits(-1.0f, 1.0f, 1.0f, 1.0f);
    corners[7] = m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, 1.0f);

    Vec max, min;
    s32 i = 0;
    do {
        Vec p = transform(m, *(const Vec *)&corners[i]);
        if (i == 0) {
            max = __builtin_mips5900_vadd(7, zero, p, max);
            min = __builtin_mips5900_vadd(7, zero, p, min);
        } else {
            max = __builtin_mips5900_vmax(7, max, p, max);
            min = __builtin_mips5900_vmini(7, min, p, min);
        }
    } while (++i < 8);

    Vec sum, size;
    sum = __builtin_mips5900_vadd(7, max, min, sum);
    *center = __builtin_mips5900_vmulf(7, sum, 0.5f, sum);
    size = __builtin_mips5900_vsub(7, max, min, size);
    *extent = __builtin_mips5900_vmulf(7, size, 0.5f, size);
}
