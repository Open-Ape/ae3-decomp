// DirInfo::DirInfo() (name from the game's own debug text at 0x006EB1B0): the list of the files in one directory.
// Both copies of the constructor and of the destructor come from here. func_0024DD6C reads the directory. Member
// names are guesses.
#include "common.h"

struct DirEntry {
    u32 flags;
    u8 unknown04[60];
};

enum { MAX_ENTRIES = 64, NAME_BYTES = 0x400 };

class DirInfo {
public:
    DirInfo();
    ~DirInfo();

    void *buffer;
    char **names;
    DirEntry *entries;
    s32 file;   /* handle of the file command that reads the directory */
    s32 result; /* what the command returned: the number of entries, or an error below zero */
    s32 count;
};

extern "C" {
extern const char D_006EB1B0[]; /* "DirInfo::DirInfo()" */
extern const char D_006EB1C8[]; /* "directory info." */
void *func_0036EDAC(u32 size, const char *name, const char *function);
void func_0036EDE8(void *);
}

DirInfo::DirInfo() : file(0), result(0)
{
    buffer = func_0036EDAC(MAX_ENTRIES * sizeof(DirEntry) + NAME_BYTES, D_006EB1C8, D_006EB1B0);
}

DirInfo::~DirInfo() { func_0036EDE8(buffer); }
