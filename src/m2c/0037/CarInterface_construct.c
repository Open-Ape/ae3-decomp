#include "common.h"
#include "m2c_macros.h"

void **operator_new();
M2C_UNK vector_construct_Entity();

/* Makes the part "Car" of a car with an empty list for the range switches it touches. */
void CarInterface_construct(void ***arg0) {
    u8 sp[0x10];
    void **temp_v0;

    temp_v0 = operator_new(0xC);
    vector_construct_Entity(temp_v0, sp);
    *arg0 = temp_v0;
}
