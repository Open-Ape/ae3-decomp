// SoundStream::init(): sets up the IOP stream memory and loads the stream header file through the static file
// manager. Retail has the prologue store in the first call's delay slot, which the C++ front end (with unwind
// info) never produces, so this is built as C under the mangled name.
#include "common.h"

typedef struct Mgr { char pad; } Mgr;

typedef struct SoundStreamData {
    s32 pad0[3];
    s32 size;        // 0x0C
    void *iopMem;    // 0x10
    s32 pad14[4];
    char name[0x40]; // 0x24
    s32 pad64[3];
    void *buf;       // 0x70
} SoundStreamData;

extern SoundStreamData D_00742C48;
extern u8 language_isEuropean;
extern s8 theFileSystemExists;
extern Mgr theFileSystem;
extern char D_00713DD0[];
extern char D_00713DF0[];
extern char D_00713DB0[];
s32 Sg2ExSt_init(void);
s32 Sg2ExSt_reserveVoices(s32, s32);
void *sceSifAllocSysMemory(s32, s32, void *);
void *memalign(s32, s32);
void FileSystem_construct(Mgr *m);
s32 language_getCode(void);
s32 snprintf(char *, s32, const char *, ...);
s32 FileSystem_readFileOnDisc(Mgr *m, s32 *id, const char *path, void *buf, s32 a, s32 size, s32 b);
s32 FileSystem_wait(Mgr *m, s32 id, s32 mode, s32 z);
s32 FileSystem_getResult(Mgr *m, s32 id, s32 *res);
s32 FileSystem_release(Mgr *m, s32 id);
s32 vfi_checkHeader(void *buf, s32 *a, s32 *b);
void free(void *);
void *MemoryManager_allocate(s32 size, const char *file, const char *func);

static inline Mgr *GetMgr(void)
{
    if (!theFileSystemExists) {
        FileSystem_construct(&theFileSystem);
        *(volatile s8 *)&theFileSystemExists = 1;
    }
    return &theFileSystem;
}

static inline s32 GetRes(Mgr *m, s32 id, s32 *res) { return FileSystem_getResult(m, id, res); }
static inline s32 Parse(void *buf, s32 *a, s32 *b) { return vfi_checkHeader(buf, a, b); }

#ifdef VERSION_SCPS_15096
void _ZN11SoundStream4initEv(void)
{
    Sg2ExSt_init();
    Sg2ExSt_reserveVoices(0, 2);
    D_00742C48.iopMem = sceSifAllocSysMemory(0, D_00742C48.size, 0);
}
#else
void _ZN11SoundStream4initEv(void)
{
    s32 id;
    s32 res;
    s32 sectors;
    s32 b;
    SoundStreamData *d;
    Mgr *m;
    void *tmp;

    Sg2ExSt_init();
    Sg2ExSt_reserveVoices(0, 2);
    d = &D_00742C48;
    d->iopMem = sceSifAllocSysMemory(0, d->size, 0);
#ifndef VERSION_SCPS_15096
    d->buf = 0;
    if (!language_isEuropean)
        return;
    tmp = memalign(0x40, 0x800);
    m = GetMgr();
    snprintf(d->name, 0x40, D_00713DD0, language_getCode());
    FileSystem_readFileOnDisc(m, &id, d->name, tmp, 0, 0x800, 0);
    FileSystem_wait(m, id, 1, 0);
    GetRes(m, id, &res);
    FileSystem_release(m, id);
    if (res < 0 || Parse(tmp, &sectors, &b) != 0) {
        free(tmp);
        return;
    }
    free(tmp);
    d->buf = MemoryManager_allocate(sectors << 11, D_00713DF0, D_00713DB0);
    FileSystem_readFileOnDisc(m, &id, d->name, d->buf, 0, sectors << 11, 0);
    FileSystem_wait(m, id, 1, 0);
    FileSystem_release(m, id);
#endif
}
#endif
