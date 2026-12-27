#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();
void list_clear_HitTest();

/* Frees all places of the list; the attacks themselves have to be freed before. */
void list_destruct_HitTest(s32 *arg0) {
    list_clear_HitTest(arg0);
    free(*arg0);
}
