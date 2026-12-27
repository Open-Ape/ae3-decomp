#include "common.h"
#include "m2c_macros.h"

s32 getTexDb();
M2C_UNK TexDb_visitNames(s32);

/* Goes through the names of the loaded textures; in the finished game nothing is shown. */
void RemoteCommand_TexDb_run(void) {
    TexDb_visitNames(getTexDb());
}
