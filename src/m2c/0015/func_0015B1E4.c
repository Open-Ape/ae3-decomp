#include "common.h"

void func_00208778(s32, char **);
s32 GetThreadId(void);
s32 ChangeThreadPriority(s32, s32);
s32 sceDmaReset(s32);
s32 func_0042BDA0(char *, s32, const char *, ...);
s32 func_0015DB40(s32, char *);
s32 sceVpu0Reset(void);
s32 func_00359CE4(void);
s32 func_0015B918(s32, s32, s32);
s32 func_001D994C(void *);
s32 func_0015AADC(void);
s32 func_0015DB48(void);
s32 func_0015AEE8(void);
s32 func_00283D90(void);
s32 func_00284474(void);
s32 func_00256C80(void);
s32 func_0026EA94(void);
s32 func_0015B920(void);
s32 func_0015AFB4(void);
s32 func_0049A688(void *);
s32 func_001DB83C(void *, void *);
s32 func_0015B928(void);
s32 func_001D9A98(void *);
s32 _ZN10Preference10initializeEv(void);
s32 func_00359128(void);
s32 func_003577EC(void);
s32 func_00283E30(void);
s32 _ZN10I3dManager10initializeEv(void);
s32 func_00253AA0(s32);
void *func_0041B800(s32);
s32 func_00253E1C(void *);
s32 func_0028A31C(void);
s32 func_0028A35C(s32, s32);
s32 _ZN7DbgDraw10initializeEv(void);
s32 _ZN11MovieSystem10initializeEv(void);
s32 func_001E9320(void);
s32 func_0024B7F8(void);

extern s32 D_00635470;
extern s32 D_00635474;
extern s32 D_00635478;
extern u8 D_006354FF;
extern s32 D_0069A1A4;
extern char D_006CD230[];
extern char D_006CD238[];
extern char D_006CD240[];
extern char D_006CD250[];
extern char D_006CD260[];
extern s8 D_0072C7A0;
extern char D_00771798[];
extern char D_00635270[];
extern void *D_0064943C;

#ifdef VERSION_SCPS_15096
void func_0015B1E4(void)
#else
void func_0015B1E4(s32 argc, char **argv)
#endif
{
    char buf[256];
    void *p;

#ifndef VERSION_SCPS_15096
    func_00208778(argc, argv);
#endif
    ChangeThreadPriority(GetThreadId(), 8);
    sceDmaReset(1);
    if (D_00635474 != 0) {
        char *s = NULL;
        switch (D_00635474) {
        case 0:
            s = D_006CD230;
            break;
        case 1:
            s = D_006CD260;
            break;
        case 2:
            s = D_006CD250;
            break;
        }
        func_0042BDA0(buf, 0x100, D_006CD238, s, D_0069A1A4);
        func_0015DB40(D_00635474 == 1, buf);
    }
    sceVpu0Reset();
    func_00359CE4();
    if (D_00635470 == 0) {
        func_0015B918(0, 1, 1);
    } else {
        func_0015B918(0, 0, 0);
    }
    func_001D994C(D_006CD240);
    func_0015AADC();
    if (D_00635474 != 0 && D_00635478 == 2) {
        func_0015DB48();
    }
    func_0015AEE8();
    func_00283D90();
    func_00284474();
    func_00256C80();
    func_0026EA94();
    if (D_00635470 == 0) {
        func_0015B920();
    }
    func_0015AFB4();
    if (!D_0072C7A0) {
        func_0049A688(D_00771798);
        *(volatile s8 *)&D_0072C7A0 = 1;
    }
    func_001DB83C(D_00771798, D_00635270);
    func_0015B928();
    func_001D9A98(D_006CD240);
    _ZN10Preference10initializeEv();
    func_00359128();
    func_003577EC();
    if (D_006354FF) {
        func_0015AEE8();
        func_00283E30();
        if (D_00635470 == 0) {
            func_0015B918(0, 1, 1);
        } else {
            func_0015B918(0, 0, 0);
        }
    } else {
        func_00283E30();
    }
    _ZN10I3dManager10initializeEv();
    func_00253AA0(0x13);
    p = func_0041B800(8);
    func_00253E1C(p);
    D_0064943C = p;
    func_0028A35C(func_0028A31C(), 0);
    _ZN7DbgDraw10initializeEv();
    _ZN11MovieSystem10initializeEv();
#ifndef VERSION_SCPS_15096
    func_001E9320();
#endif
    func_0024B7F8();
}
