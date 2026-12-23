#include "common.h"

typedef struct {
    u8 unk0;
    s32 unk4;
    u8 unk8;
    u8 unk9;
    s32 unkC;
} Cfg;

typedef struct {
    s16 unk0;
    s16 unk2;
} Info;

extern u8 D_006354FD;
extern s32 D_00649DC8;
extern s32 D_00649DC4;
extern void *D_00649DC0;
extern Info *sceGsGetGParam(void);
extern void *func_0041B800(s32 size);
extern void func_0051DF88(void *obj, s32 w, s32 h, s32 a, s32 b);
extern void func_00284230(Cfg *cfg);

void func_00283D90(void)
{
    void *p;
    Cfg cfg;

    D_00649DC8 = D_006354FD != 0;
    if (sceGsGetGParam()->unk2 == 3)
        D_00649DC4 = 0x200;
    else
        D_00649DC4 = 0x1C0;
#ifdef VERSION_SCPS_15096
    p = func_0041B800(0x370);
#else
    p = func_0041B800(0x380);
#endif
    func_0051DF88(p, 0x200, D_00649DC4, 0x800, 0x800);
    D_00649DC0 = p;
    cfg.unk0 = 0;
    cfg.unk4 = 1;
    cfg.unk8 = 0;
    cfg.unk9 = 0;
    cfg.unkC = 0;
    func_00284230(&cfg);
}
