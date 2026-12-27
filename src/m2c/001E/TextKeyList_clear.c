#include "common.h"
#include "m2c_macros.h"

M2C_UNK deque_clear_Octaword(s32);

/* Removes all names from a list of text keys, as the credits use one to know their lines. Nobody calls it. */
void TextKeyList_clear(s32 *arg0) {
    deque_clear_Octaword(*arg0);
}
