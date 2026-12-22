#include "common.h"

typedef struct {
    u32 mode;
    u32 attr;
    u32 size;
    u8 ctime[8];
    u8 atime[8];
    u8 mtime[8];
    u32 hisize;
    u32 priv[6];
} sceIoStat;

struct Ctl;
struct CtlVt {
    s32 pad0;
    s32 (*wait)(Ctl *, s32, s32, s32);
    bool (*stat)(Ctl *, s32 *, s32, sceIoStat *, s32);
    s32 pad0C[4];
#ifdef VERSION_SCPS_15096
    bool (*open)(Ctl *, s32 *, s32, s32, s32, s32, s32);
#else
    bool (*open)(Ctl *, s32 *, s32, s32, s32, s32, s32, s32, s32);
#endif
    bool (*close)(Ctl *, s32 *, s32);
    s32 pad24;
    bool (*read)(Ctl *, s32 *, s32, void *, s32, s32);
    s32 pad2C[4];
    s32 (*result)(Ctl *, s32, s32 *);
    bool (*release)(Ctl *, s32);
};
struct Ctl {
    CtlVt *vt;
    s32 state;
};

struct Log;
struct LogVt {
    void (*begin)(Log *, s32, sceIoStat *);
    void (*progress)(Log *, s32, s32);
    void (*error)(Log *, const char *, s32);
    void (*finish)(Log *);
};
struct Log {
    LogVt *vt;
};

struct FileSystem {
    s32 f0;
    Ctl *ctl;
    s32 f8;
    s32 fC;
    Log *log;
    s32 name;
    u8 pad18[0x2A4 - 0x18];
    char *cachePath;
    u8 pad2A8[0x2EC - 0x2A8];
    char path[0x100];
    u8 enabled;
};

static inline bool doStat(Ctl *o, s32 *h, s32 name, sceIoStat *st, s32 x)
{
    bool r = o->vt->stat(o, h, name, st, x);
    if (r) {
        o->state = 1;
    }
    return r;
}

/* The Japanese version has no c and d, the two values the open method takes after the file mode. */
#ifdef VERSION_SCPS_15096
static inline bool doOpen(Ctl *o, s32 *h, s32 name, s32 a, s32 b, s32 e)
{
    bool r = o->vt->open(o, h, name, a, b, e, 0);
    if (r) {
        o->state = 6;
    }
    return r;
}
#else
static inline bool doOpen(Ctl *o, s32 *h, s32 name, s32 a, s32 b, s32 c, s32 d, s32 e)
{
    bool r = o->vt->open(o, h, name, a, b, c, d, e, 0);
    if (r) {
        o->state = 6;
    }
    return r;
}
#endif

static inline bool doRead(Ctl *o, s32 *h, s32 fd, void *buf, s32 size, s32 x)
{
    bool r = o->vt->read(o, h, fd, buf, size, x);
    if (r) {
        o->state = 9;
    }
    return r;
}

static inline bool doClose(Ctl *o, s32 *h, s32 fd)
{
    bool r = o->vt->close(o, h, fd);
    if (r) {
        o->state = 7;
    }
    return r;
}

static inline s32 doWait(Ctl *o, s32 h, s32 a, s32 b)
{
    return o->vt->wait(o, h, a, b);
}

static inline s32 doResult(Ctl *o, s32 h, s32 *out)
{
    return o->vt->result(o, h, out);
}

static inline bool doRelease(Ctl *o, s32 h)
{
    bool r = o->vt->release(o, h);
    if (r) {
        o->state = 0;
    }
    return r;
}

extern "C" {
extern char D_006DB348[];
extern char D_006DB320[];
extern char D_006DB350[];
extern char D_006DB358[];
extern char D_006DB360[];
extern char D_006DB368[];

s32 sceGetstat(const char *name, sceIoStat *st);
s32 sceChstat(const char *name, sceIoStat *st, u32 mask);
s32 sceMkdir(const char *name, s32 mode);
s32 sceOpen(const char *name, s32 flags, ...);
s32 sceClose(s32 fd);
s32 sceWrite(s32 fd, const void *buf, s32 n);
s32 sceIoctl2(s32 fd, s32 req, void *arg, u32 arglen, void *buf, u32 buflen);
s32 sceSync(const char *dev, s32 flag);
s32 memcmp(const void *a, const void *b, u32 n);
char *strchr(const char *s, s32 c);
void *func_0036EDAC(s32 size, const char *file, const char *func);
s32 func_0036EDE8(void *p);
s32 func_00435D60(s32 mode);

void _ZN10FileSystem9cacheFileEv(FileSystem *self)
{
    sceIoStat st;
    sceIoStat cst;
    sceIoStat dst;
    s32 h;
    s32 res;
    s32 fd;
    char *p;
    s32 made;
    s32 out;
    void *buf;
    s32 left;
    s32 n;
    char c;

    if (!self->enabled) {
        return;
    }
    if (!self->fC) {
        return;
    }
    if (doStat(self->ctl, &h, self->name, &st, 0) != true) {
        return;
    }
    doWait(self->ctl, h, 1, 0);
    doResult(self->ctl, h, &res);
    doRelease(self->ctl, h);
    if (res < 0) {
        return;
    }
    if (sceGetstat(self->cachePath, &cst) == 0) {
        if (memcmp(&st.mtime[1], &cst.mtime[1], 7) == 0) {
            return;
        }
    }
    p = strchr(self->path, '/');
    if (!p) {
        return;
    }
    p++;
    made = 0;
    while ((p = strchr(p, '/')) != 0) {
        c = *p;
        *p = 0;
        if (made) {
            res = sceMkdir(self->cachePath, 0x1FF);
            if (res < 0) {
                *p = c;
                return;
            }
        } else {
            res = sceGetstat(self->cachePath, &dst);
            if (res < 0) {
                made = 1;
                res = sceMkdir(self->cachePath, 0x1FF);
                if (res < 0) {
                    *p = c;
                    return;
                }
            } else if ((dst.mode & 0xF000) != 0x1000) {
                return;
            }
        }
        *p = c;
        p++;
    }
    out = sceOpen(self->cachePath, 0x602, 0x1FF);
    if (out < 0) {
        return;
    }
    buf = func_0036EDAC(0x10000, D_006DB348, D_006DB320);
    if (!buf) {
        sceClose(out);
        return;
    }
    if (self->log) {
        self->log->vt->begin(self->log, self->name, &st);
    }
    res = sceIoctl2(out, 0x7001, &st.size, 4, 0, 0);
    if (res < 0) {
        func_0036EDE8(buf);
        sceClose(out);
        if (self->log) {
            self->log->vt->error(self->log, D_006DB350, res);
        }
        return;
    }
#ifdef VERSION_SCPS_15096
    doOpen(self->ctl, &h, self->name, 1, 0x1FF, 0);
#else
    doOpen(self->ctl, &h, self->name, 1, 0x1FF, 0, 0, 0);
#endif
    doWait(self->ctl, h, 1, 0);
    doResult(self->ctl, h, &fd);
    doRelease(self->ctl, h);
    if (fd < 0) {
        func_0036EDE8(buf);
        sceClose(out);
        if (self->log) {
            self->log->vt->error(self->log, D_006DB358, res);
        }
        return;
    }
    func_00435D60(0);
    left = st.size;
    while (left > 0) {
        n = left > 0x10000 ? 0x10000 : left;
        left -= n;
        doRead(self->ctl, &h, fd, buf, n, 0);
        doWait(self->ctl, h, 1, 0);
        doResult(self->ctl, h, &res);
        doRelease(self->ctl, h);
        if (res != n) {
            doClose(self->ctl, &h, fd);
            doWait(self->ctl, h, 1, 0);
            doRelease(self->ctl, h);
            func_0036EDE8(buf);
            sceClose(out);
            if (self->log) {
                self->log->vt->error(self->log, D_006DB360, res);
            }
            return;
        }
        func_00435D60(0);
        res = sceWrite(out, buf, n);
        if (res != n) {
            doClose(self->ctl, &h, fd);
            doWait(self->ctl, h, 1, 0);
            doRelease(self->ctl, h);
            func_0036EDE8(buf);
            sceClose(out);
            if (self->log) {
                self->log->vt->error(self->log, D_006DB368, res);
            }
            return;
        }
        if (self->log) {
            self->log->vt->progress(self->log, st.size - left, st.size);
        }
    }
    doClose(self->ctl, &h, fd);
    doWait(self->ctl, h, 1, 0);
    doRelease(self->ctl, h);
    func_0036EDE8(buf);
    sceClose(out);
    res = sceChstat(self->cachePath, &st, 0x20);
    {
        char d = self->path[0];
        self->path[0] = 0;
        sceSync(self->cachePath, 0);
        self->path[0] = d;
    }
    if (self->log) {
        self->log->vt->finish(self->log);
    }
}
}
