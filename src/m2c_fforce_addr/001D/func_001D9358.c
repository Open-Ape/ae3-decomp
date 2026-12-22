#include "common.h"

typedef struct FileSystem FileSystem;

extern s8 D_0072C7A0;
extern FileSystem D_00771798;
void func_0049A688(FileSystem *);
_Bool func_001DA880(FileSystem *, s32, u8, s32);
u8 func_001DB6A4(FileSystem *, s32, s32 *);
_Bool func_001DB798(FileSystem *, s32);

static inline FileSystem *fileSystem(void)
{
    if (!D_0072C7A0) {
        func_0049A688(&D_00771798);
        D_0072C7A0 = 1;
    }
    return &D_00771798;
}

/* sceDread fills the size at +8 and a 256-byte name at +0x40.
 * Padding accounts for the rest of the entry's stack slot. */
typedef struct {
    u8 pad00[8];
    s32 size;
    u8 pad0C[0x34];
    char name[0x100];
    u8 pad140[0x10];
} DirectoryEntry;

const char *func_0015DB58(void);
s32 sceDopen(const char *);
s32 sceDread(s32, void *);
s32 sceDclose(s32);
s32 sceOpen(const char *, s32, ...);
s32 sceRead(s32, void *, s32);
s32 sceClose(s32);
s32 strncmp(const char *, const char *, u32);
s32 snprintf(char *, u32, const char *, ...);
void *func_00101674(s32, s32);
void free(void *);
s32 func_0043C100(const char *);
#ifdef VERSION_SCPS_15096
_Bool func_001DAF20(FileSystem *, s32 *, const char *, s32, s32, s32);
#else
_Bool func_001DAF20(FileSystem *, s32 *, const char *, s32, s32, s32, s32, s32);
#endif
_Bool func_001DB428(FileSystem *, s32 *, s32, void *, s32, _Bool);
_Bool func_001DB164(FileSystem *, s32 *, s32);
extern const char D_006DB288[];
extern const char D_006DB290[];
extern const char D_006DB298[];
extern const char *D_0063526C;

static inline void closeFile(FileSystem *fs, s32 *id, s32 file)
{
    func_001DB164(fs, id, file);
    func_001DA880(fs, *id, 1, 0);
    func_001DB798(fs, *id);
}

static inline s32 failCopy(s32 dir, void *data)
{
    free(data);
    sceDclose(dir);
    return 0;
}

/* matching device: C fills the first call's delay slot with the fp save.
 * -fforce-addr keeps the request and result addresses across calls. */
s32 func_001D9358(void)
{
    DirectoryEntry entry;
    char path[0x100];
    s32 id, result;
    s32 dir = sceDopen(func_0015DB58());
    if (dir < 0)
        return 0;
    FileSystem *fs = fileSystem();
    while (sceDread(dir, &entry)) {
        if (strncmp(D_006DB288, entry.name, 6))
            continue;
        snprintf(path, sizeof(path), D_006DB290, func_0015DB58(), entry.name);
        s32 fd = sceOpen(path, 1);
        if (fd < 0)
            continue;

        void *data = func_00101674(64, entry.size);
        if (sceRead(fd, data, entry.size) != entry.size) {
            sceClose(fd);
            return failCopy(dir, data);
        }
        sceClose(fd);
        snprintf(path, sizeof(path), D_006DB298, D_0063526C, entry.name + 6);
#ifdef VERSION_SCPS_15096
        func_001DAF20(fs, &id, path, 0x603, 0x1FF, entry.size);
#else
        func_001DAF20(fs, &id, path, 0x603, 0x1FF, entry.size, 0, 0);
#endif
        func_001DA880(fs, id, 1, 0);
        func_001DB6A4(fs, id, &result);
        func_001DB798(fs, id);
        s32 file = result;
        if (file < 0) {
            return failCopy(dir, data);
        }
        func_001DB428(fs, &id, file, data, entry.size, 0);
        func_001DA880(fs, id, 1, 0);
        func_001DB6A4(fs, id, &result);
        func_001DB798(fs, id);
        if (result != entry.size) {
            closeFile(fs, &id, file);
            return failCopy(dir, data);
        }
        closeFile(fs, &id, file);
        free(data);
        snprintf(path, sizeof(path), D_006DB290, func_0015DB58(), entry.name);
        func_0043C100(path);
    }
    sceDclose(dir);
    return 1;
}
