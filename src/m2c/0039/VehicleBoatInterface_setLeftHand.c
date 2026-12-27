#include "common.h"
#include "m2c_macros.h"

/* Tells the boat where the left hand of the player is, so that the oar on that side points to it in this frame. */
void VehicleBoatInterface_setLeftHand(void *arg0, s128 *arg1) {
    void *temp_t5;
    s128 temp;

    temp_t5 = M2C_FIELD(arg0, void **, 4);
    temp = arg1[0];
    M2C_FIELD(temp_t5, s8 *, 0xA91) = 1;
    M2C_FIELD(temp_t5, s128 *, 0xA50) = temp;
    M2C_FIELD(temp_t5, s128 *, 0xA60) = arg1[1];
    M2C_FIELD(temp_t5, s128 *, 0xA70) = arg1[2];
    M2C_FIELD(temp_t5, s128 *, 0xA80) = arg1[3];
}
