#include "common.h"
#include "m2c_macros.h"

f32 dptofp(s32);                                    /* extern */
M2C_UNK func_001019B8();                      /* extern */
M2C_UNK func_0015DF14();           /* extern */
M2C_UNK func_0015DF6C();                         /* extern */
M2C_UNK func_0015E008();    /* extern */
M2C_UNK func_0015E060();          /* extern */
M2C_UNK func_0015E104();       /* extern */
M2C_UNK func_0015F49C();             /* extern */
M2C_UNK func_0015F580();                  /* extern */
s32 func_0016070C();                                /* extern */
M2C_UNK func_0016142C();                         /* extern */
M2C_UNK func_00161ED0();                            /* extern */
s32 func_00162C5C();                     /* extern */
M2C_UNK func_0016396C();             /* extern */
M2C_UNK func_00163C08();                  /* extern */
M2C_UNK func_00164070();                         /* extern */
void *func_00164AFC();                           /* extern */
M2C_UNK func_00164C38();       /* extern */
s16 func_00164CBC();        /* extern */
M2C_UNK func_00166330();                  /* extern */
M2C_UNK func_0016639C();                         /* extern */
M2C_UNK func_00167AB4();            /* extern */
f32 func_00168DAC();                                /* extern */
M2C_UNK func_00168DF0();                            /* extern */
M2C_UNK func_0016D768();                      /* extern */
void *func_0016DB9C();                        /* extern */
M2C_UNK func_0016E788();                 /* extern */
M2C_UNK func_0016EE20();                  /* extern */
M2C_UNK func_0016EEE8();                  /* extern */
M2C_UNK func_0016F1F8();      /* extern */
M2C_UNK func_0035AB88(); /* extern */
M2C_UNK func_0036C1F8();                      /* extern */
M2C_UNK func_0036C308();           /* extern */
M2C_UNK func_0036C3B4();   /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_0041A3D8();                      /* extern */
M2C_UNK **func_0041B800();                   /* extern */
s32 func_0041B8B0();                             /* extern */
s32 func_00428C30();                            /* extern */
M2C_UNK func_00441F40();                 /* extern */
M2C_UNK func_00441F70();      /* extern */
s128 func_0044BD3C(f32, f32, f32, f32);             /* extern */
f32 func_0044C39C();                            /* extern */
f32 func_0044C3A8();                            /* extern */
f32 func_0044C3B8();                            /* extern */
s128 func_0044C3C8();                      /* extern */
M2C_UNK *func_0044E280();                    /* extern */
M2C_UNK *func_0044E420();                    /* extern */
M2C_UNK func_0049C52C();                         /* extern */
M2C_UNK func_0049C5CC();          /* extern */
s32 func_0049CE4C();                             /* extern */
M2C_UNK func_0049CF2C();                      /* extern */
M2C_UNK func_0049CF34();          /* extern */
M2C_UNK func_0049CF78();                  /* extern */
M2C_UNK *func_0049CFC0();           /* extern */
M2C_UNK func_0049D00C(); /* extern */
f32 func_0049DAC0();              /* extern */
M2C_UNK func_0049E710(); /* extern */
M2C_UNK func_0049E720();                 /* extern */
M2C_UNK func_0049E830();                 /* extern */
M2C_UNK func_0049E908();          /* extern */
f32 func_0049E974();                            /* extern */
M2C_UNK func_0049ED0C(); /* extern */
M2C_UNK func_0049F108();                  /* extern */
M2C_UNK func_0049F1AC();          /* extern */
M2C_UNK func_0049F1BC();                  /* extern */
M2C_UNK func_0049F1EC();  /* extern */
M2C_UNK *malloc(M2C_UNK);                           /* extern */
M2C_UNK memmove(M2C_UNK, M2C_UNK, M2C_UNK);         /* extern */
s32 strchr(M2C_UNK *, s8);                          /* extern */
s32 strcmp(s8 *, M2C_UNK *);                        /* extern */
s32 func_0015FC98();                 /* static */
s32 func_0015FCD0();           /* static */
void func_00160918();                     /* static */
void func_001639D4();       /* static */
void func_00163E44();            /* static */
void func_001641A0();                 /* static */
f32 func_001642B0();                  /* static */
f32 func_0016436C();          /* static */
void func_001643B8();                 /* static */
void func_001643F4();            /* static */
void func_00164608();                     /* static */
s8 func_00164664();              /* static */
void func_00164DC8();      /* static */
s32 func_0016507C();                       /* static */
void *func_0016563C(); /* static */
M2C_UNK **func_001657F8();                  /* static */
void func_001658EC();                 /* static */
void func_0016612C();                     /* static */
void func_001661EC();                 /* static */
void func_001662E0();     /* static */
s32 func_00166380();         /* static */
extern f32 D_0063D55C;
extern void **D_0063D564;
extern s128 *D_0063D568;
extern void **D_0063D56C;
extern M2C_UNK ***D_0063D570;
extern u8 D_0063D574;
extern u8 D_0063D575;
extern u8 D_0063D576;
extern s32 D_0063D578;
extern s32 D_0063D57C;
extern s32 D_0063D580;
extern M2C_UNK **D_0063D588;
extern M2C_UNK **D_0063D58C;
extern M2C_UNK D_0063D590;
extern M2C_UNK *D_0063D5A8;
extern s32 D_0063D5AC;
extern f32 D_0063D86C;
extern M2C_UNK D_006A5C58;
extern M2C_UNK D_006A5CA0;
extern M2C_UNK D_006A5CD8;
extern M2C_UNK D_006A5DC0;
extern M2C_UNK D_006A5DE8;
extern M2C_UNK D_006A5E40;
extern M2C_UNK D_006A5E68;
extern M2C_UNK D_006A5EB8;
extern M2C_UNK D_006CD608;
extern M2C_UNK D_006CD618;
extern M2C_UNK D_006CD620;
extern M2C_UNK D_006CD800;
extern M2C_UNK D_006CD810;
extern M2C_UNK D_006CD818;
extern f32 D_006CD820;
extern f32 D_006CD824;
extern f32 D_006CD828;
extern f32 D_006CD82C;
extern M2C_UNK D_006CD840;
extern f32 D_006CD988;
extern f32 D_006CD98C;
extern f32 D_006CDA10;
extern f32 D_006CDA14;
extern f32 D_006CDA18;
extern f32 D_006CDA1C;
extern f32 D_006CDA20;
extern f32 D_006CDA24;
extern f32 D_006CDA28;
extern f32 D_006CDA2C;
extern f32 D_006CDA30;
extern f32 D_006CDA34;
extern f32 D_006CDA38;
extern f32 D_006CDA4C;
extern M2C_UNK D_006CDAA0;
extern M2C_UNK D_006CDBD0;
extern M2C_UNK D_006CDC00;
extern M2C_UNK D_006CDC18;
extern M2C_UNK D_006CDC20;
extern M2C_UNK D_006CDC40;
extern f32 D_006CDC7C;
extern f32 D_006CDC80;
extern f32 D_006CDC84;
extern s8 D_0072C808;
extern s8 D_007313A0;
extern s128 D_007313B0;
extern s8 D_007313C0;
extern M2C_UNK D_007313D0;
extern s128 D_00771DB0;
extern M2C_UNK func_0049C590;
/*
Decompilation failure in function func_0016507C:
Found jr instruction at _chunk.s line 3567, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/

void func_0015F800(M2C_UNK **arg0) {
    u8 scratch[16];
    M2C_UNK **var_s1;
    M2C_UNK **temp_v0;
    M2C_UNK **temp_v0_3;
    M2C_UNK **var_s0;
    M2C_UNK *temp_v0_2;

    var_s1 = arg0;
    temp_v0 = func_0041B800(0xC);
    var_s0 = temp_v0;
    func_0016EE20(temp_v0);
    func_0016EE20(var_s0 + 1);
    temp_v0_2 = func_0044E420(0xC);
    *var_s1 = var_s0;
    M2C_FIELD(var_s0, M2C_UNK **, 8) = temp_v0_2;
    M2C_FIELD(temp_v0_2, M2C_UNK **, 0) = temp_v0_2;
    M2C_FIELD(temp_v0_2, M2C_UNK **, 4) = temp_v0_2;
    temp_v0_3 = func_0041B800(0x100);
    var_s0 = temp_v0_3;
    func_0015F49C(temp_v0_3, 0);
    D_0063D588 = var_s0;
    return;
}
