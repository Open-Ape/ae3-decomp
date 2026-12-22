/* Sets a box to the bounds of every box in a list. Names are inferred; the layout is that of the 48-byte tree node of
 * func_0023A32C. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* The next node follows the center, the half size and one unused word. */
struct Node {
    u128 center, half;
    s32 pad20;
    Node *next;
};

static inline u128 pack(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack the scalar pairs before joining them into one quadword. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

/* The mask 7 selects x, y and z; the unset w components are never used. */
extern "C" void func_0023A728(Node *box, Node *n)
{
    u128 scale = pack(0.5f, 0.5f, 0.5f, 0.0f);
    Vec center = (Vec)n->center, half = (Vec)n->half;
    /* matching device: the declaration order and the shared scope fix the vector registers. */
    Vec high, low, upper, lower, size, sum;
    high = __builtin_mips5900_vadd(7, center, half, high);
    low = __builtin_mips5900_vsub(7, center, half, low);
    while ((n = n->next) != 0) {
        center = (Vec)n->center;
        half = (Vec)n->half;
        upper = __builtin_mips5900_vadd(7, center, half, upper);
        lower = __builtin_mips5900_vsub(7, center, half, lower);
        low = __builtin_mips5900_vmini(7, low, lower, low);
        high = __builtin_mips5900_vmax(7, high, upper, high);
    }
    sum = __builtin_mips5900_vadd(7, high, low, sum);
    size = __builtin_mips5900_vsub(7, high, low, size);
    Vec factor = (Vec)scale;
    box->half = (u128)__builtin_mips5900_vmul(15, size, factor, size);
    box->center = (u128)__builtin_mips5900_vmul(15, sum, factor, sum);
}
