#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern s128 D_006D3C10; /* Retains the last entity visited whose vehicle has a value of three at offset 0x58. */
/* "vehicleIF" */

void enemy_MonkeyRobot_VehicleFinder_visit(void *arg0, Entity *arg1) {
    VehiclePart *part;

    part = arg1->vtable->query(arg1, D_006D3C10);
    if (part != NULL) {
        if (M2C_FIELD(part->vehicle, s32 *, 0x58) == 3) {
            M2C_FIELD(arg0, Entity **, 4) = arg1;
        }
    }
}
