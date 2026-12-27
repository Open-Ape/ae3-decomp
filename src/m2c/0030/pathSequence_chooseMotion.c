#include "common.h"
#include "m2c_macros.h"

void *Octaword_fromText(void *, const char *);
s32 Random_int(void *, s32, s32);
extern s32 gameRandom;
extern const char D_00705430[];

/* Chooses one of the motions listed in a path sequence at random, or the standing motion if none is listed. */
void *pathSequence_chooseMotion(void *arg0, void *arg1) {
    s32 temp_t7;
    void *temp_t6;

    temp_t7 = M2C_FIELD(arg1, s32 *, 0x44);
    if (temp_t7 <= 0) {
        /* The original jumps to Octaword_fromText, which writes the name through arg0 and leaves no pointer in v0. The
         * value returned on this path has no meaning; both callers ignore the result. */
        return Octaword_fromText(arg0, D_00705430);
    }
    temp_t6 = M2C_FIELD(arg1, u8 **, 0x40) + (Random_int(&gameRandom, 0, temp_t7) << 5);
    M2C_FIELD(arg0, s128 *, 0) = (s128) M2C_FIELD(temp_t6, s128 *, 0);
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(temp_t6, s128 *, 0x10);
    return arg0;
}
