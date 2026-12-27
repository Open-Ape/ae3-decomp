#include "common.h"
#include "m2c_macros.h"

/* Puts a new entry for a drawing state into the ring of entries with the same hash value, before the given one. */
void GsStateEntry_insertBefore(void *arg0, void *arg1) {
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg1, void **, 8);
    M2C_FIELD(arg0, void **, 8) = temp_t7;
    M2C_FIELD(temp_t7, void **, 4) = arg0;
    M2C_FIELD(arg1, void **, 8) = arg0;
    M2C_FIELD(arg0, void **, 4) = arg1;
}
