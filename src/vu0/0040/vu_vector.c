typedef float Vector[4] __attribute__((aligned(16)));
typedef int IntVector[4] __attribute__((aligned(16)));

/* Cross product with W cleared. */
void sceVu0OuterProduct(Vector out, const Vector a, const Vector b)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "lqc2 $vf5, 0(%1)\n\t"
        "vopmula.xyz ACC, $vf4, $vf5\n\t"
        "vopmsub.xyz $vf6, $vf5, $vf4\n\t"
        "vsub.w $vf6, $vf6, $vf6"
        : : "r"(a), "r"(b) : "memory");
    __asm__ volatile("sqc2 $vf6, 0(%0)" : : "r"(out) : "memory");
}

/* Component-wise sum. */
void sceVu0AddVector(Vector out, const Vector a, const Vector b)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "lqc2 $vf5, 0(%1)\n\t"
        "vadd.xyzw $vf6, $vf4, $vf5"
        : : "r"(a), "r"(b) : "memory");
    __asm__ volatile("sqc2 $vf6, 0(%0)" : : "r"(out) : "memory");
}

/* Component-wise difference. */
void sceVu0SubVector(Vector out, const Vector a, const Vector b)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "lqc2 $vf5, 0(%1)\n\t"
        "vsub.xyzw $vf6, $vf4, $vf5"
        : : "r"(a), "r"(b) : "memory");
    __asm__ volatile("sqc2 $vf6, 0(%0)" : : "r"(out) : "memory");
}

/* Component-wise product. */
void sceVu0MulVector(Vector out, const Vector a, const Vector b)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyzw $vf6, $vf4, $vf5"
        : : "r"(a), "r"(b) : "memory");
    __asm__ volatile("sqc2 $vf6, 0(%0)" : : "r"(out) : "memory");
}

/* Normalize XYZ and clear W. */
void sceVu0Normalize(Vector out, const Vector in)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "vmul.xyz $vf5, $vf4, $vf4\n\t"
        "vaddy.x $vf5, $vf5, $vf5y\n\t"
        "vaddz.x $vf5, $vf5, $vf5z\n\t"
        "vsqrt Q, $vf5x\n\t"
        "vwaitq\n\t"
        "vaddq.x $vf5, $vf0, Q\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vdiv Q, $vf0w, $vf5x\n\t"
        "vsub.xyzw $vf6, $vf0, $vf0\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf6, $vf4, Q"
        : : "r"(in) : "memory");
    __asm__ volatile("sqc2 $vf6, 0(%0)" : : "r"(out) : "memory");
}

/* Blend two vectors using t for a and 1-t for b. */
void sceVu0InterVector(Vector out, const Vector a, const Vector b, float t)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "lqc2 $vf5, 0(%1)\n\t"
        "mfc1 $8, %2\n\t"
        "qmtc2 $8, $vf6\n\t"
        "vaddw.x $vf7, $vf0, $vf0w\n\t"
        "vsub.x $vf8, $vf7, $vf6\n\t"
        "vmulax.xyzw ACC, $vf4, $vf6x\n\t"
        "vmaddx.xyzw $vf9, $vf5, $vf8x"
        : : "r"(a), "r"(b), "f"(t) : "$8", "memory");
    __asm__ volatile("sqc2 $vf9, 0(%0)" : : "r"(out) : "memory");
}

/* Divide all four lanes by a scalar. */
void sceVu0DivVector(Vector out, const Vector in, float scalar)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "mfc1 $8, %1\n\t"
        "qmtc2 $8, $vf5\n\t"
        "vdiv Q, $vf0w, $vf5x\n\t"
        "vwaitq\n\t"
        "vmulq.xyzw $vf4, $vf4, Q"
        : : "r"(in), "f"(scalar) : "$8", "memory");
    __asm__ volatile("sqc2 $vf4, 0(%0)" : : "r"(out) : "memory");
}

/* Divide XYZ by a scalar and retain W. */
void sceVu0DivVectorXYZ(Vector out, const Vector in, float scalar)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "mfc1 $8, %1\n\t"
        "qmtc2 $8, $vf5\n\t"
        "vdiv Q, $vf0w, $vf5x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf4, $vf4, Q"
        : : "r"(in), "f"(scalar) : "$8", "memory");
    __asm__ volatile("sqc2 $vf4, 0(%0)" : : "r"(out) : "memory");
}

/* Scale all four lanes. */
void sceVu0ScaleVector(Vector out, const Vector in, float scalar)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "mfc1 $8, %1\n\t"
        "qmtc2 $8, $vf5\n\t"
        "vmulx.xyzw $vf6, $vf4, $vf5x"
        : : "r"(in), "f"(scalar) : "$8", "memory");
    __asm__ volatile("sqc2 $vf6, 0(%0)" : : "r"(out) : "memory");
}

/* Scale XYZ and retain W. */
void sceVu0ScaleVectorXYZ(Vector out, const Vector in, float scalar)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "mfc1 $8, %1\n\t"
        "qmtc2 $8, $vf5\n\t"
        "vmulx.xyz $vf4, $vf4, $vf5x"
        : : "r"(in), "f"(scalar) : "$8", "memory");
    __asm__ volatile("sqc2 $vf4, 0(%0)" : : "r"(out) : "memory");
}

/* Convert to fixed point with four fractional bits. */
void sceVu0FTOI4Vector(IntVector out, const Vector in)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "vftoi4.xyzw $vf5, $vf4"
        : : "r"(in) : "memory");
    __asm__ volatile("sqc2 $vf5, 0(%0)" : : "r"(out) : "memory");
}

/* Convert floating-point lanes to integers. */
void sceVu0FTOI0Vector(IntVector out, const Vector in)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "vftoi0.xyzw $vf5, $vf4"
        : : "r"(in) : "memory");
    __asm__ volatile("sqc2 $vf5, 0(%0)" : : "r"(out) : "memory");
}

/* Convert four-fractional-bit fixed point to floats. */
void sceVu0ITOF4Vector(Vector out, const IntVector in)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "vitof4.xyzw $vf5, $vf4"
        : : "r"(in) : "memory");
    __asm__ volatile("sqc2 $vf5, 0(%0)" : : "r"(out) : "memory");
}

/* Convert integer lanes to floats. */
void sceVu0ITOF0Vector(Vector out, const IntVector in)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "vitof0.xyzw $vf5, $vf4"
        : : "r"(in) : "memory");
    __asm__ volatile("sqc2 $vf5, 0(%0)" : : "r"(out) : "memory");
}

/* Multiply and sum XYZ in vector-unit order. */
float sceVu0InnerProduct(const Vector a, const Vector b)
{
    float result;
    __asm__ volatile(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vmul.xyz $vf5, $vf4, $vf5\n\t"
        "vaddy.x $vf5, $vf5, $vf5y\n\t"
        "vaddz.x $vf5, $vf5, $vf5z\n\t"
        "qmfc2 $2, $vf5\n\t"
        "mtc1 $2, %0"
        : "=f"(result) : "r"(a), "r"(b) : "$2", "memory");
    return result;
}
