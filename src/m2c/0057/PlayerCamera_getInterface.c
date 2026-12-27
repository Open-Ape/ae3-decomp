#include "common.h"
#include "name_compare.h"

/* Gives out the part "player_camera", which is at 0x424 of the object; 0 for every other name.
 * Retail's pceqw / ppach $zero / nor compare is the EE builtins plus a C ~ on the low 64 bits. */

extern u128 D_006CFDB0; /* "enemy_manager" */
extern u128 D_007095D0; /* Returns the control interface for 'player_camera' on both normal and radar cameras, or null for any other name. */
/* "player_camera" */

void *PlayerCamera_getInterface(u8 *self, u128 name) {
    if (nameDifference(name, D_007095D0) != 0) {
        return 0;
    }
    return self + 0x424;
}
