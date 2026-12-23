// Formats a file name, then goes through the SIF file interface (SifParam::instance(), a function-local static,
// names in config/cpp_symbols.txt) twice: stat to get the size, then read it into the buffer D_00635540 (size
// rounded up to 2 KB sectors), each followed by the same three wait/status calls; then hands the buffer to
// sceSifLoadModuleBuffer. The file calls are inline SifParam members wrapping the out-of-line functions: the inlined
// 'this' copy makes the scheduler set a0 before a2 like retail (direct calls with p give a2 first).
#include "common.h"

struct FileStat {
    s32 f0;
    s32 f4;
    u32 size;
    s32 pad[13];
};

struct SifParam;
extern "C" {
extern char D_006CD2E0[];
extern char D_006CD240[];
extern void *D_00635540;
s32 func_0042BDA0(char *buf, s32 size, const char *fmt, ...);
s32 func_001D8FE8(SifParam *p, s32 *h, char *name, FileStat *st);
s32 func_001D8FCC(SifParam *p, s32 *h, char *name, void *buf, s32 off, u32 size);
s32 func_001D92E0(SifParam *p, s32 h, s32 a, s32 b);
s32 func_001D92E8(SifParam *p, s32 h, s32 *out);
s32 func_001D92F4(SifParam *p, s32 h);
s32 sceSifLoadModuleBuffer(void *p, s32 a, s32 b);
}

struct SifParam {
    SifParam() { a = 0; b = 0; c = 0; d = 0; }
    static SifParam &instance() { static SifParam s; return s; }
    s32 stat(s32 *h, char *name, FileStat *st) { return func_001D8FE8(this, h, name, st); }
    s32 read(s32 *h, char *name, void *buf, s32 off, u32 size) { return func_001D8FCC(this, h, name, buf, off, size); }
    s32 m92E0(s32 h, s32 x, s32 y) { return func_001D92E0(this, h, x, y); }
    s32 m92E8(s32 h, s32 *out) { return func_001D92E8(this, h, out); }
    s32 m92F4(s32 h) { return func_001D92F4(this, h); }
    s32 a;
    s32 b;
    s32 c;
    s32 d;
};

extern "C" s32 func_0049B2FC(s32 arg0, s32 arg1, s32 arg2)
{
    char buf[0x400];
    FileStat st;
    s32 h;
    s32 v;
    SifParam *p;
    s32 *ph;
    s32 *pv;

    func_0042BDA0(buf, 0x400, D_006CD2E0, D_006CD240, arg0);
    p = &SifParam::instance();
    ph = &h;
    pv = &v;
    p->stat(ph, buf, &st);
    p->m92E0(*ph, 1, 0);
    p->m92E8(*ph, pv);
    p->m92F4(*ph);
    p->read(ph, buf, D_00635540, 0, (st.size + 0x7FF) >> 11 << 11);
    p->m92E0(*ph, 1, 0);
    p->m92E8(*ph, pv);
    p->m92F4(*ph);
    return sceSifLoadModuleBuffer(D_00635540, arg1, arg2);
}
