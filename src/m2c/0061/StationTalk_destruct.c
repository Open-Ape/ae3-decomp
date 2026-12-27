#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK ModelEvent_vtable;

void StationTalk_destruct(M2C_UNK **arg0) {
    *arg0 = &ModelEvent_vtable;
}
