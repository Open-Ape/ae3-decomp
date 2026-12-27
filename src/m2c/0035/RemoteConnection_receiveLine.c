#include "common.h"
#include "m2c_macros.h"

/* Fetches the next received command line; returns 0 if there is none. */
s32 RemoteConnection_receiveLine(void **arg0, char *arg1) {
    return M2C_FIELD(*arg0, s32 (**)(void **, char *), 0x10)(arg0, arg1);
}
