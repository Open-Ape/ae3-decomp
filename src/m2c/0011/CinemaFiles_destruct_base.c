#include "common.h"
#include "m2c_macros.h"

M2C_UNK text_removeFile(M2C_UNK *);
M2C_UNK FileReader_free(s32, M2C_UNK *);
s32 fileReader();
M2C_UNK MonkeyDB_destruct(s32);
M2C_UNK operator_delete(s32);
extern s32 D_0064968C;
extern M2C_UNK D_006C51C0;
extern M2C_UNK D_006C5248;
extern M2C_UNK D_006C5268;

/* Destructor copy for derived classes: frees the texts and the table about the monkeys. */
void CinemaFiles_destruct_base(void) {
    s32 temp_s0;
    s32 temp_v0;

    text_removeFile(&D_006C51C0);
    temp_s0 = D_0064968C;
    if (temp_s0 != 0) {
        MonkeyDB_destruct(temp_s0);
        operator_delete(temp_s0);
    }
    D_0064968C = 0;
    temp_v0 = fileReader();
    FileReader_free(temp_v0, &D_006C5248);
    FileReader_free(temp_v0, &D_006C5268);
}
