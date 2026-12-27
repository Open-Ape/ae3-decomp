#include "common.h"
#include "m2c_macros.h"

_Bool FileSystem_wait();
u8 FileSystem_setPaused();
_Bool FileSystem_release();
s32 FileReader_getFileHandle(void *, s32);
void **fileReader(void);
s32 Sg2ExSt_pause();
void FileSystem_construct(void *);
extern s8 theFileSystemExists;
extern M2C_UNK theFileSystem;

/* Pauses the stream and the reading of its file. */
u8 SoundStream_Hndl_pause(void *arg0) {
    s32 temp_s2;

    if (M2C_FIELD(arg0, s32 *, 0) == 9) {
        if (Sg2ExSt_pause(arg0 + 0x90) == 0) {
            M2C_FIELD(arg0, s32 *, 0) = 0xA;
            temp_s2 = FileReader_getFileHandle(fileReader(), M2C_FIELD(arg0, s32 *, 4));
            if (theFileSystemExists == 0) {
                FileSystem_construct(&theFileSystem);
                theFileSystemExists = 1;
            }
            FileSystem_setPaused(&theFileSystem, arg0 + 8, temp_s2, 1);
            FileSystem_wait(&theFileSystem, M2C_FIELD(arg0, s32 *, 8), 1, 0);
            FileSystem_release(&theFileSystem, M2C_FIELD(arg0, s32 *, 8));
            return 1;
        }
    }
    return 0;
}
