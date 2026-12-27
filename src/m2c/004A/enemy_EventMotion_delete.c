#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK enemy_event_motion_Process_vtable;

/* On virtual deletion, restores the base process table and frees the event motion controller. */
void enemy_EventMotion_delete(M2C_UNK **arg0) {
    *arg0 = &enemy_event_motion_Process_vtable;
    operator_delete(arg0);
}
