#include "common.h"
#include "m2c_macros.h"

M2C_UNK memmove();
M2C_UNK vector_deleteEach_RemoteCommand();
M2C_UNK tree_clear_RemoteCommand();
extern void *D_00697D28;

/* Deletes all commands of the remote console; called when the root of the task tree is destroyed. */
void remoteConsole_deleteCommands(void) {
    void *temp_s0;
    void *temp_s1;
    void *temp_s2;

    temp_s1 = M2C_FIELD(D_00697D28, void **, 8);
    vector_deleteEach_RemoteCommand(M2C_FIELD(temp_s1, void **, 4), M2C_FIELD(temp_s1, void **, 8), 0);
    tree_clear_RemoteCommand(temp_s1 + 0x10);
    temp_s2 = M2C_FIELD(temp_s1, void **, 4);
    temp_s0 = M2C_FIELD(temp_s1, void **, 8);
    memmove(temp_s2, temp_s0, 0);
    M2C_FIELD(temp_s1, void **, 8) = (void *) (M2C_FIELD(temp_s1, void **, 8) - (((s32) (temp_s0 - temp_s2) >> 2) * 4));
}
