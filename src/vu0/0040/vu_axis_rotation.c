typedef float Vector[4] __attribute__((aligned(16)));

/* Private VU calling convention. The folded angle arrives in vf6.x, its sign
   flag in a3, and the two trigonometric components leave in vf4.xy. */
void _sceVu0ecossin(void)
{
    __asm__ volatile(
        "lui $8, %%hi(D_0069E2F0)\n\t"
        "addiu $8, $8, %%lo(D_0069E2F0)\n\t"
        "lqc2 $vf5, 0($8)\n\t"
        "vmr32.w $vf6, $vf6\n\t"
        "vaddx.x $vf4, $vf0, $vf6x\n\t"
        "vmul.x $vf6, $vf6, $vf6\n\t"
        "vmulx.yzw $vf4, $vf4, $vf0x\n\t"
        "vmulw.xyzw $vf8, $vf5, $vf6w\n\t"
        "vsub.xyzw $vf5, $vf0, $vf0\n\t"
        "vmulx.xyzw $vf8, $vf8, $vf6x\n\t"
        "vmulx.xyz $vf8, $vf8, $vf6x\n\t"
        "vaddw.x $vf4, $vf4, $vf8w\n\t"
        "vmulx.xy $vf8, $vf8, $vf6x\n\t"
        "vaddz.x $vf4, $vf4, $vf8z\n\t"
        "vmulx.x $vf8, $vf8, $vf6x\n\t"
        "vaddy.x $vf4, $vf4, $vf8y\n\t"
        "vaddx.x $vf4, $vf4, $vf8x\n\t"
        "vaddx.xy $vf4, $vf5, $vf4x\n\t"
        "vmul.x $vf7, $vf4, $vf4\n\t"
        "vsubx.w $vf7, $vf0, $vf7x\n\t"
        "vsqrt Q, $vf7w\n\t"
        "vwaitq\n\t"
        ".set push\n\t"
        ".set noreorder\n\t"
        "bnez $7, 1f\n\t"
        " vaddq.x $vf7, $vf0, Q\n\t"
        "b 2f\n\t"
        " vaddx.x $vf4, $vf5, $vf7x\n\t"
        "1: vsubx.x $vf4, $vf5, $vf7x\n\t"
        "2:\n\t"
        ".set pop\n\t"
        : : : "$8", "memory");
}

#define FOLD_ANGLE \
        ".set push\n\t" \
        ".set noreorder\n\t" \
        "mtc1 $0, $f0\n\t" \
        "c.lt.s %[angle], $f0\n\t" \
        "li.s $f0, 1.5707963267948966\n\t" \
        "bc1f 1f\n\t" \
        " nop\n\t" \
        "add.s %[angle], $f0, %[angle]\n\t" \
        "j 2f\n\t" \
        " li $7, 1\n\t" \
        "1: sub.s %[angle], $f0, %[angle]\n\t" \
        "move $7, $0\n\t" \
        "2: mfc1 $8, %[angle]\n\t" \
        "qmtc2 $8, $vf6\n\t" \
        "move $6, $31\n\t" \
        "jal _sceVu0ecossin\n\t" \
        " nop\n\t" \
        "move $31, $6\n\t"

#define ROTATE_ROWS \
        "li $7, 4\n\t" \
        "3: lqc2 $vf4, 0(%[in])\n\t" \
        "vmulax.xyzw ACC, $vf6, $vf4x\n\t" \
        "vmadday.xyzw ACC, $vf7, $vf4y\n\t" \
        "vmaddaz.xyzw ACC, $vf8, $vf4z\n\t" \
        "vmaddw.xyzw $vf5, $vf9, $vf4w\n\t" \
        "sqc2 $vf5, 0(%[out])\n\t" \
        "addi $7, $7, -1\n\t" \
        "addi %[in], %[in], 16\n\t" \
        "bne $0, $7, 3b\n\t" \
        " addi %[out], %[out], 16\n\t" \
        ".set pop\n\t"

void sceVu0RotMatrixZ(Vector *out, const Vector *in, float angle)
{
    __asm__ volatile(
        FOLD_ANGLE
        "vmove.xyzw $vf6, $vf5\n\t"
        "vmove.xyzw $vf7, $vf5\n\t"
        "vmove.xyzw $vf9, $vf0\n\t"
        "vsub.xyz $vf9, $vf9, $vf9\n\t"
        "vmr32.xyzw $vf8, $vf9\n\t"
        "vsub.zw $vf4, $vf4, $vf4\n\t"
        "vaddx.y $vf6, $vf5, $vf4x\n\t"
        "vaddy.x $vf6, $vf5, $vf4y\n\t"
        "vsubx.x $vf7, $vf5, $vf4x\n\t"
        "vaddy.y $vf7, $vf5, $vf4y\n\t"
        ROTATE_ROWS
        : [out] "+&r"(out), [in] "+&r"(in), [angle] "+f"(angle)
        : : "$6", "$7", "$8", "$f0", "memory");
}

void sceVu0RotMatrixX(Vector *out, const Vector *in, float angle)
{
    __asm__ volatile(
        FOLD_ANGLE
        "vmove.xyzw $vf6, $vf5\n\t"
        "vmove.xyzw $vf7, $vf5\n\t"
        "vmove.xyzw $vf8, $vf5\n\t"
        "vmove.xyzw $vf9, $vf5\n\t"
        "vaddw.x $vf6, $vf5, $vf0w\n\t"
        "vaddw.w $vf9, $vf5, $vf0w\n\t"
        "vsub.zw $vf4, $vf4, $vf4\n\t"
        "vaddx.z $vf7, $vf5, $vf4x\n\t"
        "vaddy.y $vf7, $vf5, $vf4y\n\t"
        "vsubx.y $vf8, $vf5, $vf4x\n\t"
        "vaddy.z $vf8, $vf5, $vf4y\n\t"
        ROTATE_ROWS
        : [out] "+&r"(out), [in] "+&r"(in), [angle] "+f"(angle)
        : : "$6", "$7", "$8", "$f0", "memory");
}

void sceVu0RotMatrixY(Vector *out, const Vector *in, float angle)
{
    __asm__ volatile(
        FOLD_ANGLE
        "vmove.xyzw $vf6, $vf5\n\t"
        "vmove.xyzw $vf7, $vf5\n\t"
        "vmove.xyzw $vf8, $vf5\n\t"
        "vmove.xyzw $vf9, $vf5\n\t"
        "vaddw.y $vf7, $vf5, $vf0w\n\t"
        "vaddw.w $vf9, $vf5, $vf0w\n\t"
        "vsub.zw $vf4, $vf4, $vf4\n\t"
        "vsubx.z $vf6, $vf5, $vf4x\n\t"
        "vaddy.x $vf6, $vf5, $vf4y\n\t"
        "vaddx.x $vf8, $vf5, $vf4x\n\t"
        "vaddy.z $vf8, $vf5, $vf4y\n\t"
        ROTATE_ROWS
        : [out] "+&r"(out), [in] "+&r"(in), [angle] "+f"(angle)
        : : "$6", "$7", "$8", "$f0", "memory");
}
