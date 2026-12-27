#include "common.h"
#include "m2c_macros.h"

s32 malloc_alloc_allocate(M2C_UNK);
M2C_UNK tree_makeEmpty_ValueInterface(void *);

/* Makes the empty map from names to changeable values. */
void tree_construct_ValueInterface(void *arg0) {
    u8 sp[0x10];
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 0) = malloc_alloc_allocate(0x18);
    M2C_FIELD(arg0, s32 *, 4) = 0;
    tree_makeEmpty_ValueInterface(arg0);
}
