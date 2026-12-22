// func_001D9678: boot loader for the resident file table. For each entry of D_0063F6F8[] it builds
// "<dir>/<name>", gets the size (FileSystem manager when useMgr is set, sceOpen/sceLseek otherwise),
// rounds it up to 0x80, moves to the second memory region once the first would overflow, and reads
// the file there. On a read failure the entry's address and size are cleared.
// Mgr::instance is the function-local static of src/cpp/0015/func_0015AFB4.cpp (config/cpp_symbols.txt):
// its guard byte is read through a char pointer, which is what orders the spill store before the lui.
// The loop is a goto loop: with for/do-while, loop.c moves the 'return 0' blocks out of the loop and
// the return value no longer goes through t6, nor do the two sceClose calls stay separate.
#include "common.h"

struct LoadEntry {
    char *name;
    u32 addr;
    s32 size;
};

struct Mgr {
    Mgr();
    static Mgr &instance() { static Mgr s; return s; }
    u8 pad0[4];
};

extern "C" {
extern s32 D_0063F6F4;
extern LoadEntry D_0063F6F8[];
extern u32 D_0063F6D0;
extern u32 D_0063F6D8;
extern u32 D_0063F6DC;

s32 strlen(const char *);
char *strcpy(char *, const char *);
s32 func_00435D60(s32);
s32 func_001DA940(Mgr *m, s32 *id, const char *path, s32 *out);
s32 func_001DA880(Mgr *m, s32 id, s32 mode, s32 z);
s32 func_001DB6A4(Mgr *m, s32 id, s32 *res);
s32 func_001DB798(Mgr *m, s32 id);
#ifdef VERSION_SCPS_15096
s32 func_001DAC20(Mgr *m, s32 *id, const char *path, u32 addr, s32 a4, s32 size);
#else
s32 func_001DAC20(Mgr *m, s32 *id, const char *path, u32 addr, s32 a4, s32 size, u8 a6);
#endif
s32 sceOpen(const char *, s32);
s32 sceLseek(s32, s32, s32);
s32 sceRead(s32, u32, s32);
s32 sceClose(s32);
}

extern "C" s32 func_001D9678(char *path, s32 len, u8 useMgr)
{
    s32 st[16];
    s32 id;
    s32 res;
    s32 id2;
    s32 res2;
    s32 switched;
    char *p;
    u32 addr;
    Mgr *mgr;
    s32 i;
    s32 fd;
    u32 aligned;
    LoadEntry *e;

    p = path + strlen(path);
    if (p[-1] != '/') {
        *p++ = '/';
    }
    func_00435D60(0);
    switched = 0;
    addr = D_0063F6D0;
    mgr = &Mgr::instance();
    i = 0;
    if (i < D_0063F6F4) {
loop:
        e = &D_0063F6F8[i];
        strcpy(p, e->name);
        fd = 0;
        if (useMgr) {
            if (!func_001DA940(mgr, &id, path, st)) {
                return 0;
            }
            func_001DA880(mgr, id, 1, 0);
            func_001DB6A4(mgr, id, &res);
            func_001DB798(mgr, id);
            if (res < 0) {
                return 0;
            }
            e->size = st[2];
        } else {
            fd = sceOpen(path, 1);
            if (fd < 0) {
                return 0;
            }
            e->size = sceLseek(fd, 0, 2);
            sceLseek(fd, 0, 0);
        }
        aligned = (D_0063F6F8[i].size + 0x7F) & ~0x7F;
        if (!switched && D_0063F6D8 < addr + aligned) {
            switched = 1;
            addr = D_0063F6DC;
        }
        e = &D_0063F6F8[i];
        e->addr = addr;
        if (useMgr) {
#ifdef VERSION_SCPS_15096
            if (!func_001DAC20(mgr, &id2, path, addr, 0, e->size)) {
                goto fail;
            }
#else
            if (!func_001DAC20(mgr, &id2, path, addr, 0, e->size, 0)) {
                goto fail;
            }
#endif
            func_001DA880(mgr, id2, 1, 0);
            func_001DB6A4(mgr, id2, &res2);
            func_001DB798(mgr, id2);
            if (res2 < 0) {
                goto fail;
            }
        } else {
            if (sceRead(fd, addr, e->size) != e->size) {
                e->addr = 0;
                e->size = 0;
                sceClose(fd);
                return 0;
            }
            sceClose(fd);
        }
        addr += aligned;
        if (++i < D_0063F6F4) {
            goto loop;
        }
    }
    return 1;
fail:
    e->addr = 0;
    e->size = 0;
    return 0;
}
