#include "common.h"
#include "m2c_macros.h"

M2C_UNK ipuQueue_release();
s32 (***playerCamera_findInterface())(M2C_UNK);

/* Gives finished decoding jobs back to the queue and marks their places as empty. */
void ipicStream_releaseJobs(s32 *arg0, s32 arg1) {
    s32 *var_s1;
    s32 var_s0;

    var_s1 = arg0;
    if (arg1 > 0) {
        var_s0 = arg1;
        do {
            var_s0 -= 1;
            ipuQueue_release(*var_s1);
            *var_s1 = -1;
            var_s1 += 1;
        } while (var_s0 != 0);
    }
}
