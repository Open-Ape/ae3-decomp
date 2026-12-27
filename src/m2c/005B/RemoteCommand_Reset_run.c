#include "common.h"
#include "m2c_macros.h"

M2C_UNK reboot_request();
extern M2C_UNK (*ShotLauncher_vtable)(M2C_UNK **, M2C_UNK);

/* Asks the game to restart when the command reset arrives. */
void RemoteCommand_Reset_run(void) {
    reboot_request();
}
