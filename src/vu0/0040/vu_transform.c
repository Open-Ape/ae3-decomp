typedef float Vector[4] __attribute__((aligned(16)));
typedef int ScreenPoint[4] __attribute__((aligned(16)));

#define LOAD_MATRIX \
    "lqc2 $vf4,  0(%[matrix])\n\t" \
    "lqc2 $vf5, 16(%[matrix])\n\t" \
    "lqc2 $vf6, 32(%[matrix])\n\t" \
    "lqc2 $vf7, 48(%[matrix])\n\t"

#define TRANSFORM_VECTOR \
    "lqc2 $vf8, 0(%[in])\n\t" \
    "vmulax.xyzw ACC, $vf4, $vf8x\n\t" \
    "vmadday.xyzw ACC, $vf5, $vf8y\n\t" \
    "vmaddaz.xyzw ACC, $vf6, $vf8z\n\t" \
    "vmaddw.xyzw $vf9, $vf7, $vf8w\n\t"

#define PROJECT_POINT \
    "vdiv Q, $vf0w, $vf9w\n\t" \
    "vwaitq\n\t" \
    "vmulq.xyz $vf9, $vf9, Q\n\t" \
    "beqz %[mode], 2f\n\t" \
    " vftoi4.xyzw $vf10, $vf9\n\t" \
    "vftoi0.zw $vf10, $vf9\n\t" \
    "2:\n\t"

#define NEXT_VECTOR \
    "addi %[count], %[count], -1\n\t" \
    "addi %[in], %[in], 16\n\t" \
    "bne $0, %[count], 1b\n\t" \
    " addi %[out], %[out], 16\n\t"

void sceVu0MulMatrix(Vector *out, const Vector *matrix, const Vector *in)
{
    register int count __asm__("$7");
    __asm__ volatile(
        ".set push\n\t.set noreorder\n\t"
        LOAD_MATRIX
        "li %[count], 4\n\t"
        "1:\n\t" TRANSFORM_VECTOR
        "sqc2 $vf9, 0(%[out])\n\t"
        NEXT_VECTOR
        ".set pop"
        : [out] "+&r"(out), [in] "+&r"(in), [count] "=&r"(count)
        : [matrix] "r"(matrix) : "memory");
}

void sceVu0RotTransPersN(ScreenPoint *out, const Vector *matrix, const Vector *in, int count, int mode)
{
    __asm__ volatile(
        ".set push\n\t.set noreorder\n\t"
        LOAD_MATRIX
        "1:\n\t" TRANSFORM_VECTOR PROJECT_POINT
        "sqc2 $vf10, 0(%[out])\n\t"
        NEXT_VECTOR
        ".set pop"
        : [out] "+&r"(out), [in] "+&r"(in), [count] "+&r"(count)
        : [matrix] "r"(matrix), [mode] "r"(mode) : "memory");
}

void sceVu0RotTransPers(ScreenPoint out, const Vector *matrix, const Vector in, int mode)
{
    __asm__ volatile(
        LOAD_MATRIX TRANSFORM_VECTOR
        "vdiv Q, $vf0w, $vf9w\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf9, $vf9, Q\n\t"
        "vftoi4.xyzw $vf10, $vf9"
        : : [matrix] "r"(matrix), [in] "r"(in) : "memory");
    if (mode)
        __asm__ volatile("vftoi0.zw $vf10, $vf9");
    __asm__ volatile("sqc2 $vf10, 0(%0)" : : "r"(out) : "memory");
}

/* Apply the four matrix rows to a single homogeneous vector. */
void sceVu0ApplyMatrix(Vector out, const Vector *matrix, const Vector in)
{
    __asm__ volatile(LOAD_MATRIX TRANSFORM_VECTOR
        : : [matrix] "r"(matrix), [in] "r"(in) : "memory");
    __asm__ volatile("sqc2 $vf9, 0(%0)" : : "r"(out) : "memory");
}
