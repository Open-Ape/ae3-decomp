// func_001DD930: fills a whole-file buffer {data, size, allocator}: clears it, opens the file through the static
// file manager to read its size (gives up if that fails, or if check is set and info.f0 is 0), allocates the
// buffer from the allocator and reads the file into it, freeing the buffer again if the read does not succeed.
#include "common.h"

/* Debug trace compiled out in the retail build; it leaves an empty loop behind (as in func_001DB428). */
#define FS_TRACE() while (0) { }

struct Mgr { char pad; };
struct FileInfo { s32 f0; s32 pad4; s32 size; s32 pad[13]; };

struct Allocator {
    virtual void *Alloc(s32 size, s32 tag);
    virtual void Free(void *p);
};

struct FileBuf {
    void *data;
    s32 size;
    Allocator *alloc;
};

extern "C" {
extern s8 D_0072C7A0;
extern Mgr D_00771798;
void func_0049A688(Mgr *m);
s32 func_00435D60(s32);
s32 func_001DA940(Mgr *m, s32 *id, const char *path, FileInfo *info);
#ifdef VERSION_SCPS_15096
s32 func_001DAC20(Mgr *m, s32 *id, const char *path, void *buf, s32 a, s32 size);
#else
s32 func_001DAC20(Mgr *m, s32 *id, const char *path, void *buf, s32 a, s32 size, s32 b);
#endif
s32 func_001DA880(Mgr *m, s32 id, s32 mode, s32 z);
s32 func_001DB6A4(Mgr *m, s32 id, s32 *res);
s32 func_001DB798(Mgr *m, s32 id);
s32 func_001DD6F8(const char *path);
}

static inline Mgr *GetMgr()
{
    s8 *g = &D_0072C7A0;
    FS_TRACE();
    if (!*g) {
        func_0049A688(&D_00771798);
        *g = 1;
    }
    return &D_00771798;
}

extern "C" void func_001DD930(FileBuf *self, const char *path, Allocator *a, u8 check)
{
    FileInfo info;
    s32 id;
    s32 res;

    self->data = 0;
    self->size = 0;
    self->alloc = a;
    Mgr *m = GetMgr();
    s32 *pid = &id;
    func_00435D60(0);
    func_001DA940(m, pid, path, &info);
    if (!func_001DA880(m, id, 1, 0))
        func_001DB798(m, id);
    s32 *pres = &res;
    func_001DB6A4(m, id, pres);
    func_001DB798(m, id);
    if (res < 0)
        return;
    if (check && info.f0 == 0)
        return;
    self->size = info.size;
    self->data = a->Alloc(self->size, func_001DD6F8(path));
    if (self->data == 0)
        return;
    func_00435D60(0);
#ifdef VERSION_SCPS_15096
    if (!func_001DAC20(m, pid, path, self->data, 0, self->size))
        a->Free(self->data);
#else
    if (!func_001DAC20(m, pid, path, self->data, 0, self->size, 0))
        a->Free(self->data);
#endif
    if (!func_001DA880(m, id, 1, 0)) {
        a->Free(self->data);
        func_001DB798(m, id);
    }
    func_001DB6A4(m, id, pres);
    func_001DB798(m, id);
    if (res < 0) {
        a->Free(self->data);
        self->data = 0;
    }
}
