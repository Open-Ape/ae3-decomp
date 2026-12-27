// IpicStream_isReading: true while either of the task's two file handles is still busy in the static file manager.
#include "common.h"

struct Mgr { char pad; };

extern "C" {
void FileSystem_construct(Mgr *m);
extern s8 theFileSystemExists;
extern Mgr theFileSystem;
bool FileSystem_wait(Mgr *m, s32 id, s32 mode, s32 z);
}

static inline Mgr *GetMgr()
{
    if (!theFileSystemExists) {
        FileSystem_construct(&theFileSystem);
        theFileSystemExists = 1;
    }
    return &theFileSystem;
}

struct Task {
    u8 pad00[0xC];
    s32 id0C;
    s32 id10;
};

extern "C" bool IpicStream_isReading(Task *t)
{
    Mgr *m = GetMgr();

    bool a;
    bool b;

    if (t->id10 >= 0) {
        a = !FileSystem_wait(m, t->id10, 0, 0);
    } else {
        a = false;
    }
    if (t->id0C >= 0) {
        b = !FileSystem_wait(m, t->id0C, 0, 0);
    } else {
        b = false;
    }

    return a || b;
}
