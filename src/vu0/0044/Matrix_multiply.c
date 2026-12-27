typedef float v4sf __attribute__((vector_size(16)));

/* Writes the product a * b of two 4x4 matrices to dst and returns dst; the result applies b first and then a. dst may
 * be one of the inputs. */
v4sf *Matrix_multiply(v4sf *dst, v4sf *a, v4sf *b) {
    v4sf a0 = a[0], a1 = a[1], a2 = a[2], a3 = a[3];
    v4sf b0 = b[0], b1 = b[1], b2 = b[2], b3 = b[3];
    v4sf t, r0, r1, r2, r3;
    t = __builtin_mips5900_vmulbc(15, a0, b0, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, a1, b0, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, a2, b0, 4, t);
    r0 = __builtin_mips5900_vmaddbc(15, t, a3, b0, 8, r0);
    dst[0] = r0;
    t = __builtin_mips5900_vmulbc(15, a0, b1, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, a1, b1, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, a2, b1, 4, t);
    r1 = __builtin_mips5900_vmaddbc(15, t, a3, b1, 8, r1);
    dst[1] = r1;
    t = __builtin_mips5900_vmulbc(15, a0, b2, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, a1, b2, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, a2, b2, 4, t);
    r2 = __builtin_mips5900_vmaddbc(15, t, a3, b2, 8, r2);
    dst[2] = r2;
    t = __builtin_mips5900_vmulbc(15, a0, b3, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, a1, b3, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, a2, b3, 4, t);
    r3 = __builtin_mips5900_vmaddbc(15, t, a3, b3, 8, r3);
    dst[3] = r3;
    return dst;
}
