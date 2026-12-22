/* matching device: -fforce-addr loads the address of each name into its own register. */
/* Static initialization of this unit's globals (the compiler's (initialize, priority) entry): two offsets and a
 * table of 22 32-byte names copied from constants. Names are inferred. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct Vec4 {
    v4si v;
};

struct Quad {
    u128 bits;
};

struct Name {
    Quad lo, hi;
};

static inline v4si makeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v2di xy, zw;
    /* matching device: pack the two float components into the low words. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

extern "C" {
extern Vec4 D_00730990, D_007309A0;
extern Name D_00730A10[22];
/* matching device: the 22 constants lie in one block; each is a separate object named by its offset in the block, so
   that each address is built on its own. */
extern const Name D_006CAC90;
extern const Name D_006CAC90_20 asm("D_006CAC90+0x20");
extern const Name D_006CAC90_40 asm("D_006CAC90+0x40");
extern const Name D_006CAC90_60 asm("D_006CAC90+0x60");
extern const Name D_006CAC90_80 asm("D_006CAC90+0x80");
extern const Name D_006CAC90_A0 asm("D_006CAC90+0xA0");
extern const Name D_006CAC90_C0 asm("D_006CAC90+0xC0");
extern const Name D_006CAC90_E0 asm("D_006CAC90+0xE0");
extern const Name D_006CAC90_100 asm("D_006CAC90+0x100");
extern const Name D_006CAC90_120 asm("D_006CAC90+0x120");
extern const Name D_006CAC90_140 asm("D_006CAC90+0x140");
extern const Name D_006CAC90_160 asm("D_006CAC90+0x160");
extern const Name D_006CAC90_180 asm("D_006CAC90+0x180");
extern const Name D_006CAC90_1A0 asm("D_006CAC90+0x1A0");
extern const Name D_006CAC90_1C0 asm("D_006CAC90+0x1C0");
extern const Name D_006CAC90_1E0 asm("D_006CAC90+0x1E0");
extern const Name D_006CAC90_200 asm("D_006CAC90+0x200");
extern const Name D_006CAC90_220 asm("D_006CAC90+0x220");
extern const Name D_006CAC90_240 asm("D_006CAC90+0x240");
extern const Name D_006CAC90_260 asm("D_006CAC90+0x260");
extern const Name D_006CAC90_280 asm("D_006CAC90+0x280");
extern const Name D_006CAC90_2A0 asm("D_006CAC90+0x2A0");

void func_0014A204(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        Name *names = D_00730A10;

        D_00730990.v = makeVec4(0.0f, 18.0f, 100.0f, 0.0f);
        D_007309A0.v = makeVec4(0.0f, 18.0f, 40.0f, 0.0f);
        names[0] = D_006CAC90;
        names[1] = D_006CAC90_20;
        names[2] = D_006CAC90_40;
        names[3] = D_006CAC90_60;
        names[4] = D_006CAC90_80;
        names[5] = D_006CAC90_A0;
        names[6] = D_006CAC90_C0;
        names[7] = D_006CAC90_E0;
        names[8] = D_006CAC90_100;
        names[9] = D_006CAC90_120;
        names[10] = D_006CAC90_140;
        names[11] = D_006CAC90_160;
        names[12] = D_006CAC90_180;
        names[13] = D_006CAC90_1A0;
        names[14] = D_006CAC90_1C0;
        names[15] = D_006CAC90_1E0;
        names[16] = D_006CAC90_200;
        names[17] = D_006CAC90_220;
        names[18] = D_006CAC90_240;
        names[19] = D_006CAC90_260;
        names[20] = D_006CAC90_280;
        names[21] = D_006CAC90_2A0;
    }
}
}
