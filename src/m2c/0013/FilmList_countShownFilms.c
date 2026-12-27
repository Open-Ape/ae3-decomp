#include "common.h"

typedef struct { s128 a, b; } E;
extern E D_0072F700[];
s32 *getGameValues(void);
s32 Variables_getNumber(void *, const E *);

/* Number of ready-made films that were already watched; the theater unlocks the studio when it reaches 20. */
s32 FilmList_countShownFilms(void) {
    /* matching device: keep the array index in s0. */
    register s32 i asm("s0");
    /* matching device: accumulate the successful lookups in s1. */
    register s32 n asm("s1");
    /* matching device: start the loop with the count in the result register. */
    register s32 count asm("v0") = 0;
    /* matching device: carry the initial count through v0 before entering the loop. */
    __asm__("" : "+r"(count));
    n = count;
    for (i = 0; i < 24; i++) {
        if ((u8)Variables_getNumber(getGameValues(), &D_0072F700[i])) {
            n++;
        }
    }

    return n;
}
