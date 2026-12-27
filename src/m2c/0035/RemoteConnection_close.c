#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();

/* Closes the connection, unless opening it has failed, before the object is deleted. */
void RemoteConnection_close(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 4) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *), 0xC)(arg0);
    }
    operator_delete(M2C_FIELD(arg0, M2C_UNK ***, 4));
}
