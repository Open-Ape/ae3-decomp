/* Two groups of VU0 library entry points use the same vector operations. */
typedef float Vector[4] __attribute__((aligned(16)));
typedef int IntVector[4] __attribute__((aligned(16)));
typedef Vector Matrix[4];

static __inline__ __attribute__((always_inline))
void clear_vector(Vector out)
{
    __asm__ volatile("sq $0, 0(%0)" : : "r"(out) : "memory");
}

void func_003BD2C0(Vector out)
{
    clear_vector(out);
}

void func_003BDAE0(Vector out)
{
    clear_vector(out);
}

void func_003BDAE8(Vector out)
{
    clear_vector(out);
}

static __inline__ __attribute__((always_inline))
void clear_matrix(Matrix out)
{
    __asm__ volatile("sq $0, 0(%0)\n\tsq $0, 16(%0)\n\tsq $0, 32(%0)" : : "r"(out) : "memory");
    __asm__ volatile("sq $0, 48(%0)" : : "r"(out) : "memory");
}

void func_003BD2C8(Matrix out)
{
    clear_matrix(out);
}

void func_003BDB28(Matrix out)
{
    clear_matrix(out);
}

/* Homogeneous origin. */
void func_003BDAF0(Vector out)
{
    __asm__ volatile("sqc2 $vf0, 0(%0)" : : "r"(out) : "memory");
}

static __inline__ __attribute__((always_inline))
void add_vector(Vector out, const Vector a, const Vector b)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "lqc2 $vf5, 0(%1)\n\t"
        "vadd.xyzw $vf6, $vf4, $vf5"
        : : "r"(a), "r"(b) : "memory");
    __asm__ volatile("sqc2 $vf6, 0(%0)" : : "r"(out) : "memory");
}

void func_003BD398(Vector out, const Vector a, const Vector b)
{
    add_vector(out, a, b);
}

void func_003BDD38(Vector out, const Vector a, const Vector b)
{
    add_vector(out, a, b);
}

void func_003BDD50(Vector out, const Vector a, const Vector b)
{
    add_vector(out, a, b);
}

static __inline__ __attribute__((always_inline))
void sub_vector(Vector out, const Vector a, const Vector b)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "lqc2 $vf5, 0(%1)\n\t"
        "vsub.xyzw $vf6, $vf4, $vf5"
        : : "r"(a), "r"(b) : "memory");
    __asm__ volatile("sqc2 $vf6, 0(%0)" : : "r"(out) : "memory");
}

void func_003BD3B0(Vector out, const Vector a, const Vector b)
{
    sub_vector(out, a, b);
}

void func_003BDD68(Vector out, const Vector a, const Vector b)
{
    sub_vector(out, a, b);
}

void func_003BDD80(Vector out, const Vector a, const Vector b)
{
    sub_vector(out, a, b);
}

static __inline__ __attribute__((always_inline))
void mul_vector(Vector out, const Vector a, const Vector b)
{
    __asm__ volatile(
        "lqc2 $vf1, 0(%0)\n\t"
        "lqc2 $vf2, 0(%1)\n\t"
        "vmul.xyzw $vf3, $vf1, $vf2"
        : : "r"(a), "r"(b) : "memory");
    __asm__ volatile("sqc2 $vf3, 0(%0)" : : "r"(out) : "memory");
}

void func_003BD3E0(Vector out, const Vector a, const Vector b)
{
    mul_vector(out, a, b);
}

void func_003BDD98(Vector out, const Vector a, const Vector b)
{
    mul_vector(out, a, b);
}

void func_003BDDB0(Vector out, const Vector a, const Vector b)
{
    mul_vector(out, a, b);
}

static __inline__ __attribute__((always_inline))
void ftoi0(IntVector out, const Vector in)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "vftoi0.xyzw $vf4, $vf4"
        : : "r"(in) : "memory");
    __asm__ volatile("sqc2 $vf4, 0(%0)" : : "r"(out) : "memory");
}

void func_003BD4C0(IntVector out, const Vector in)
{
    ftoi0(out, in);
}

void func_003BDF30(IntVector out, const Vector in)
{
    ftoi0(out, in);
}

static __inline__ __attribute__((always_inline))
void ftoi4(IntVector out, const Vector in)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "vftoi4.xyzw $vf4, $vf4"
        : : "r"(in) : "memory");
    __asm__ volatile("sqc2 $vf4, 0(%0)" : : "r"(out) : "memory");
}

void func_003BD4D0(IntVector out, const Vector in)
{
    ftoi4(out, in);
}

void func_003BDF40(IntVector out, const Vector in)
{
    ftoi4(out, in);
}

static __inline__ __attribute__((always_inline))
void itof0(Vector out, const IntVector in)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "vitof0.xyzw $vf4, $vf4"
        : : "r"(in) : "memory");
    __asm__ volatile("sqc2 $vf4, 0(%0)" : : "r"(out) : "memory");
}

void func_003BD4E0(Vector out, const IntVector in)
{
    itof0(out, in);
}

void func_003BDF50(Vector out, const IntVector in)
{
    itof0(out, in);
}

static __inline__ __attribute__((always_inline))
void itof4(Vector out, const IntVector in)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "vitof4.xyzw $vf4, $vf4"
        : : "r"(in) : "memory");
    __asm__ volatile("sqc2 $vf4, 0(%0)" : : "r"(out) : "memory");
}

void func_003BD4F0(Vector out, const IntVector in)
{
    itof4(out, in);
}

void func_003BDF60(Vector out, const IntVector in)
{
    itof4(out, in);
}

static __inline__ __attribute__((always_inline))
void scale_vector(Vector out, const Vector in, float scalar)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "mfc1 $8, %1\n\t"
        "qmtc2 $8, $vf5\n\t"
        "vmulx.xyzw $vf6, $vf4, $vf5x"
        : : "r"(in), "f"(scalar) : "$8", "memory");
    __asm__ volatile("sqc2 $vf6, 0(%0)" : : "r"(out) : "memory");
}

void func_003BD338(Vector out, const Vector in, float scalar)
{
    scale_vector(out, in, scalar);
}

void func_003BDCC0(Vector out, const Vector in, float scalar)
{
    scale_vector(out, in, scalar);
}

void func_003BDCD8(Vector out, const Vector in, float scalar)
{
    scale_vector(out, in, scalar);
}

static __inline__ __attribute__((always_inline))
void scale_xyz(Vector out, const Vector in, float scalar)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%0)\n\t"
        "mfc1 $8, %1\n\t"
        "qmtc2 $8, $vf5\n\t"
        "vmulx.xyz $vf4, $vf4, $vf5x"
        : : "r"(in), "f"(scalar) : "$8", "memory");
    __asm__ volatile("sqc2 $vf4, 0(%0)" : : "r"(out) : "memory");
}

void func_003BD350(Vector out, const Vector in, float scalar)
{
    scale_xyz(out, in, scalar);
}

void func_003BDCF0(Vector out, const Vector in, float scalar)
{
    scale_xyz(out, in, scalar);
}

static __inline__ __attribute__((always_inline))
float dot_xyz(const Vector a, const Vector b)
{
    float result;
    __asm__ volatile(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vmul.xyz $vf6, $vf4, $vf5\n\t"
        "vaddy.x $vf6, $vf6, $vf6y\n\t"
        "vaddz.x $vf6, $vf6, $vf6z\n\t"
        "qmfc2 $2, $vf6\n\t"
        "mtc1 $2, %0"
        : "=f"(result) : "r"(a), "r"(b) : "$2", "memory");
    return result;
}

float func_003BD470(const Vector a, const Vector b)
{
    return dot_xyz(a, b);
}

float func_003BDEB0(const Vector a, const Vector b)
{
    return dot_xyz(a, b);
}

/* Length of the spatial components. */
float func_003BDED8(const Vector v)
{
    float result;
    __asm__ volatile(
        "lqc2 $vf4, 0(%1)\n\t"
        "vmul.xyz $vf6, $vf4, $vf4\n\t"
        "vaddy.x $vf6, $vf6, $vf6y\n\t"
        "vaddz.x $vf6, $vf6, $vf6z\n\t"
        "vsqrt Q, $vf6x\n\t"
        "vwaitq\n\t"
        "vaddq.x $vf6, $vf0, Q\n\t"
        "qmfc2 $2, $vf6\n\t"
        "mtc1 $2, %0"
        : "=f"(result) : "r"(v) : "$2", "memory");
    return result;
}
