#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Records which generator owns Butanko when one is assigned. */
void ButankoEnemyPart_setGenerator(void *arg0, s32 arg1) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x20) = arg1;
}
