#include "common.h"
#include "m2c_macros.h"

M2C_UNK text_removeFile();
M2C_UNK FileReader_free();
s32 fileReader();
M2C_UNK MenuMusic_destruct();
M2C_UNK TaskList_destruct_base();
M2C_UNK MonkeyDB_destruct();
M2C_UNK MonkeyPacks_destruct();
M2C_UNK ApeThrowRanking_destruct();
M2C_UNK operator_delete();
extern M2C_UNK **D_0064968C;
extern M2C_UNK ApeThrow_vtable;
extern M2C_UNK D_00702F00;
extern M2C_UNK D_00702FA8;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_UNK **temp_s0;
    M2C_UNK **temp_s0_2;
    void **temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &ApeThrow_vtable;
    temp_t6 = M2C_FIELD(arg0, void ***, 0x280);
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 4)(temp_t6);
    }
    text_removeFile(&D_00702F00);
    FileReader_free(fileReader(), &D_00702FA8);
    temp_s0 = D_0064968C;
    if (temp_s0 != NULL) {
        MonkeyDB_destruct(temp_s0);
        operator_delete(temp_s0);
    }
    temp_s0_2 = M2C_FIELD(arg0, M2C_UNK ***, 0x284);
    D_0064968C = NULL;
    if (temp_s0_2 != NULL) {
        MonkeyPacks_destruct(temp_s0_2);
        operator_delete(temp_s0_2);
    }
    MenuMusic_destruct((u8 *)arg0 + 0x290);
    ApeThrowRanking_destruct((u8 *)arg0 + 0x240);
    TaskList_destruct_base(arg0);
    if (release)
        operator_delete(arg0);
}

/* Ends Ape Throw: deletes the screen that is open, the monkey book data and texts, the loaded monkeys, the music and
 * the records. */
void ApeThrow_destruct(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

/* Ends the minigame Ape Throw and frees its memory. */
void ApeThrow_delete(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
