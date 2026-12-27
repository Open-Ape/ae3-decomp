#include "common.h"
#include "m2c_macros.h"

/* Counts a frame and lets the connection fetch and send its data, unless opening it has failed. */
void RemoteConnection_updateIfOpen(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 4) == 0) {
        M2C_FIELD(arg0, s32 *, 8) += 1;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *), 8)(arg0);
    }
}
