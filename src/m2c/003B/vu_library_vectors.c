/* Two groups of VU0 library entry points use the same vector operations. */
typedef float Vector[4] __attribute__((aligned(16)));
typedef int IntVector[4] __attribute__((aligned(16)));
typedef Vector Matrix[4];

static __inline__ __attribute__((always_inline))
void clear_vector(Vector out)
{
    __asm__ volatile("sq $0, 0(%0)" : : "r"(out) : "memory");
}

/* Sets all four parts of a vector to zero. */
void vu0_clearVector(Vector out)
{
    clear_vector(out);
}

/* Sets all four parts of a vector to zero. */
void I3dVector_clear(Vector out)
{
    clear_vector(out);
}

/* Sets red, green, blue and alpha of a colour to zero. No caller in the game. */
void I3dColor_clear(Vector out)
{
    clear_vector(out);
}

static __inline__ __attribute__((always_inline))
void clear_matrix(Matrix out)
{
    __asm__ volatile("sq $0, 0(%0)\n\tsq $0, 16(%0)\n\tsq $0, 32(%0)" : : "r"(out) : "memory");
    __asm__ volatile("sq $0, 48(%0)" : : "r"(out) : "memory");
}

/* Sets all sixteen numbers of a matrix to zero. No caller in the game. */
void vu0_clearMatrix(Matrix out)
{
    clear_matrix(out);
}

/* Sets all sixteen numbers of a matrix to zero. No caller in the game. */
void I3dMatrix_clear(Matrix out)
{
    clear_matrix(out);
}

/* Sets a vector to (0, 0, 0, 1): the point at the origin or a rotation by nothing. No caller in the game. */
/* Homogeneous origin. */
void I3dVector_setUnitW(Vector out)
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

/* Adds two vectors in all four parts. */
void vu0_addVectors(Vector out, const Vector a, const Vector b)
{
    add_vector(out, a, b);
}

/* Adds two vectors in all four parts. */
void I3dVector_add(Vector out, const Vector a, const Vector b)
{
    add_vector(out, a, b);
}

/* Adds two colours in all four parts, without a limit. No caller in the game. */
void I3dColor_add(Vector out, const Vector a, const Vector b)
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

/* Subtracts the second vector from the first in all four parts. */
void vu0_subtractVectors(Vector out, const Vector a, const Vector b)
{
    sub_vector(out, a, b);
}

/* Subtracts the second vector from the first in all four parts. No caller in the game. */
void I3dVector_subtract(Vector out, const Vector a, const Vector b)
{
    sub_vector(out, a, b);
}

/* Subtracts the second colour from the first in all four parts. No caller in the game. */
void I3dColor_subtract(Vector out, const Vector a, const Vector b)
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

/* Multiplies two vectors part by part; used to change the colours of a texture layer. */
void vu0_multiplyVectors(Vector out, const Vector a, const Vector b)
{
    mul_vector(out, a, b);
}

/* Multiplies two vectors part by part, for example a position by a scale. */
void I3dVector_multiply(Vector out, const Vector a, const Vector b)
{
    mul_vector(out, a, b);
}

/* Multiplies two colours part by part, for example to bring them into the range of the GS. */
void I3dColor_multiply(Vector out, const Vector a, const Vector b)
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

/* Turns four floating point numbers into whole numbers. No caller in the game. */
void vu0_floatToInt(IntVector out, const Vector in)
{
    ftoi0(out, in);
}

/* Turns four floating point numbers into whole numbers, for the colours in GS packets. */
void I3dVector_floatToInt(IntVector out, const Vector in)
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

/* Turns four floating point numbers into fixed point numbers with four fraction bits, as the GS wants positions. No
 * caller. */
void vu0_floatToFixed4(IntVector out, const Vector in)
{
    ftoi4(out, in);
}

/* Turns four floating point numbers into fixed point numbers with four fraction bits, for positions and texture
 * coordinates in GS packets. */
void I3dVector_floatToFixed4(IntVector out, const Vector in)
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

/* Turns four whole numbers into floating point numbers. No caller in the game. */
void vu0_intToFloat(Vector out, const IntVector in)
{
    itof0(out, in);
}

/* Turns four whole numbers into floating point numbers. No caller in the game. */
void I3dVector_intToFloat(Vector out, const IntVector in)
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

/* Turns four fixed point numbers with four fraction bits into floating point numbers. No caller in the game. */
void vu0_fixed4ToFloat(Vector out, const IntVector in)
{
    itof4(out, in);
}

/* Turns four fixed point numbers with four fraction bits into floating point numbers. No caller in the game. */
void I3dVector_fixed4ToFloat(Vector out, const IntVector in)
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

/* Multiplies all four parts of a vector by a number. */
void vu0_scaleVector(Vector out, const Vector in, float scalar)
{
    scale_vector(out, in, scalar);
}

/* Multiplies all four parts of a vector or quaternion by a number. */
void I3dVector_scale(Vector out, const Vector in, float scalar)
{
    scale_vector(out, in, scalar);
}

/* Multiplies all four parts of a colour by a number. No caller in the game. */
void I3dColor_scale(Vector out, const Vector in, float scalar)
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

/* Multiplies x, y and z of a vector by a number and keeps w. No caller in the game. */
void vu0_scaleVectorXYZ(Vector out, const Vector in, float scalar)
{
    scale_xyz(out, in, scalar);
}

/* Multiplies x, y and z of a vector by a number and keeps w; used for the division by w in projecting a point. */
void I3dVector_scaleXYZ(Vector out, const Vector in, float scalar)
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

/* Returns the dot product of two vectors; w is ignored. */
float vu0_dotProduct(const Vector a, const Vector b)
{
    return dot_xyz(a, b);
}

/* Returns the dot product of two vectors; w is ignored. */
float I3dVector_dotProduct(const Vector a, const Vector b)
{
    return dot_xyz(a, b);
}

/* Returns the length of a vector; w is ignored. No caller in the game. */
/* Length of the spatial components. */
float I3dVector_getLength(const Vector v)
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
