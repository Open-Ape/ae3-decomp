#include "common.h"
#include "m2c_macros.h"

/* Starts the connection, unless opening it has failed; called 20 frames after the remote console was set up. */
void RemoteConnection_startIfOpen(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 4) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *), 4)(arg0);
    }
}
