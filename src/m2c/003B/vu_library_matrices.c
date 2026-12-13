/* Two groups of VU0 library entry points use the same matrix operations. */
typedef float Vector[4] __attribute__((aligned(16)));
typedef Vector Matrix[4];


static __inline__ __attribute__((always_inline))
void identity(Matrix out)
{
    __asm__ volatile(
        "vmr32.xyzw $vf5, $vf0\n\t"
        "vmr32.xyzw $vf6, $vf5\n\t"
        "vmr32.xyzw $vf7, $vf6\n\t"
        "sqc2 $vf0, 48(%0)\n\t"
        "sqc2 $vf5, 32(%0)\n\t"
        "sqc2 $vf6, 16(%0)"
        : : "r"(out) : "memory");
    __asm__ volatile("sqc2 $vf7, 0(%0)" : : "r"(out) : "memory");
}

void func_003BD318(Matrix out)
{
    identity(out);
}

void func_003BDCA0(Matrix out)
{
    identity(out);
}

static __inline__ __attribute__((always_inline))
void translate(Matrix out, const Matrix in, const Vector offset)
{
    if ((const void *)out != (const void *)in) {
        typedef int Quad __attribute__((mode(TI)));
        const Quad *src = (const Quad *)in;
        Quad *dst = (Quad *)out;
        Quad x = src[0], y = src[1], z = src[2];
        dst[0] = x;
        dst[1] = y;
        dst[2] = z;
    }
    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "lqc2 $vf5, 48(%1)\n\t"
        "vadd.xyz $vf5, $vf5, $vf4"
        : : "r"(offset), "r"(in) : "memory");
    __asm__ volatile("sqc2 $vf5, 48(%0)" : : "r"(out) : "memory");
}

void func_003BD500(Matrix out, const Matrix in, const Vector offset)
{
    translate(out, in, offset);
}

void func_003BDF70(Matrix out, const Matrix in, const Vector offset)
{
    translate(out, in, offset);
}

/* Scale each basis vector. The affine version preserves the translation. */
static __inline__ __attribute__((always_inline))
void scale_matrix(Matrix out, const Matrix in, const Vector scale, int affine)
{
    __asm__ volatile(
        "lqc2 $vf5, 0(%0)\n\t"
        "lqc2 $vf1, 0(%1)\n\t"
        "lqc2 $vf2, 16(%1)\n\t"
        "lqc2 $vf3, 32(%1)\n\t"
        "lqc2 $vf4, 48(%1)\n\t"
        "vmulx.xyzw $vf1, $vf1, $vf5x\n\t"
        "vmuly.xyzw $vf2, $vf2, $vf5y\n\t"
        "vmulz.xyzw $vf3, $vf3, $vf5z"
        : : "r"(scale), "r"(in) : "memory");
    if (!affine)
        __asm__ volatile("vmulw.xyzw $vf4, $vf4, $vf5w");
    __asm__ volatile(
        "sqc2 $vf1, 0(%0)\n\t"
        "sqc2 $vf2, 16(%0)\n\t"
        "sqc2 $vf3, 32(%0)"
        : : "r"(out) : "memory");
    __asm__ volatile("sqc2 $vf4, 48(%0)" : : "r"(out) : "memory");
}

void func_003BD8C0(Matrix out, const Matrix in, const Vector scale)
{
    scale_matrix(out, in, scale, 0);
}

void func_003BE370(Matrix out, const Matrix in, const Vector scale)
{
    scale_matrix(out, in, scale, 0);
}

void func_003BD8F8(Matrix out, const Matrix in, const Vector scale)
{
    scale_matrix(out, in, scale, 1);
}

void func_003BE3A8(Matrix out, const Matrix in, const Vector scale)
{
    scale_matrix(out, in, scale, 1);
}

/* Rigid inverse: transpose the basis and negate the transformed translation. */

static __inline__ __attribute__((always_inline))
void inverse_rigid(Matrix out, const Matrix in)
{
    __asm__ volatile(
        "lq $8, 0(%1)\n\t"
        "lq $9, 16(%1)\n\t"
        "lq $10, 32(%1)\n\t"
        "lqc2 $vf4, 48(%1)\n\t"
        "vmove.xyzw $vf5, $vf4\n\t"
        "vsub.xyz $vf4, $vf4, $vf4\n\t"
        "vmove.xyzw $vf9, $vf4\n\t"
        "qmfc2 $11, $vf4\n\t"
        /* Interleave pairs of columns, then join the low and high halves. */
        "pextlw $12, $9, $8\n\t"
        "pextuw $13, $9, $8\n\t"
        "pextlw $14, $11, $10\n\t"
        "pextuw $15, $11, $10\n\t"
        "pcpyld $8, $14, $12\n\t"
        "pcpyud $9, $12, $14\n\t"
        "pcpyld $10, $15, $13\n\t"
        "vmove.w $vf4, $vf0\n\t"
        "qmtc2 $8, $vf6\n\t"
        "qmtc2 $9, $vf7\n\t"
        "qmtc2 $10, $vf8\n\t"
        "vmulax.xyz ACC, $vf6, $vf5x\n\t"
        "vmadday.xyz ACC, $vf7, $vf5y\n\t"
        "vmaddz.xyz $vf4, $vf8, $vf5z\n\t"
        "vsub.xyz $vf4, $vf9, $vf4\n\t"
        "sq $8, 0(%0)\n\t"
        "sq $9, 16(%0)\n\t"
        "sq $10, 32(%0)"
        : : "r"(out), "r"(in)
        : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    __asm__ volatile("sqc2 $vf4, 48(%0)" : : "r"(out) : "memory");
}

void func_003BD5D8(Matrix out, const Matrix in)
{
    inverse_rigid(out, in);
}

void func_003BE048(Matrix out, const Matrix in)
{
    inverse_rigid(out, in);
}
