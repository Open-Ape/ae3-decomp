// func_0015AADC: IOP boot. Reboots the IOP when needed, initializes SIF RPC/heap, sets up the CD drive,
// opens the CD file system object, loads the IOP modules and starts the file control SIF command handler.
// Obj::instance / SifParam::instance are the function-local statics named in config/cpp_symbols.txt.
#include "common.h"

extern "C" {
extern s32 D_0063547C;
extern s32 D_00635474;
extern u8 D_00647930;
extern void *D_00635540;
extern u8 D_006AD4B0[];
extern char D_006CD100[];
extern char D_006CD120[];
extern char D_006CD138[];
extern char D_006CD1F0[];
extern char D_00635270[];
extern char D_006CD148[];
extern char D_006CD150[];
extern char D_006CD160[]; // "file3.irx", in the Japanese version "file.irx"
extern char D_006CD170[];
extern char D_006CD180[];
extern char D_006CD190[];
extern char D_006CD1A0[];
extern char D_006CD1B0[];
extern char D_006CD1C0[];
extern char D_006CD1D0[];
extern char D_006CD1E0[];
extern u8 D_00731250[];
}

struct Obj {
    Obj() { vt = D_006AD4B0; f4 = 0; f8 = 0; fC = 0; f28 = 0; b2C = 0; f30 = 0; }
    static Obj &instance() { static Obj s; return s; }
    void *vt;
    s32 f4;
    s32 f8;
    s32 fC;
    u8 pad10[0x18];
    s32 f28;
    u8 b2C;
    s32 f30;
};

struct SifParam {
    SifParam() { a = 0; b = 0; c = 0; d = 0; }
    static SifParam &instance() { static SifParam s; return s; }
    s32 a;
    s32 b;
    s32 c;
    s32 d;
};

extern "C" {
s32 sceSifInitRpc(s32 mode);
s32 sceSifRebootIop(const char *img);
s32 sceSifSyncIop(void);
s32 sceSifInitIopHeap(void);
s32 sceSifInitCmd(void);
void *sceSifAllocSysMemory(s32 type, s32 size, void *addr);
s32 sceCdInit(s32 mode);
s32 sceCdDiskReady(s32 mode);
s32 sceCdMmode(s32 mode);
s32 sceCdStandby(void);
s32 sceCdSync(s32 mode);
s32 sceCdGetError(void);
s32 sceCdStop(void);
s32 sceSifLoadFileReset(void);
s32 sceFsReset(void);
s32 func_00159BDC(void);
bool _ZN8CdvdFile10initializeEPKc(SifParam *self, const char *name);
s32 func_001D92FC(SifParam *self, const char *name);
s32 func_0015DB50(s32);
s32 func_0042BDA0(char *buf, s32 size, const char *fmt, s32);
s32 func_0049B0F0(const char *path, const char *arg, s32, s32, s32);
s32 sceSifSetCmdBuffer(void *p, s32 n);
bool _ZN19FileControl_default16initializeSifCmdEiiii(Obj *self, int cmd, int size1, int size2, int arg4);
s32 sceSifFreeSysMemory(void *p);
s32 func_001D8DC4(SifParam *self);
}

extern "C" void func_0015AADC(void)
{
    char buf[0x40];
    s32 mode = D_0063547C;
    s32 boot;
    s32 cdInit = 0;
    bool cd;

    boot = D_00635474;
    sceSifInitRpc(0);
    cd = (u32)(mode - 2) < 4;
    if (cd) {
        cdInit = 1;
        sceCdInit(0);
        sceCdDiskReady(0);
    }
    if (boot == 1) {
#ifdef VERSION_SCPS_15096
        while (!sceSifRebootIop(D_006CD120))
            ;
#else
        while (!sceSifRebootIop(!D_00647930 ? D_006CD120 : D_006CD100))
            ;
#endif
        while (!sceSifSyncIop())
            ;
        cdInit = 0;
        sceSifInitRpc(0);
    }
    sceSifLoadFileReset();
    sceFsReset();
    sceSifInitIopHeap();
    if (boot == 1 || boot == 2) {
        cdInit = 1;
        sceCdInit(0);
        sceCdDiskReady(0);
        sceCdMmode((mode == 3 || mode == 5) ? 2 : 1);
        do {
            while (!sceCdStandby())
                ;
            sceCdSync(0);
        } while (sceCdGetError());
    }
    func_00159BDC();
    if (cd) {
        SifParam *p = &SifParam::instance();
#ifdef VERSION_SCPS_15096
        _ZN8CdvdFile10initializeEPKc(p, D_006CD138);
#else
        _ZN8CdvdFile10initializeEPKc(p, !D_00647930 ? D_006CD138 : D_006CD1F0);
#endif
        func_0015DB50(func_001D92FC(p, D_00635270));
        D_00635540 = sceSifAllocSysMemory(1, 0x19000, 0);
    } else if (cdInit) {
        sceCdStop();
    }
    func_0042BDA0(buf, 0x40, D_006CD148, 2);
    func_0049B0F0(D_006CD150, buf, 0, 0, 0);
    sceSifInitCmd();
    sceSifSetCmdBuffer(D_00731250, 2);
    func_0049B0F0(D_006CD160, 0, 0, 0, 0);
    _ZN19FileControl_default16initializeSifCmdEiiii(&Obj::instance(), 1, 1, 0x2000, 0x80);
    func_0049B0F0(D_006CD180, 0, 0, 0, 0);
    func_0049B0F0(D_006CD190, 0, 0, 0, 0);
    func_0049B0F0(D_006CD1A0, 0, 0, 0, 0);
    func_0049B0F0(D_006CD170, 0, 0, 0, 0);
    func_0049B0F0(D_006CD170, 0, 0, 0, 0);
    func_0049B0F0(D_006CD1B0, 0, 0, 0, 0);
    func_0049B0F0(D_006CD1C0, 0, 0, 0, 0);
    func_0049B0F0(D_006CD1D0, 0, 0, 0, 0);
    func_0049B0F0(D_006CD1E0, 0, 0, 0, 0);
    if (cd) {
        sceSifFreeSysMemory(D_00635540);
        D_00635540 = 0;
        func_001D8DC4(&SifParam::instance());
    }
}
