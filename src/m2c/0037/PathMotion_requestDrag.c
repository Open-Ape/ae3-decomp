#include "common.h"
#include "m2c_macros.h"

M2C_UNK RequestFlag_raise(s32);

/* Asks a path of the kind DragTrip to move one step further; nobody calls it. */
void PathMotion_requestDrag(s32 *arg0) {
    RequestFlag_raise(*arg0 + 0x124);
}
