#include "common.h"
#include "m2c_macros.h"

M2C_UNK RemoteConsole_update(s8 *);
extern s8 *D_00697D28;

/* Lets the remote console work once per frame. */
void remoteConsole_updateGlobal(void) {
    RemoteConsole_update(D_00697D28);
}
