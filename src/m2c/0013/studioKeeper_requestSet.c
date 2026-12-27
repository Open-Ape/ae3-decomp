#include "common.h"
#include "m2c_macros.h"

M2C_UNK FileReader_requestChunk();
M2C_UNK FileReader_releaseChunk();
void *FileReader_getChunk();
s32 fileReader();
M2C_UNK ArchiveReader_construct();
M2C_UNK ArchiveReader_destruct();
M2C_UNK ArchiveReader_removeResources();
extern M2C_UNK (**D_0062E984)();

/* Starts loading the film set with this number and takes away the pictures of the previous one; does nothing while a
 * set is being loaded. */
void studioKeeper_requestSet(void *arg0, s32 arg1) {
    u8 sp[0x10];
    s32 temp_s1;
    s32 temp_t6;
    s32 temp_v0;

    temp_v0 = fileReader();
    temp_t6 = M2C_FIELD(arg0, s32 *, 0);
    temp_s1 = temp_v0;
    if (temp_t6 != 1) {
        if (temp_t6 == 2) {
            ArchiveReader_construct(sp, FileReader_getChunk(temp_v0, M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 8)));
            ArchiveReader_removeResources(sp);
            FileReader_releaseChunk(temp_s1, M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 8));
            ArchiveReader_destruct(sp);
        }
        M2C_FIELD(arg0, s32 *, 8) = arg1;
        FileReader_requestChunk(temp_s1, M2C_FIELD(arg0, s32 *, 4), arg1);
        M2C_FIELD(arg0, s32 *, 0) = 1;
    }
}
