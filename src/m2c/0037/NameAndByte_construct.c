#include "common.h"
#include "m2c_macros.h"

void *operator_new();

/* Makes an object with a name and one byte of own memory, the size of an empty class; the purpose is open, nobody
 * calls it. */
void NameAndByte_construct(void *arg0, void *arg1) {
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(arg0, s128 *, 0x20) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    M2C_FIELD(arg0, void **, 0) = operator_new(1);
}
