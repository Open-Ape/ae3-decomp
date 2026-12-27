#include "common.h"
#include "m2c_macros.h"

M2C_UNK string_constructCopy();

/* Copies an event name and the pointer to its list. */
void pair_copy_EventFlagList(void *arg0, void *arg1) {
    string_constructCopy(arg0, arg1);
    M2C_FIELD(arg0, s32 *, 4) = (s32) M2C_FIELD(arg1, s32 *, 4);
}
