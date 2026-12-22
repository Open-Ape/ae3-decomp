#include "common.h"

struct FileSystem;

extern "C" {
extern s8 D_0072C7A0;
extern FileSystem D_00771798;
void func_0049A688(FileSystem *);
bool func_001DA880(FileSystem *, s32, u8, s32);
u8 func_001DB6A4(FileSystem *, s32, s32 *);
bool func_001DB798(FileSystem *, s32);
}

static inline FileSystem *fileSystem()
{
    if (!D_0072C7A0) {
        func_0049A688(&D_00771798);
        D_0072C7A0 = 1;
    }
    return &D_00771798;
}

#ifdef VERSION_SCPS_15096
extern "C" s32 func_001DAC20(FileSystem *, s32 *, const char *, void *, s32, s32);
#else
extern "C" s32 func_001DAC20(FileSystem *, s32 *, const char *, void *, s32, s32, u8);
#endif

/* Buffer and size follow the corresponding read in 001DD730. */
extern "C" bool func_0024F8B8(void *, const char *path, void *buffer, s32 size)
{
    s32 id, result;
    FileSystem *fs = fileSystem();
#ifdef VERSION_SCPS_15096
    if (!func_001DAC20(fs, &id, path, buffer, 0, size))
#else
    if (!func_001DAC20(fs, &id, path, buffer, 0, size, 0))
#endif
        return false;
    if (!func_001DA880(fs, id, 1, 0)) {
        func_001DB798(fs, id);
        return false;
    }

    func_001DB6A4(fs, id, &result);
    if (result < 0) {
        func_001DB798(fs, id);
        return false;
    }

    func_001DB798(fs, id);
    return true;
}
