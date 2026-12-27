#include "common.h"
#include "m2c_macros.h"

void free();

/* Frees the allocation containing a string's representation header and character data. */
void string_Rep_M_destroy(void *arg0) {
    u8 sp[0x10];
    free(arg0);
}
