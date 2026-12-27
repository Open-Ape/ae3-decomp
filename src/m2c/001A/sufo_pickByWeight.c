#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
s32 Random_int();
extern M2C_UNK gameRandom;

/* Draws a random index by cumulative weight or returns minus one if no interval contains the draw. */
s32 sufo_pickByWeight(s32 *arg0, s32 arg1) {
    s32 r;
    s32 sum;
    s32 i;
    s32 j;

    sum = 0;
    for (j = 0; j < arg1; j++) {
        sum += arg0[j];
    }
    r = Random_int(&gameRandom, 0, sum);
    sum = 0;
    for (i = 0; i < arg1; i++) {
        sum += arg0[i];
        if (r < sum) {
            return i;
        }
    }
    return -1;
}
