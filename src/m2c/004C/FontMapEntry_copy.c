#include "common.h"
#include "m2c_macros.h"

M2C_UNK string_constructCopy();

/* Copies an entry of the font map, which is a file name and the pointer to the font, into a new node. */
void FontMapEntry_copy(void *arg0, void *arg1) {
    string_constructCopy(arg0, arg1);
    M2C_FIELD(arg0, s32 *, 4) = (s32) M2C_FIELD(arg1, s32 *, 4);
}
