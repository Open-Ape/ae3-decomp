#include "common.h"

extern u8 D_00730CD0[];

/* Looks backwards for a stage with a caught monkey and returns its number, or -1 if there is none. */
int audition_getPreviousStage(int count) {
    while (--count >= 0) {
        if (D_00730CD0[count])
            return count;
    }
    return -1;
}
