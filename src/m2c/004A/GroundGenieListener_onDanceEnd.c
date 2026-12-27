#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_gnd_Machine_dispatch(void *, M2C_UNK);

/* When the genie's dance ends, requests the closing dance sequence and reports success. */
s32 GroundGenieListener_onDanceEnd(void *arg0) {
    zak_gnd_Machine_dispatch(M2C_FIELD(arg0, void **, 4), 9);
    return 1;
}
