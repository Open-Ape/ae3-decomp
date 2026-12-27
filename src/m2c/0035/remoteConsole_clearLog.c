#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
M2C_UNK allocator_destruct_base_Char();
M2C_UNK allocator_destruct_Char();
M2C_UNK string_Rep_M_dispose();
extern void *D_00697D28;

/* Frees the joined log text and empties the list of log texts after they were added to an answer. */
void remoteConsole_clearLog(void) {
    u8 sp[0x10];
    s32 *temp_s0;

    temp_s0 = M2C_FIELD(M2C_FIELD(D_00697D28, void **, 8), s32 **, 0x12C);
    if (temp_s0 != NULL) {
        string_Rep_M_dispose(*temp_s0 - 0xC, sp);
        allocator_destruct_Char(sp);
        allocator_destruct_base_Char(temp_s0);
        operator_delete(temp_s0);
        M2C_FIELD(M2C_FIELD(D_00697D28, void **, 8), s32 *, 0x12C) = 0;
    }
    RemoteConsole_clearLogTexts(D_00697D28);
}
