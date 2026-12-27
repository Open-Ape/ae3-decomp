#include "common.h"

/* Packs a GS RGBAQ register value (r, g, b, a bytes; q float bits in the upper word). Its divergent
   int-to-long extension moves ("move aN,aN") are what EE GCC 030926 emits; 040921 folds them away. */
typedef unsigned long u_long;

u_long gs_packRgbaq(s32 r, s32 g, s32 b, s32 a, f32 q) {
    return (u_long)r | ((u_long)g << 8) | ((u_long)b << 16) | ((u_long)a << 24) | ((u_long)*(s32 *)&q << 32);
}
