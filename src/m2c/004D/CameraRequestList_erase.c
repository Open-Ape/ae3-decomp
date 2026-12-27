#include "common.h"
#include "m2c_macros.h"

void free(s32);

/* Takes one node out of the list of requests, frees it and returns the next one. */
void **CameraRequestList_erase(void **arg0, s32 arg1, void **arg2) {
    void **temp_t7_2;
    void **var_s1;
    void *temp_t7;
    void *var_s0;

    temp_t7 = *arg2;
    var_s1 = arg0;
    var_s0 = M2C_FIELD(temp_t7, void **, 0);
    temp_t7_2 = M2C_FIELD(temp_t7, void ***, 4);
    *temp_t7_2 = var_s0;
    M2C_FIELD(var_s0, void ***, 4) = temp_t7_2;
    free((s32) temp_t7);
    *var_s1 = var_s0;
    return var_s1;
}
