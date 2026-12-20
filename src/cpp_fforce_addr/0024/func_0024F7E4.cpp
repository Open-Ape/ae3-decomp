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

/* Layout inferred from the stack slot and the word copied to the caller. */
struct FileInfo {
    s32 pad[2];
    s32 size;
    u8 rest[0x34];
};

extern "C" bool func_001DA940(FileSystem *, s32 *, const char *, FileInfo *);

/* matching device: -fforce-addr keeps the path in s1 during initialization. */
extern "C" bool func_0024F7E4(void *, const char *path, s32 *out)
{
    FileInfo info;
    s32 id, result;
    FileSystem *fs = fileSystem();
    if (!func_001DA940(fs, &id, path, &info))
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
    *out = info.size;
    return true;
}
