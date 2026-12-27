#include "common.h"
#include "m2c_macros.h"

_Bool FileSystem_wait(void *, s32, u8, s32);
u8 FileSystem_getResult(void *, s32, s32 *);
_Bool FileSystem_release(void *, s32);
s32 ipicStream_queuePicture(void *, s32, s32, s32, u8);
void IpicStream_readNext(void *, s32);
void FileSystem_construct(void *);
extern s8 theFileSystemExists;
extern M2C_UNK theFileSystem;

/* Takes over a block of pictures as soon as it and its sound have arrived, begins to decode it and orders the block
 * behind it. */
void IpicStream_takeBlock(void *arg0, s32 arg1)
{
    /* matching device: align the output buffer to an EE quadword. */
    s32 sp[4] __attribute__((aligned(16)));
    s32 temp_t6;
    s32 temp_t6_2;
    char *var_s3;
    s32 var_s4;
    void *temp_t5;
    void *var_s1;

    var_s1 = arg0;
    var_s3 = arg0 + 0xC;
    var_s4 = arg1;
    if (theFileSystemExists == 0) {
        FileSystem_construct(&theFileSystem);
        theFileSystemExists = 1;
    }
    if (FileSystem_wait(&theFileSystem, M2C_FIELD(var_s1, s32 *, 0x10), 0, 0) != 0) {
        if (FileSystem_wait(&theFileSystem, M2C_FIELD(var_s1, s32 *, 0xC), 0, 0) != 0) {
            FileSystem_getResult(&theFileSystem, M2C_FIELD(var_s1, s32 *, 0x10), sp);
            FileSystem_release(&theFileSystem, M2C_FIELD(var_s1, s32 *, 0x10));
            M2C_FIELD(var_s1, s32 *, 0x10) = -1;
            FileSystem_getResult(&theFileSystem, M2C_FIELD(var_s1, s32 *, 0xC), sp);
            FileSystem_release(&theFileSystem, M2C_FIELD(var_s1, s32 *, 0xC));
            M2C_FIELD(var_s1, s32 *, 0xC) = -1;
            if (sp[0] < 0) {
                M2C_FIELD(var_s1, s32 *, 8) = 3;
            } else {
                temp_t6 = M2C_FIELD(var_s1, s32 *, 0x40);
                temp_t5 = M2C_FIELD(((M2C_FIELD(var_s1, s32 *, 0x34) * 4) + var_s3), void **, 0x20);
                M2C_FIELD(var_s1, void **, 0x28) = temp_t5;
                M2C_FIELD(var_s1, s32 *, 0x4C) = ipicStream_queuePicture(temp_t5,
                    M2C_FIELD(((u32)var_s1 + ((temp_t6 ^ 1) << 2)), s32 *, 0x38), 0x10,
                    M2C_FIELD(((u32)var_s1 + (temp_t6 << 2)), s32 *, 0x44),
                    M2C_FIELD(var_s1, u8 *, 0x62));
                temp_t6_2 = M2C_FIELD(M2C_FIELD(var_s1, void **, 0x28), s32 *, 0xC);
                M2C_FIELD(var_s1, s32 *, 0x54) = temp_t6_2;
                M2C_FIELD(var_s1, s32 *, 0x5C) = (s32) M2C_FIELD(M2C_FIELD(var_s1, void **, 0x18), s32 *, 0x3C);
                if (temp_t6_2 != 0) {
                    IpicStream_readNext(var_s1, var_s4);
                }
            }
        }
    }
}
