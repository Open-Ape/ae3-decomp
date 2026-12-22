#include "common.h"

typedef struct {
    s32 v[8];
} S0015B4FC __attribute__((aligned(16)));

typedef struct {
    u8 pad[0x40];
} Obj0015B4FC;

extern char D_006CD290[];
extern char D_006CD2A0[];
extern char D_006CD2A8[];
extern S0015B4FC D_006CD270;
extern u8 D_006354F9;
extern u8 D_006354FA;
extern u8 D_006354FB;
extern s32 D_00649910;

extern s32 func_00255520(void);
extern s32 func_00255690(void);
extern s32 func_00254E68(Obj0015B4FC *, char *);
extern s32 func_00255CA0(void);
extern s32 func_0016837C(void);
extern s32 func_00165458(s32);
extern s32 func_0016842C(char *, char *, char *);
extern s32 func_001E9320(void);
extern s32 func_001EA018(S0015B4FC *, s32, s32);
extern s32 func_001E9524(void);
extern s32 _ZN8SoundSys4initEv(void);
extern s32 func_00290C64(void);
extern s32 func_0028F96C(void);
extern s32 func_00208D4C(void);
extern s32 _ZN5enemy6System16loadAnimSequenceEv(void);
extern s32 func_00246738(void);
extern s32 func_001DFE7C(void);
extern s32 func_001ED2B0(void);
extern s32 func_0025C4B0(void);
extern s32 func_00315EF8(void);
extern s32 func_00254FF0(Obj0015B4FC *);
extern s32 func_00270598(void);
extern s32 func_00361EE0(void);
extern s32 func_003682C4(void);
extern s32 func_0026CAE0(void);
#ifdef VERSION_SCPS_15096
extern s32 func_JP_002037B0(void);
#endif
extern s32 func_00202C70(void);
extern s32 func_0021A93C(void);
extern s32 func_00385270(void);
extern s32 func_003854C8(void);

void func_0015B4FC(void) {
    Obj0015B4FC obj;
#ifndef VERSION_SCPS_15096
    S0015B4FC s;
#endif

    func_00255520();
    func_00255690();
    func_00254E68(&obj, D_006CD290);
    func_00255CA0();
    func_00165458(func_0016837C());
    func_0016842C(D_006CD2A0, D_006CD290, D_006CD2A8);
#ifdef VERSION_SCPS_15096
    func_001E9320();
#else
    s = D_006CD270;
    func_001EA018(&s, 0, 0);
    func_001E9524();
#endif
    _ZN8SoundSys4initEv();
    func_00290C64();
    func_0028F96C();
    func_00208D4C();
    _ZN5enemy6System16loadAnimSequenceEv();
    func_00246738();
    func_001DFE7C();
    func_001ED2B0();
    func_0025C4B0();
    func_00315EF8();
    func_00254FF0(&obj);
    func_00270598();
    if (D_006354F9) {
        D_00649910 = 1;
    }
    if (!D_006354FA) {
        func_00361EE0();
    }
    if (!D_006354FB) {
        func_003682C4();
    }
    func_0026CAE0();
#ifdef VERSION_SCPS_15096
    func_JP_002037B0();
#endif
    func_00202C70();
    func_0021A93C();
    func_00385270();
    func_003854C8();
}
