#include "common.h"
#include "m2c_macros.h"

/* Forwards each available stage place to the specialized visitor. */
void enemy_PlaceVisitor_visit(void **arg0, void *arg1) {
    if (M2C_FIELD(arg1, s32 *, 0x50) == 0) {
        M2C_FIELD(*arg0, void (**)(void **, void *), 0xC)(arg0, arg1);
    }
}
