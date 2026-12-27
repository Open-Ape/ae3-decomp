#include "common.h"
#include "m2c_macros.h"

void CTask_kill();
M2C_UNK MemoryManager_free();
s32 SHandle_h2p();
s32 SHandle_isAlive();
M2C_UNK Layout_clear();
M2C_UNK operator_delete();

#ifdef VERSION_SCPS_15096
enum {
    RESOURCE_OFFSET = 0x61C,
    HANDLE_OFFSET = 0x624
};
#else
enum {
    RESOURCE_OFFSET = 0x620,
    HANDLE_OFFSET = 0x628
};
#endif

/* Frees what is only needed while the screen is open: background, cursor and list layouts, the message on the screen
 * and the buffer for the save. */
void mgsSaveScreen_freeCardLayouts(void *arg0) {
    M2C_UNK **temp_a0;
    M2C_UNK **temp_a0_2;
    M2C_UNK **temp_a0_3;
    M2C_UNK **temp_s0;
    M2C_UNK **temp_s0_2;
    M2C_UNK **temp_s0_3;
    s32 temp_a0_4;

    temp_a0 = M2C_FIELD(arg0, M2C_UNK ***, 0x54C);
    if (temp_a0 != NULL) {
        Layout_clear(temp_a0);
        temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x54C);
        if (temp_s0 != NULL) {
            Layout_clear(temp_s0);
            operator_delete(temp_s0);
        }
    }
    temp_a0_2 = M2C_FIELD(arg0, M2C_UNK ***, 0x550);
    if (temp_a0_2 != NULL) {
        Layout_clear(temp_a0_2);
        temp_s0_2 = M2C_FIELD(arg0, M2C_UNK ***, 0x550);
        if (temp_s0_2 != NULL) {
            Layout_clear(temp_s0_2);
            operator_delete(temp_s0_2);
        }
    }
    temp_a0_3 = M2C_FIELD(arg0, M2C_UNK ***, 0x554);
    if (temp_a0_3 != NULL) {
        Layout_clear(temp_a0_3);
        temp_s0_3 = M2C_FIELD(arg0, M2C_UNK ***, 0x554);
        if (temp_s0_3 != NULL) {
            Layout_clear(temp_s0_3);
            operator_delete(temp_s0_3);
        }
    }
    M2C_FIELD(arg0, M2C_UNK ***, 0x54C) = NULL;
    M2C_FIELD(arg0, M2C_UNK ***, 0x550) = NULL;
    M2C_FIELD(arg0, M2C_UNK ***, 0x554) = NULL;
    if (SHandle_isAlive(M2C_FIELD(arg0, s32 *, HANDLE_OFFSET)) & 0xFF) {
        CTask_kill(SHandle_h2p(M2C_FIELD(arg0, s32 *, HANDLE_OFFSET)));
    }
    temp_a0_4 = M2C_FIELD(arg0, s32 *, RESOURCE_OFFSET);
    if (temp_a0_4 != 0) {
        MemoryManager_free(temp_a0_4);
        M2C_FIELD(arg0, s32 *, RESOURCE_OFFSET) = 0;
    }
}
