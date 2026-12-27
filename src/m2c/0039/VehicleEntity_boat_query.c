#include "common.h"
#include "name_compare.h"

/* Gives out the part "vehicleBoatIF", which is at 0xB38 of the object; 0 for every other name.
 * Retail's pceqw / ppach $zero / nor compare is the EE builtins plus a C ~ on the low 64 bits. */

extern u128 D_006CFDB0; /* "enemy_manager" */
extern u128 D_0071E4D0; /* "vehicleBoatIF" */

void *VehicleEntity_boat_query(u8 *self, u128 name) {
    if (nameDifference(name, D_0071E4D0) != 0) {
        return 0;
    }
    return self + 0xB38;
}
