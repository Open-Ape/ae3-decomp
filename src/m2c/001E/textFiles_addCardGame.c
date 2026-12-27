#include "common.h"
#include "m2c_macros.h"

M2C_UNK text_ignoreXmlFile();
M2C_UNK FileList_construct();
M2C_UNK FileList_destruct();
M2C_UNK *FileList_findData();
s32 FileList_findSize();
M2C_UNK FileReader_load();
M2C_UNK FileReader_listDirectory();
s32 FileReader_getDefaultAllocator();
s32 fileReader();
extern M2C_UNK D_006DBC18;
extern M2C_UNK D_006DBC38;
extern M2C_UNK D_006DBC50;
extern M2C_UNK D_006DBC58;

/* Was to add the texts of a card game; the file would be loaded but not used, and nothing calls this. */
void textFiles_addCardGame(void) {
    u8 sp[0x10];
    M2C_UNK *temp_s1;
    s32 temp_v0;

    temp_v0 = fileReader();
    FileReader_load(temp_v0, &D_006DBC38, FileReader_getDefaultAllocator(temp_v0), 0);
    FileList_construct(sp);
    FileReader_listDirectory(temp_v0, sp, &D_006DBC18, &D_006DBC50);
    temp_s1 = FileList_findData(sp, &D_006DBC58);
    text_ignoreXmlFile(temp_s1, FileList_findSize(sp, &D_006DBC58), &D_006DBC58, 2);
    FileList_destruct(sp);
}
