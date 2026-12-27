#include "common.h"
#include "m2c_macros.h"

M2C_UNK free(M2C_UNK *);

/* Frees the head node of the map of lua_param at program end. */
void tree_freeHeader_LuaParam(M2C_UNK **arg0) {
    free(*arg0);
}
