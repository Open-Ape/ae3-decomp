#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern s128 D_00741800[];

/* Empties the name of the special music when the program starts. */
void mgsStage_initStatics(s32 arg0, s32 arg1) {
    if (((arg1 ^ 0xFFFF) | (arg0 ^ 1)) == 0) {
        D_00741800[0] = 0;
        D_00741800[1] = 0;
    }
}
