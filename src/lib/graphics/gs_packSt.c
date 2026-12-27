#include "common.h"

/* GS register packing helper: low word = float bits of x, high word = float bits of y */
typedef unsigned long u_long;

u_long gs_packSt(f32 x, f32 y) {
    return (u_long)*(u32 *)&x | ((u_long)*(u32 *)&y << 32);
}
