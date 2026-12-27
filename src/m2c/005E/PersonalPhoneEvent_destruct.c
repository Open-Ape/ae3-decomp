#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK ModelEvent_vtable;
extern M2C_UNK PersonalPhoneEvent_vtable;

/* Deletes the call that belongs to the event of a telephone. */
void PersonalPhoneEvent_destruct(void *arg0) {
    void **temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &PersonalPhoneEvent_vtable;
    temp_t6 = M2C_FIELD(arg0, void ***, 0x90);
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 4)(temp_t6);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &ModelEvent_vtable;
}
