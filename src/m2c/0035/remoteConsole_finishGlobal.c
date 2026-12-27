#include "common.h"
#include "m2c_macros.h"

M2C_UNK RemoteConsole_finish(s8 *);
extern s8 *D_00697D28;

/* Ends the remote console together with the systems of the game, if it was created. */
void remoteConsole_finishGlobal(void) {
    if (D_00697D28 != NULL) {
        RemoteConsole_finish(D_00697D28);
    }
}
