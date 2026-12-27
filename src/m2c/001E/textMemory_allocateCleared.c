#include "common.h"

void clearBytes(u32, s32);
u32 textMemory_allocate();

/* Allocates memory for a text, enters it under a label and fills it with zeros. */
u32 textMemory_allocateCleared(s32 arg0, const char *label) {
    s32 var_s1;
    u32 temp_v0;
    u32 var_s0;

    var_s1 = arg0;
    temp_v0 = textMemory_allocate(arg0, label);
    var_s0 = temp_v0;
    clearBytes(temp_v0, var_s1);
    return var_s0;
}
