#include "common.h"
#include "m2c_macros.h"

/* Moves found material packets to the front of their ring, probably because they will soon be asked for again. */
void I3dMaterialPackets_moveBefore(void *arg0, void *arg1) {
    void *temp_t5;
    void *temp_t6;
    void *temp_t7;

    temp_t5 = M2C_FIELD(arg0, void **, 4);
    temp_t7 = M2C_FIELD(arg0, void **, 8);
    M2C_FIELD(temp_t5, void **, 8) = temp_t7;
    M2C_FIELD(temp_t7, void **, 4) = temp_t5;
    temp_t6 = M2C_FIELD(arg1, void **, 8);
    M2C_FIELD(arg0, void **, 8) = temp_t6;
    M2C_FIELD(temp_t6, void **, 4) = arg0;
    M2C_FIELD(arg1, void **, 8) = arg0;
    M2C_FIELD(arg0, void **, 4) = arg1;
}
