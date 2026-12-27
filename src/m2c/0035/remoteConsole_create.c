#include "common.h"
#include "m2c_macros.h"

M2C_UNK StateStack_construct(s8 *);
M2C_UNK RemoteConsole_initialize(s8 *);
s8 *operator_new(M2C_UNK);
extern s8 *D_00697D28;

/* Creates the one remote console when the systems of the game start. */
void remoteConsole_create(void) {
    s8 *temp_v0;

    temp_v0 = operator_new(0x18);
    StateStack_construct(temp_v0);
    D_00697D28 = temp_v0;
    RemoteConsole_initialize(temp_v0);
}
