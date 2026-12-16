#include "common.h"
#include "m2c_macros.h"

s64 __fixunssfdi(f32);                              /* extern */
M2C_UNK free(u32);                                  /* extern */
M2C_UNK func_0015DF6C();              /* extern */
s32 func_001651E4();                             /* extern */
M2C_UNK func_0016525C();                /* extern */
s32 func_001652A8();                             /* extern */
M2C_UNK func_001653D0();                         /* extern */
M2C_UNK func_0016563C(); /* extern */
s32 func_00260000();    /* extern */
s32 func_002601BC();              /* extern */
M2C_UNK func_00260374();       /* extern */
s32 func_0026059C();          /* extern */
float func_0026FA78();                 /* extern */
M2C_UNK func_0026FAA0();                 /* extern */
M2C_UNK func_0026FAE8();    /* extern */
M2C_UNK func_0026FB24();             /* extern */
void *func_0027CCFC();                /* extern */
void *func_0027CDB0();             /* extern */
s32 func_0027D194(M2C_UNK *, M2C_UNK (***)(M2C_UNK **)); /* extern */
s32 func_0027D248(M2C_UNK *, M2C_UNK (***)(M2C_UNK **)); /* extern */
s32 func_0027D2FC(M2C_UNK *, void *, M2C_UNK (**)(M2C_UNK **), s128, s128, s128, s32, s32); /* extern */
s32 func_0027D478(M2C_UNK *, M2C_UNK (***)(M2C_UNK **)); /* extern */
M2C_UNK func_0027EFE4();                    /* extern */
M2C_UNK func_0027F0BC();                    /* extern */
M2C_UNK func_002810C4();                   /* extern */
s32 func_00281870();                                /* extern */
M2C_UNK *func_00281994();                        /* extern */
M2C_UNK func_002840B0();                     /* extern */
M2C_UNK func_002840E8();                     /* extern */
M2C_UNK func_00284118();                     /* extern */
M2C_UNK func_0035AB88();              /* extern */
M2C_UNK func_0036D498();                         /* extern */
M2C_UNK func_0036D610();         /* extern */
M2C_UNK func_0036DA14();                         /* extern */
M2C_UNK func_0036DBF4();                         /* extern */
M2C_UNK (***func_0036EDAC(s32, M2C_UNK *, M2C_UNK *))(M2C_UNK); /* extern */
M2C_UNK func_0036EDE8(M2C_UNK (***)(M2C_UNK));      /* extern */
M2C_UNK func_0036F150(); /* extern */
void *func_0036F1EC();                        /* extern */
M2C_UNK func_00371290();                      /* extern */
M2C_UNK func_00371388();                         /* extern */
s8 func_003713F8();                      /* extern */
M2C_UNK func_00371424();            /* extern */
M2C_UNK func_003714A0();         /* extern */
M2C_UNK func_003714F4();         /* extern */
s32 func_003910F4();                          /* extern */
M2C_UNK func_003AFC08();                      /* extern */
s64 func_003AFE58();           /* extern */
s64 func_003B0A48();          /* extern */
s64 func_003B0B78();            /* extern */
s64 func_003B11D0();         /* extern */
f32 *func_003B1248();              /* extern */
M2C_UNK func_003B76D0();                    /* extern */
u32 func_003B7740();                        /* extern */
M2C_UNK func_003B7798();                    /* extern */
s32 func_003B7A00();                     /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
s128 *func_0041B800();                       /* extern */
s32 func_0041B8B0();                             /* extern */
M2C_UNK func_0042BDA0(); /* extern */
M2C_UNK func_00441F40();                   /* extern */
s128 func_0044BD80();      /* extern */
u32 func_0044E280();                             /* extern */
f32 func_004748AC();                /* extern */
M2C_UNK func_00512100();           /* extern */
M2C_UNK func_00512278();                      /* extern */
M2C_UNK func_00512334();                /* extern */
M2C_UNK func_005123FC();           /* extern */
M2C_UNK func_00513A9C();              /* extern */
M2C_UNK func_00513AE0();                      /* extern */
M2C_UNK func_00513B74();                /* extern */
void *func_005140F4();                /* extern */
M2C_UNK func_005179B0();              /* extern */
M2C_UNK func_00518008();              /* extern */
M2C_UNK func_00518848();                 /* extern */
M2C_UNK func_0051C684(M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK)); /* extern */
u32 malloc(u32, void *);                            /* extern */
s32 scePad2GetState(s32);                           /* extern */
s32 scePad2Read(s32, void *);                       /* extern */
M2C_UNK sceVibSetActParam(s32, M2C_UNK, s8 *, M2C_UNK); /* extern */
M2C_UNK strcat(s128 *, void *);                     /* extern */
s32 strcmp(void *, M2C_UNK *);                      /* extern */
M2C_UNK strcpy(s128 *, M2C_UNK *);                  /* extern */
s32 strncmp(void *, M2C_UNK *, M2C_UNK);            /* extern */
M2C_UNK func_00513B98();           /* static */
void func_00513E3C(); /* static */
void func_00513E78(); /* static */
void func_00513EB8(); /* static */
void func_00513EF4(); /* static */
u32 func_00513F40(); /* static */
u32 func_00513F8C(); /* static */
void func_00514014(); /* static */
void *func_00514630(); /* static */
void func_00514E60();         /* static */
void func_00515094(); /* static */
void func_005152A4(); /* static */
void func_005154B4(); /* static */
void func_00515698(); /* static */
s128 *func_00515894(); /* static */
void *func_005158F8(); /* static */
void *func_0051595C(); /* static */
void *func_005159A8(); /* static */
void func_00515A48(); /* static */
void func_00515A90(); /* static */
void func_00515AD8(); /* static */
void func_00515B24(); /* static */
s128 *func_00515F0C(); /* static */
s32 func_00516D54();                      /* static */
void *func_00517430(); /* static */
void func_00518E94(); /* static */
s128 *func_00519B6C(); /* static */
M2C_UNK (***func_0051BEFC(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), M2C_UNK (***arg2)(M2C_UNK), M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051BF70(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), s32 arg2, M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051BFE0(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), s32 arg2, M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051C050(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), s32 arg2, M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051C0B8(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), M2C_UNK (***arg2)(M2C_UNK), M2C_UNK))(M2C_UNK); /* static */
M2C_UNK (***func_0051C144(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK), M2C_UNK (***arg2)(M2C_UNK), M2C_UNK))(M2C_UNK); /* static */
void *func_0051C1E0(); /* static */
M2C_UNK (***func_0051C4FC(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK)))(M2C_UNK); /* static */
void func_0051C52C(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK)); /* static */
extern void *D_00649434;
extern u32 D_00649DC4;
extern s32 D_00691FD8;
extern s32 D_00691FDC;
extern M2C_UNK (*D_006A4438)(M2C_UNK **);
extern M2C_UNK (*D_006A4470)(M2C_UNK **);
extern M2C_UNK (*D_006A4508)(M2C_UNK **);
extern M2C_UNK (*D_006A4B48)(M2C_UNK **);
extern M2C_UNK (*D_006AF7B8)(M2C_UNK **);
extern M2C_UNK (*D_006AF7F0)(M2C_UNK **);
extern M2C_UNK D_006ECCA0;
extern M2C_UNK D_006ECCA8;
extern M2C_UNK D_006ECCB8;
extern M2C_UNK D_006ECCC8;
extern M2C_UNK D_006ECCD0;
extern M2C_UNK D_006ECCE0;
extern M2C_UNK D_006ECCE8;
extern M2C_UNK D_006ECCF8;
extern f32 D_006ECF00;
extern f32 D_006ECF04;
extern f32 D_006ECF08;
extern f32 D_006ECF0C;
extern f32 D_006ECF10;
extern f32 D_006ECF14;
extern f32 D_006ECF18;
extern f32 D_006ECF1C;
extern f32 D_006ECF20;
extern f32 D_006ECF28;
extern f32 D_006ECF2C;
extern f32 D_006ED0AC;
extern f32 D_006ED0B0;
extern f32 D_006ED0C4;
extern s128 D_006ED2B8;
extern s128 D_006ED2C8;
extern s128 D_006ED2D8;
extern s128 D_006ED2E8;
extern s128 D_006ED300;
extern s128 D_006ED318;
extern s128 D_006ED338;
extern s128 D_006ED348;
extern s128 D_006ED358;
extern s128 D_006ED370;
extern s128 D_006ED388;
extern s128 D_006ED3A0;
extern s128 D_006ED3B0;
extern s128 D_006ED3F0;
extern s128 D_006ED400;
extern f32 D_006ED580;
extern M2C_UNK D_006ED590;
extern M2C_UNK D_006ED5B0;
extern M2C_UNK D_006ED5D0;
extern M2C_UNK D_006ED5E8;
extern s128 D_006ED720;
extern M2C_UNK D_006EDC88;
extern M2C_UNK D_006EDCE8;
extern M2C_UNK D_006EDCF8;
extern M2C_UNK D_006EDD40;
extern M2C_UNK D_006EDD90;
extern M2C_UNK D_006EDDD8;
extern M2C_UNK D_006EDE28;
/*
Decompilation failure in function func_00513824:
Cannot find branch target .L00513810
*/
/*
Decompilation failure in function func_00513B98:
Cannot find branch target .L00513B84
*/
/*
Decompilation failure in function func_00514CB8:
Cannot find branch target .L00514CA4
*/
/*
Decompilation failure in function func_00516044:
Cannot find branch target .L00516030
*/
/*
Decompilation failure in function func_005174D8:
Cannot find branch target .L005174C4
*/
/*
Decompilation failure in function func_005175BC:
Cannot find branch target .L005175A8
*/
/*
Decompilation failure in function func_00517E14:
Cannot find branch target func_00517E14
*/
/*
Decompilation failure in function func_00517E34:
Cannot find branch target func_00517E34
*/
/*
Decompilation failure in function func_00517E54:
Cannot find branch target func_00517E54
*/
/*
Decompilation failure in function func_00517E74:
Cannot find branch target func_00517E74
*/
/*
Decompilation failure in function func_00519DD4:
Cannot find branch target .L00519DC0
*/
/*
Decompilation failure in function func_0051BEB8:
Cannot find branch target func_0051BEB8
*/

void func_005129B8(void *arg0, void *arg1, void *arg2, s32 arg3) {
    u8 sp[16];
    s8 sp10;
    void *var_s0;

    sp10 = 0;
    var_s0 = arg0;
    M2C_FIELD(var_s0, s32 *, 0x40) = arg3;
    M2C_FIELD(arg0, s128 *, 0) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(var_s0, s128 *, 0x10) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    M2C_FIELD(var_s0, s128 *, 0x20) = (s128) M2C_FIELD(arg2, s128 *, 0);
    M2C_FIELD(var_s0, s128 *, 0x30) = (s128) M2C_FIELD(arg2, s128 *, 0x10);
    M2C_FIELD(var_s0, s128 *, 0x50) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(var_s0, s128 *, 0x60) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    func_00512334(arg0 + 0x70, &sp10);
    func_005123FC(var_s0 + 0x80, sp);
    M2C_FIELD(var_s0, s16 *, 0x84) = -1;
    M2C_FIELD(var_s0, s32 *, 0x88) = 0;
    M2C_FIELD(var_s0, s16 *, 0x86) = -1;
    M2C_FIELD(var_s0, s8 *, 0x8C) = 0;
}
