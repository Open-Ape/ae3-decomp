#include "common.h"
#include "m2c_macros.h"

M2C_UNK string_constructCopy();

/* Copies a name and its yes or no value into a new node of the map. */
void pair_copy_StringBool(void *arg0, void *arg1) {
    string_constructCopy(arg0, arg1);
    M2C_FIELD(arg0, u8 *, 4) = (u8) M2C_FIELD(arg1, u8 *, 4);
}
