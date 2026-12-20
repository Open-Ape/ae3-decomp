/* matching device: -mno-check-zero-division for the remainder by the sum of eligible weights. */
#include "common.h"

/* Entry roles inferred from the weighted selection loop and the 16-byte group stride. */
typedef struct { s16 id, weight; } Option;
typedef struct { s32 count; Option *list[3]; } Group;

extern Group D_00693C40[];
extern u8 D_00698E48[];
s32 func_0036F4AC(void *);

s32 func_002CA3A8(s32 group, s32 column, s32 exclude)
{
    Option *choices = D_00693C40[group].list[column];
    s32 n = D_00693C40[group].count;
    s32 result = -1;
    s32 total = 0;
    s32 i;
    for (i = 0; i < n; ++i) {
        if (exclude != choices[i].id)
            total += choices[i].weight;
    }
    s32 roll = (func_0036F4AC(D_00698E48) >> 5) % total;
    for (i = 0; i < n; ++i) {
        /* matching device: retain the sign-extended option in t3 through the comparison. */
        register s32 id asm("t3") = choices[i].id;
        asm("" : "+r"(id));
        if (exclude != id) {
            s32 weight = choices[i].weight;
            if (roll < weight) {
                result = id;
                break;
            }
            roll -= weight;
        }
    }
    return result;
}
