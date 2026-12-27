/* Static construction of a table of text offsets. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline u128 makeVec4(f32 x, f32 y, f32 z, f32 w) {
    u128 xy, zw;
    /* matching device: pack two scalar lanes without a memory round trip. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

struct Vec4 { u128 q; };

extern "C" {
/* Fifteen groups of four rows; ApeThrowTitle_run adds row [group * 4 + i] to the position of its text line i. The horizontal
   shifts are written as pixels of a 256 pixel wide texture. */
extern Vec4 D_006968A0[60];
void apeThrowTitle_initStatics(s32 init, s32 priority);
}

void apeThrowTitle_initStatics(s32 init, s32 priority) {
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        /* matching device: the retail code addresses groups 9 and 10 onwards from their own pointers. */
        Vec4 *first = D_006968A0, *second = first + 36, *third = first + 40;
        first[0].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);
        first[1].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);
        first[2].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);
        first[3].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);

        first[4].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);
        first[5].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);
        first[6].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);
        first[7].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);

        first[8].q = makeVec4(9.0f / 256.0f, 0.0f, 0.0f, 0.0f);
        first[9].q = makeVec4(5.0f / 256.0f, 0.0f, 0.0f, 0.0f);
        first[10].q = makeVec4(3.0f / 256.0f, 0.0f, 0.0f, 0.0f);
        first[11].q = makeVec4(1.0f / 256.0f, 0.0f, 0.0f, 0.0f);

        first[12].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);
        first[13].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);
        first[14].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);
        first[15].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);

        first[16].q = makeVec4(10.0f / 256.0f, 0.0f, 0.0f, 0.0f);
        first[17].q = makeVec4(5.0f / 256.0f, 0.0f, 0.0f, 0.0f);
        first[18].q = makeVec4(19.0f / 256.0f, 0.0f, 0.0f, 0.0f);
        first[19].q = makeVec4(2.0f / 256.0f, 0.0f, 0.0f, 0.0f);

        first[20].q = makeVec4(12.0f / 256.0f, 0.0f, 0.0f, 0.0f);
        first[21].q = makeVec4(6.0f / 256.0f, 0.0f, 0.0f, 0.0f);
        first[22].q = makeVec4(13.0f / 256.0f, 0.0f, 0.0f, 0.0f);
        first[23].q = makeVec4(4.0f / 256.0f, 0.0f, 0.0f, 0.0f);

        first[24].q = makeVec4(10.0f / 256.0f, 0.0f, 0.0f, 0.0f);
        first[25].q = makeVec4(5.0f / 256.0f, 0.0f, 0.0f, 0.0f);
        first[26].q = makeVec4(16.0f / 256.0f, 0.0f, 0.0f, 0.0f);
        first[27].q = makeVec4(4.0f / 256.0f, 0.0f, 0.0f, 0.0f);

        first[28].q = makeVec4(13.0f / 256.0f, 0.0f, 0.0f, 0.0f);
        first[29].q = makeVec4(4.0f / 256.0f, 0.0f, 0.0f, 0.0f);
        first[30].q = makeVec4(5.0f / 256.0f, 0.0f, 0.0f, 0.0f);
        first[31].q = makeVec4(3.0f / 256.0f, 0.0f, 0.0f, 0.0f);

        first[32].q = makeVec4(5.0f / 256.0f, 0.0f, 0.0f, 0.0f);
        first[33].q = makeVec4(6.5f / 256.0f, 0.0f, 0.0f, 0.0f);
        first[34].q = makeVec4(21.5f / 256.0f, 0.0f, 0.0f, 0.0f);
        first[35].q = makeVec4(2.0f / 256.0f, 0.0f, 0.0f, 0.0f);

        second[0].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);
        second[1].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);
        second[2].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);
        second[3].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);

        third[0].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);
        third[1].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);
        third[2].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);
        third[3].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);

        third[4].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);
        third[5].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);
        third[6].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);
        third[7].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);

        third[8].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);
        third[9].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);
        third[10].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);
        third[11].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);

        third[12].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);
        third[13].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);
        third[14].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);
        third[15].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);

        third[16].q = makeVec4(10.0f / 256.0f, 0.0f, 0.0f, 0.0f);
        third[17].q = makeVec4(10.0f / 256.0f, 0.0f, 0.0f, 0.0f);
        third[18].q = makeVec4(16.0f / 256.0f, 0.0f, 0.0f, 0.0f);
        third[19].q = makeVec4(0.0f, 0.0f, 0.0f, 0.0f);
    }
}
