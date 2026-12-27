#include "common.h"
#include "m2c_macros.h"

M2C_UNK vector_insert_Entity();

/* A range switch enters itself here in the list of a car that touches it. */
void CarInterface_addTouched(void **arg0, s32 value) {
    void *vector = *arg0;
    s32 *end = M2C_FIELD(vector, s32 **, 4);
    if (end != M2C_FIELD(vector, s32 **, 8)) {
        if (end) *end = value;
        M2C_FIELD(vector, s32 **, 4) = end + 1;
    } else {
        vector_insert_Entity(vector, end, &value);
    }
}
