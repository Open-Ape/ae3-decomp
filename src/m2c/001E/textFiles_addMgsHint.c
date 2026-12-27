#include "common.h"
#include "m2c_macros.h"

M2C_UNK FileList_construct();
M2C_UNK FileList_destruct();
M2C_UNK *FileList_findData();
s32 FileList_findSize();
M2C_UNK FileReader_listDirectory();
s32 fileReader();
extern M2C_UNK D_006DBC10;
extern M2C_UNK D_006DBD10;
extern M2C_UNK D_006DBD20;

/* Makes the hint texts of the minigame Mesal Gear Solid available, for its title scene and for the pause menu of its
 * stages. */
void textFiles_addMgsHint(void) {
    u8 sp[0x10];
    M2C_UNK *temp_s1;
    s32 temp_s0;

    temp_s0 = fileReader();
    FileList_construct(sp);
    FileReader_listDirectory(temp_s0, sp, &D_006DBD10, &D_006DBC10);
    FileList_findData(sp, &D_006DBD20);
    temp_s1 = FileList_findData(sp, &D_006DBD20);
    text_addFile(temp_s1, FileList_findSize(sp, &D_006DBD20), &D_006DBD20, 2);
    FileList_destruct(sp);
}
