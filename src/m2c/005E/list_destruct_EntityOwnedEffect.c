#include "common.h"
#include "m2c_macros.h"

M2C_UNK free(M2C_UNK *);

/* Frees the list of small effects with all its nodes. */
void list_destruct_EntityOwnedEffect(M2C_UNK **arg0) {
    list_clear_EntityOwnedEffect(arg0);
    free(*arg0);
}
