#include "common.h"
#include "m2c_macros.h"

u8 FileSystem_read(void *, void *, s32, void *, void *, u8);
void SoundStream_getBuffers(s32 *, s32 *, s32 *, s32 *);
void FileSystem_construct(void *);
extern s8 theFileSystemExists;
extern u8 theFileSystem[];

/* The word at +0x34 selects one of the two pointers starting at +0x2C. */
void IpicStream_readNext(u8 *self, s32 value)
{
    s32 slots[4];
    slots[2] = value;
    if (!theFileSystemExists) {
        FileSystem_construct(theFileSystem);
        theFileSystemExists = 1;
    }

    void *state = theFileSystem;
    if (!slots[2])
        SoundStream_getBuffers(&slots[0], &slots[1], &slots[2], &slots[3]);

    s32 flags = M2C_FIELD(self, s32 *, 0x14);
    void *context = M2C_FIELD(self, void **, 0x5C);
    void *entry = (void *)slots[2];
    FileSystem_read(state, self + 0x10, flags, entry, context, 1);

    u8 *base = self + 0xC;
    s32 index = M2C_FIELD(self, s32 *, 0x34) ^ 1;
    M2C_FIELD(self, s32 *, 0x34) = index;
    FileSystem_read(state, base, M2C_FIELD(self, s32 *, 0x14),
                  M2C_FIELD(base + index * 4, void **, 0x20),
                  M2C_FIELD(self, void **, 0x54), 0);
}
