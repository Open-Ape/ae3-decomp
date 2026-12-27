#include "common.h"

_Bool FileSystem_wait(void *, s32, u8, s32);
#ifdef VERSION_SCPS_15096
s32 FileSystem_readFile(void *, s32, s8 *, s32, s32, s32);
#else
s32 FileSystem_readFile(void *, s32, s8 *, s32, s32, s32, u8);
#endif
s32 MemoryManager_allocate(s32, void *, void *);
void MemoryManager_free(void *);
void FileSystem_construct(void *);
extern char D_00717BD0[], D_00717BF0[];
extern s8 D_00717BF8[];
extern s8 theFileSystemExists;
extern u8 theFileSystem[];

/* Compare a single read with two adjacent reads of the same file.
 * The original stops in the loop on the first byte that differs. */
void test_filesys(void)
{
    s32 handle, i;
    s8 *first;
    s8 *second;

    if (!theFileSystemExists) {
        FileSystem_construct(theFileSystem);
        theFileSystemExists = 1;
    }

    u8 *dev = theFileSystem;
    first = (s8 *)MemoryManager_allocate(0x200000, D_00717BF0, D_00717BD0);
    second = (s8 *)MemoryManager_allocate(0x200000, D_00717BF0, D_00717BD0);

    s8 *file = D_00717BF8;
#ifdef VERSION_SCPS_15096
    FileSystem_readFile(dev, (s32)&handle, file, (s32)first, 0, 0x200000);
#else
    FileSystem_readFile(dev, (s32)&handle, file, (s32)first, 0, 0x200000, 0);
#endif
    s32 chunk = 0xFEE40;
    FileSystem_wait(dev, handle, 1, 0);
#ifdef VERSION_SCPS_15096
    FileSystem_readFile(dev, (s32)&handle, file, (s32)second, 0, chunk);
#else
    FileSystem_readFile(dev, (s32)&handle, file, (s32)second, 0, chunk, 0);
#endif
    FileSystem_wait(dev, handle, 1, 0);
#ifdef VERSION_SCPS_15096
    FileSystem_readFile(dev, (s32)&handle, file, (s32)(second + chunk), chunk, 0x1011C0);
#else
    FileSystem_readFile(dev, (s32)&handle, file, (s32)(second + chunk), chunk, 0x1011C0, 0);
#endif
    FileSystem_wait(dev, handle, 1, 0);

    for (i = 0; i < 0x200000; ++i) {
        if (first[i] != second[i])
            for (;;) {}
    }
    MemoryManager_free(first);
    MemoryManager_free(second);
}
