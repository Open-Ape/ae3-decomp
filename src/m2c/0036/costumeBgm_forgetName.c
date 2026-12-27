#include "common.h"
#include "m2c_macros.h"

M2C_UNK string_M_mutate(void **, M2C_UNK, s32, M2C_UNK);
extern void *D_00744CE8;

/* Forgets which costume music is loaded, so that it is loaded again next time; needed after other sounds took its
 * place in memory. */
void costumeBgm_forgetName(void) {
    string_M_mutate(&D_00744CE8, 0, M2C_FIELD(D_00744CE8, s32 *, -0xC), 0);
}
