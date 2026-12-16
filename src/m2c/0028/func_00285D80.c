#include "common.h"
#include "m2c_macros.h"

s32 DIntr();                                        /* extern */
M2C_UNK StartThread(s32, M2C_UNK);                  /* extern */
s32 func_001DA880();     /* extern */
s32 func_001DB164();                /* extern */
M2C_UNK func_001DB6A4();        /* extern */
M2C_UNK func_001DB798();                   /* extern */
M2C_UNK func_001E1D84();                      /* extern */
M2C_UNK func_001E1E6C();                  /* extern */
M2C_UNK func_001E4A64(); /* extern */
M2C_UNK func_001E4BC4(); /* extern */
M2C_UNK func_001E744C();             /* extern */
M2C_UNK func_001E7464();             /* extern */
M2C_UNK func_001E7484();             /* extern */
M2C_UNK func_001E7490();             /* extern */
M2C_UNK func_001E7510();                /* extern */
M2C_UNK func_001E7708();             /* extern */
M2C_UNK func_001E825C(); /* extern */
M2C_UNK func_001E8380();                  /* extern */
s32 func_001E8BE8();          /* extern */
M2C_UNK func_001F0268();                      /* extern */
M2C_UNK func_0020B498();             /* extern */
M2C_UNK func_0020B8F0();                  /* extern */
s32 func_00221644();                                /* extern */
M2C_UNK func_00244140();      /* extern */
M2C_UNK func_00244224();      /* extern */
M2C_UNK func_00244348();  /* extern */
s8 func_002445E4();                /* extern */
s8 func_00244608();                /* extern */
s8 func_0024462C();                         /* extern */
s8 func_00244650();                         /* extern */
M2C_UNK func_0024B820();          /* extern */
M2C_UNK func_0024B828();                   /* extern */
M2C_UNK func_0024DA28();                   /* extern */
M2C_UNK func_0024DAC0();                   /* extern */
M2C_UNK **func_0024DC84();     /* extern */
s32 func_0024DC9C();           /* extern */
M2C_UNK func_00252B3C(); /* extern */
M2C_UNK func_00252B8C();             /* extern */
M2C_UNK func_00252BC4(); /* extern */
s32 func_00252C18();                      /* extern */
s32 func_00252E1C();                                /* extern */
M2C_UNK func_002540CC(); /* extern */
M2C_UNK **func_002716BC();                          /* extern */
s32 func_00283F54();                             /* extern */
M2C_UNK func_00284140();            /* extern */
s32 func_00284178();                                /* extern */
s64 func_002845A0();                                /* extern */
s32 func_002845DC();                             /* extern */
void **func_002845F8();                          /* extern */
M2C_UNK func_0029023C(); /* extern */
M2C_UNK func_0029045C(); /* extern */
void *func_00359EF8(); /* extern */
s128 *func_00359F44();                /* extern */
M2C_UNK func_0035AB88();           /* extern */
void *func_003704E8();                           /* extern */
s32 func_0037052C();                         /* extern */
s32 func_003713F8();              /* extern */
void *func_003B2448(int, int, int, int, int, int, int);    /* extern */
M2C_UNK func_003B3C48();         /* extern */
s32 func_003B7820();                             /* extern */
M2C_UNK func_003B7840();                    /* extern */
void *func_00403DA0();                              /* extern */
s32 *func_00412CB0();                        /* extern */
M2C_UNK func_00413280();     /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_0041A3D8();                         /* extern */
M2C_UNK **func_0041B800();                   /* extern */
M2C_UNK func_004357C0(); /* extern */
s32 func_004358E0(void *, void (*)(), M2C_UNK *, s32, M2C_UNK *, s32); /* extern */
M2C_UNK func_00435A00();                            /* extern */
M2C_UNK func_00435D60();                     /* extern */
M2C_UNK func_00436628();                     /* extern */
M2C_UNK func_004387C8();                   /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
M2C_UNK func_00441F40(); /* extern */
M2C_UNK func_00441F70();      /* extern */
s128 func_0044BD80();          /* extern */
f32 func_004748AC();                /* extern */
M2C_UNK func_0049A688();                        /* extern */
M2C_UNK func_0051E720(); /* extern */
M2C_UNK func_0051E8F4();        /* extern */
M2C_UNK func_0051EA20();        /* extern */
M2C_UNK func_0051EBE4();                      /* extern */
M2C_UNK func_0051EDF0();                       /* extern */
M2C_UNK func_0051F044();     /* extern */
M2C_UNK func_0051F0AC(); /* extern */
M2C_UNK func_0051FBC8();                         /* extern */
M2C_UNK func_0051FC80();          /* extern */
M2C_UNK func_0051FC90();                  /* extern */
M2C_UNK func_0051FCC0();  /* extern */
M2C_UNK func_0051FD50();                       /* extern */
M2C_UNK func_0051FD98();   /* extern */
M2C_UNK func_0051FEC4();                  /* extern */
void *func_0051FF88();                  /* extern */
s32 func_00520004();                             /* extern */
M2C_UNK func_00520104();                         /* extern */
s32 func_00520188();                             /* extern */
M2C_UNK func_00520210();            /* extern */
M2C_UNK func_0052028C();                         /* extern */
M2C_UNK func_00520EF8();        /* extern */
M2C_UNK func_005210E0();                  /* extern */
s32 func_005211D4();                     /* extern */
M2C_UNK func_00521410();    /* extern */
M2C_UNK func_00521D50();             /* extern */
M2C_UNK sceDmaSend(s32 *, s32);                     /* extern */
M2C_UNK sceGsExecStoreImage(void **, s32);          /* extern */
M2C_UNK sceGsSetDefStoreImage(void **, s16, s16, M2C_UNK); /* extern */
M2C_UNK sceGsSyncPath(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK sprintf(void *, M2C_UNK *, s32);            /* extern */
M2C_UNK strncat(M2C_UNK **, M2C_UNK **, M2C_UNK);   /* extern */
M2C_UNK strncpy(M2C_UNK **, M2C_UNK **, M2C_UNK);   /* extern */
void func_00284614();                       /* static */
void func_0028469C(); /* static */
void func_00284A28(); /* static */
void func_00287480();                               /* static */
void func_00288BD4(); /* static */
void func_0028933C();           /* static */
void func_00289D6C();           /* static */
void func_0028A3D0(); /* static */
void func_0028A41C();                /* static */
extern u8 D_006354FE;
extern u8 D_00635500;
extern s32 D_0064942C;
extern void *D_00649434;
extern s32 D_0064943C;
extern void *D_00649DC0;
extern s32 D_00649DC4;
extern M2C_UNK D_00649DD0;
extern s32 D_00649DE0;
extern s32 *D_00649DE4;
extern M2C_UNK D_00649DF0;
extern M2C_UNK **D_0064ADF0;
extern s32 D_0064AE00;
extern s32 D_0064AE10;
extern M2C_UNK D_0064AE20;
extern s128 D_0064AEA0;
extern f32 D_0064AEE0;
extern s8 D_0064AEE4;
extern s8 D_0064AEE5;
extern M2C_UNK D_0064AEF0;
extern s32 D_0064F6F0;
extern s8 D_0064F6F4;
extern s8 D_0064F6F5;
extern M2C_UNK D_0064F700;
extern s32 D_00650B00;
extern u8 D_00650BA8;
extern M2C_UNK D_00650BB0;
extern M2C_UNK D_00650CA0;
extern M2C_UNK **D_006910E0;
extern M2C_UNK D_006AF860;
extern M2C_UNK D_006AF880;
extern M2C_UNK D_006AF8A0;
extern M2C_UNK D_006AF8E0;
extern M2C_UNK D_006AF900;
extern M2C_UNK D_006AF928;
extern M2C_UNK D_006AF938;
extern M2C_UNK D_006EE118;
extern s64 D_006EE140;
extern f32 D_006EE22C;
extern M2C_UNK D_006EE290;
extern f32 D_006EE524;
extern M2C_UNK D_006EE528;
extern f32 D_006EE530;
extern f32 D_006EE534;
extern f32 D_006EE538;
extern f32 D_006EE53C;
extern f32 D_006EE540;
extern M2C_UNK D_006EE5D0;
extern f32 D_006EE5E0;
extern M2C_UNK D_006EE5F0;
extern M2C_UNK D_006EE610;
extern f32 D_006EE61C;
extern M2C_UNK *D_006EE620;
extern M2C_UNK *D_006EE628;
extern M2C_UNK *D_006EE630;
extern M2C_UNK D_006EE638;
extern f32 D_006EE63C;
extern f32 D_006EE640;
extern M2C_UNK D_006EE6B0;
extern s8 D_0072C7A0;
extern s8 D_0072D4A8;
extern M2C_UNK D_00734070;
extern void *D_0073FB30;
extern s8 D_0073FBA0;
extern s32 D_0073FBB0;
extern s8 D_0073FC40;
extern M2C_UNK D_0073FC50;
extern s8 D_00771798;
extern s32 D_007726B8;
extern s32 D_007726BC;
/*
Decompilation failure in function func_00287D74:
Found jr instruction at _chunk.s line 3044, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/

s32 *func_00285D80(void) {
    s32 *temp_t7;
    s32 *var_v0;
    s32 temp_t6;
    s32 var_s1;
    s8 *var_s0;

    temp_t6 = D_0064F6F0;
    if (temp_t6 < 0x80) {
        goto block_5;
    }
    var_s1 = 1;
    var_s0 = &D_0073FBA0;
    D_0064F6F4 = 1;
    if (D_0073FBA0 != 0) {
        goto block_3;
    }
    func_0051FD50(&D_0073FBB0);
    D_0073FBA0 = 1;
block_3:
    var_v0 = &D_0073FBB0;
block_4:
    return var_v0;
block_5:
    D_0064F6F0 = temp_t6 + 1;
    temp_t7 = (s32 *)((u8 *)&D_0064AEF0 + (temp_t6 * 0x90));
    *temp_t7 = 0;
    var_v0 = temp_t7;
    goto block_4;
}
