#include "common.h"
#include "m2c_macros.h"

/* One step of the radix sort: hangs every node of a list into one of 256 buckets by one byte of its key, large values
 * first. */
void DrawQueue_scatterDescending(s32 arg0, void *arg1, s32 arg2) {
    void *temp_t6;
    void *temp_t7;
    void *var_a1;

    var_a1 = arg1;
    if (var_a1 != NULL) {
        do {
            temp_t7 = arg0 + ((((u32) ~M2C_FIELD(var_a1, s32 *, 0) >> arg2) & 0xFF) * 0x10);
            temp_t6 = M2C_FIELD(temp_t7, void **, 0xC);
            M2C_FIELD(temp_t7, void **, 0xC) = var_a1;
            M2C_FIELD(temp_t6, void **, 4) = var_a1;
            var_a1 = M2C_FIELD(var_a1, void **, 4);
        } while (var_a1 != NULL);
    }
}
