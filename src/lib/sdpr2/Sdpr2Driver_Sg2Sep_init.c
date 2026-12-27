#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} Sdpr2Config;

extern Sdpr2Config D_00746E20;
extern s32 Sdpr2Driver_Sg2Sep;
extern void sdpr2_setConfig(Sdpr2Config *);
extern s32 sdpr2Driver_register(s32 *);

s32 Sdpr2Driver_Sg2Sep_init(Sdpr2Config *cfg)
{
    if (cfg == NULL) {
        D_00746E20.unk0 = -1;
        D_00746E20.unk4 = -1;
        D_00746E20.unk8 = 0;
        D_00746E20.unkC = 1;
        D_00746E20.unk10 = 0;
        D_00746E20.unk14 = 0;
        D_00746E20.unk18 = 0;
        D_00746E20.unk1C = 0;
    } else {
        D_00746E20.unk0 = cfg->unk0;
        D_00746E20.unk4 = cfg->unk4;
        D_00746E20.unk8 = cfg->unk8;
        D_00746E20.unkC = cfg->unkC;
        D_00746E20.unk10 = cfg->unk10;
        D_00746E20.unk14 = cfg->unk10;
        D_00746E20.unk18 = cfg->unk10;
        D_00746E20.unk1C = cfg->unk10;
    }
    sdpr2_setConfig(&D_00746E20);
    return sdpr2Driver_register(&Sdpr2Driver_Sg2Sep);
}
