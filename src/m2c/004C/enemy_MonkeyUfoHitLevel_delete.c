#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK hit_level_Process_vtable;

/* Destroys the part that judges the hits on the flying saucer and gives its memory back. */
void enemy_MonkeyUfoHitLevel_delete(M2C_UNK **arg0) {
    *arg0 = &hit_level_Process_vtable;
    operator_delete(arg0);
}
