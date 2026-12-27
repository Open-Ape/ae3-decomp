#include "common.h"
#include "m2c_macros.h"

/* Marks the connection as not usable, so that nothing more is started, updated or sent through it. */
void RemoteConnection_setFailed(void *arg0) {
    *M2C_FIELD(arg0, s8 **, 4) = 1;
}
