typedef float Vector[4] __attribute__((aligned(16)));

/* Build an identity matrix by rotating the homogeneous basis vector. */
void sceVu0UnitMatrix(Vector *out)
{
    __asm__ volatile(
        "vsub.xyzw $vf4, $vf0, $vf0\n\t"
        "vadd.w $vf4, $vf4, $vf0\n\t"
        "vmr32.xyzw $vf5, $vf4\n\t"
        "vmr32.xyzw $vf6, $vf5\n\t"
        "vmr32.xyzw $vf7, $vf6\n\t"
        "sqc2 $vf4, 48(%0)\n\t"
        "sqc2 $vf5, 32(%0)\n\t"
        "sqc2 $vf6, 16(%0)"
        : : "r"(out) : "memory");
    __asm__ volatile("sqc2 $vf7, 0(%0)" : : "r"(out) : "memory");
}

/* Add a translation to the last row. Load every row before writing so out can alias in. */
void sceVu0TransMatrix(Vector *out, const Vector *in, const Vector offset)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 48(%0)\n\t"
        "lq $7, 0(%0)\n\t"
        "lq $8, 16(%0)\n\t"
        "lq $9, 32(%0)\n\t"
        "vadd.xyz $vf5, $vf5, $vf4\n\t"
        "sq $7, 0(%2)\n\t"
        "sq $8, 16(%2)\n\t"
        "sq $9, 32(%2)"
        : : "r"(in), "r"(offset), "r"(out) : "$7", "$8", "$9", "memory");
    __asm__ volatile("sqc2 $vf5, 48(%0)" : : "r"(out) : "memory");
}

/* Transpose the four rows in pairs. */
static inline void transpose_matrix(Vector *out, const Vector *in)
{
    register unsigned int last __asm__("$11") __attribute__((mode(TI)));
    __asm__ volatile(
        "lq $8, 0(%1)\n\t"
        "lq $9, 16(%1)\n\t"
        "lq $10, 32(%1)\n\t"
        "lq $11, 48(%1)\n\t"
        "pextlw $12, $9, $8\n\t"
        "pextuw $13, $9, $8\n\t"
        "pextlw $14, $11, $10\n\t"
        "pextuw $15, $11, $10\n\t"
        "pcpyld $8, $14, $12\n\t"
        "pcpyud $9, $12, $14\n\t"
        "pcpyld $10, $15, $13\n\t"
        "pcpyud %0, $13, $15\n\t"
        "sq $8, 0(%2)\n\t"
        "sq $9, 16(%2)\n\t"
        "sq $10, 32(%2)"
        : "=&r"(last) : "r"(in), "r"(out) : "$8", "$9", "$10", "$12", "$13", "$14", "$15", "memory");
    __asm__ volatile("sq %0, 48(%1)" : : "r"(last), "r"(out) : "memory");
}

/* The linked executable contains three copies of this SDK routine. */
void vu0_transposeMatrix(Vector *out, const Vector *in)
{
    transpose_matrix(out, in);
}

/* Exchanges rows and columns of a matrix. No caller in the game. */
void I3dMatrix_transpose(Vector *out, const Vector *in)
{
    transpose_matrix(out, in);
}

void sceVu0TransposeMatrix(Vector *out, const Vector *in)
{
    transpose_matrix(out, in);
}

/* Invert a rigid transform using the transposed rotation and negative rotated translation. */
void sceVu0InversMatrix(Vector *out, const Vector *in)
{
    __asm__ volatile(
        "lq $8, 0(%0)\n\t"
        "lq $9, 16(%0)\n\t"
        "lq $10, 32(%0)\n\t"
        "lqc2 $vf4, 48(%0)\n\t"
        "vmove.xyzw $vf5, $vf4\n\t"
        "vsub.xyz $vf4, $vf4, $vf4\n\t"
        "vmove.xyzw $vf9, $vf4\n\t"
        "qmfc2 $11, $vf4\n\t"
        "pextlw $12, $9, $8\n\t"
        "pextuw $13, $9, $8\n\t"
        "pextlw $14, $11, $10\n\t"
        "pextuw $15, $11, $10\n\t"
        "pcpyld $8, $14, $12\n\t"
        "pcpyud $9, $12, $14\n\t"
        "pcpyld $10, $15, $13\n\t"
        "qmtc2 $8, $vf6\n\t"
        "qmtc2 $9, $vf7\n\t"
        "qmtc2 $10, $vf8\n\t"
        "vmulax.xyz ACC, $vf6, $vf5x\n\t"
        "vmadday.xyz ACC, $vf7, $vf5y\n\t"
        "vmaddz.xyz $vf4, $vf8, $vf5z\n\t"
        "vsub.xyz $vf4, $vf9, $vf4\n\t"
        "sq $8, 0(%1)\n\t"
        "sq $9, 16(%1)\n\t"
        "sq $10, 32(%1)"
        : : "r"(in), "r"(out) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    __asm__ volatile("sqc2 $vf4, 48(%0)" : : "r"(out) : "memory");
}

/* A single quadword transfer preserves the bit pattern of all four lanes. */
void sceVu0CopyVector(Vector out, const Vector in)
{
    register unsigned int quad __asm__("$6") __attribute__((mode(TI)));
    __asm__ volatile("lq %0, 0(%1)" : "=r"(quad) : "r"(in) : "memory");
    __asm__ volatile("sq %0, 0(%1)" : : "r"(quad), "r"(out) : "memory");
}

/* Load all four rows before storing to permit overlapping matrices. */
void sceVu0CopyMatrix(Vector *out, const Vector *in)
{
    register unsigned int last __asm__("$9") __attribute__((mode(TI)));
    __asm__ volatile(
        "lq $6, 0(%1)\n\t"
        "lq $7, 16(%1)\n\t"
        "lq $8, 32(%1)\n\t"
        "lq %0, 48(%1)\n\t"
        "sq $6, 0(%2)\n\t"
        "sq $7, 16(%2)\n\t"
        "sq $8, 32(%2)"
        : "=&r"(last) : "r"(in), "r"(out) : "$6", "$7", "$8", "memory");
    __asm__ volatile("sq %0, 48(%1)" : : "r"(last), "r"(out) : "memory");
}
