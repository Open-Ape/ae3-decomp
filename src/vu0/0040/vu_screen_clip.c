typedef float Vector[4] __attribute__((aligned(16)));

/* Two copies of 4096.0f supply the X and Y limits. The VU status register
   accumulates the results of the lower and upper bound comparisons. */
#define SCREEN_LIMIT "0x4580000045800000"
#define WAIT_STATUS "vnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\t"

int sceVu0ClipScreen(const Vector point)
{
    unsigned int status;
    __asm__ volatile(
        "vsub.xyzw $vf4, $vf0, $vf0\n\t"
        "dli %0, " SCREEN_LIMIT "\n\t"
        "lqc2 $vf7, 0(%1)\n\t"
        "qmtc2 %0, $vf6\n\t"
        "ctc2 $0, $vi16\n\t"
        "vsub.xyw $vf5, $vf7, $vf4\n\t"
        "vsub.xy $vf5, $vf6, $vf7\n\t"
        WAIT_STATUS
        "cfc2 %0, $vi16"
        : "=&r"(status) : "r"(point) : "memory");
    return status & 0xc0;
}

int sceVu0ClipScreen3(const Vector a, const Vector b, const Vector c)
{
    unsigned int status;
    __asm__ volatile(
        "vsub.xyzw $vf4, $vf0, $vf0\n\t"
        "dli %0, " SCREEN_LIMIT "\n\t"
        "lqc2 $vf6, 0(%1)\n\t"
        "lqc2 $vf8, 0(%2)\n\t"
        "lqc2 $vf9, 0(%3)\n\t"
        "qmtc2 %0, $vf7\n\t"
        "ctc2 $0, $vi16\n\t"
        "vsub.xyw $vf5, $vf6, $vf4\n\t"
        "vsub.xy $vf5, $vf7, $vf6\n\t"
        "vsub.xyw $vf5, $vf8, $vf4\n\t"
        "vsub.xy $vf5, $vf7, $vf8\n\t"
        "vsub.xyw $vf5, $vf9, $vf4\n\t"
        "vsub.xy $vf5, $vf7, $vf9\n\t"
        WAIT_STATUS
        "cfc2 %0, $vi16"
        : "=&r"(status) : "r"(a), "r"(b), "r"(c) : "memory");
    return status & 0xc0;
}

/* Test successive homogeneous points against the projected X, Y and W limits.
   The original pipelined loop preloads the next vector on every iteration. */
int sceVu0ClipAll(const Vector lower, const Vector upper, const Vector *matrix,
                  const Vector *points, int count)
{
    int clipped;
    __asm__ volatile(
        ".set push\n\t.set noreorder\n\t"
        "lqc2 $vf8, 0(%[points])\n\t"
        "lqc2 $vf4, 0(%[matrix])\n\t"
        "lqc2 $vf5, 16(%[matrix])\n\t"
        "lqc2 $vf6, 32(%[matrix])\n\t"
        "lqc2 $vf7, 48(%[matrix])\n\t"
        "lqc2 $vf9, 0(%[lower])\n\t"
        "lqc2 $vf10, 0(%[upper])\n\t"
        "lqc2 $vf11, 0(%[lower])\n\t"
        "lqc2 $vf12, 0(%[upper])\n\t"
        "1:\n\t"
        "vmulax.xyzw ACC, $vf4, $vf8x\n\t"
        "vmadday.xyzw ACC, $vf5, $vf8y\n\t"
        "vmaddaz.xyzw ACC, $vf6, $vf8z\n\t"
        "vmaddw.xyzw $vf8, $vf7, $vf8w\n\t"
        "vmulw.xyz $vf11, $vf9, $vf8w\n\t"
        "vmulw.xyz $vf12, $vf10, $vf8w\n\t"
        "vnop\n\tvnop\n\t"
        "ctc2 $0, $vi16\n\t"
        "vsub.xyw $vf11, $vf8, $vf11\n\t"
        "vsub.xyw $vf12, $vf12, $vf8\n\t"
        "vmove.w $vf11, $vf9\n\t"
        "vmove.w $vf12, $vf10\n\t"
        "vnop\n\t"
        "addi %[points], %[points], 16\n\t"
        "lqc2 $vf8, 0(%[points])\n\t"
        "addi %[count], %[count], -1\n\t"
        "cfc2 %[result], $vi16\n\t"
        "andi %[result], %[result], 0xc0\n\t"
        "beqz %[result], 2f\n\t nop\n\t"
        "bne $0, %[count], 1b\n\t nop\n\t"
        "addi %[result], $0, 1\n\t"
        "2:\n\t.set pop"
        : [result] "=&r"(clipped), [points] "+&r"(points), [count] "+&r"(count)
        : [lower] "r"(lower), [upper] "r"(upper), [matrix] "r"(matrix) : "memory");
    return clipped;
}
