#include "common.h"

typedef struct { u128 row[4]; } Matrix;
typedef struct { s16 *index; u8 pad[12]; } Link;
typedef struct { u8 pad[0x34]; u32 count; Link *links; } Group;
typedef struct { u8 pad[8]; Group *group; } Table;

/* matching device: VU0 microprogram call with interlocked result transfer */
static inline void compose(Matrix *out, const Matrix *parent, const Matrix *local)
{
    __asm__ volatile(
        "lqc2 $vf4,0(%1)\n\tpref 0,0(%2)\n\t"
        "lqc2 $vf5,16(%1)\n\tlqc2 $vf6,32(%1)\n\tlqc2 $vf7,48(%1)\n\t"
        "lqc2 $vf8,0(%2)\n\tlqc2 $vf9,16(%2)\n\t"
        "lqc2 $vf10,32(%2)\n\tlqc2 $vf11,48(%2)\n\t"
        "vcallms 0\n\tpref 0,0(%0)\n\tqmfc2.i $2,$vf3\n\t"
        "sqc2 $vf8,0(%0)\n\tsqc2 $vf9,16(%0)\n\t"
        "sqc2 $vf10,32(%0)\n\tsqc2 $vf11,48(%0)"
        : : "r"(out), "r"(parent), "r"(local) : "$2", "memory");
}

s32 I3dModelData_composeMatrices(u8 *p, Matrix *dst, const Matrix *src)
{
    Table *t = (Table *)(p + 16);
    u32 n = (t->group->count << 8) >> 8;
    u32 i = 0;
    Matrix *out = dst;
    if (!n) return 0;
again:
    {
        s32 parent;
        {
            /* matching device: stage the value in t6 before assignment. */
            Link *links = t->group->links;
            u32 off = i * 16;
            register s32 stage asm("t6") = *((Link *)((u8 *)links + off))->index;
            /* matching device: make the register binding visible to the compiler. */
            __asm__("" : "+r"(stage));
            parent = stage;
        }
        if (parent >= 0) {
            compose(out, dst + parent, src);
        } else {
            u128 a = src->row[0], b = src->row[1];
            u128 c = src->row[2], d = src->row[3];
            out->row[0] = a;
            out->row[1] = b;
            out->row[2] = c;
            out->row[3] = d;
        }
    }
    ++i;
    ++src;
    ++out;
    if (i < n) {
        goto again;
    }
    return 0;
}
