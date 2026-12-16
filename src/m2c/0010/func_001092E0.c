#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0(s32 *);                              /* extern */
s32 func_00100518();                              /* extern */
s32 func_0010070C();                                /* extern */
M2C_UNK *func_00101584();                    /* extern */
M2C_UNK func_001024CC();                         /* extern */
M2C_UNK func_00102608();                   /* extern */
M2C_UNK func_001029B4();                    /* extern */
M2C_UNK func_00102C54();                         /* extern */
M2C_UNK func_00102CAC();       /* extern */
M2C_UNK func_0010319C();                            /* extern */
M2C_UNK func_00103DD8();                            /* extern */
M2C_UNK func_00104018();                            /* extern */
M2C_UNK func_00105710();                         /* extern */
M2C_UNK func_00105820();                         /* extern */
M2C_UNK func_00105E18();                         /* extern */
M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);     /* extern */
s32 func_00108F0C();                          /* extern */
void func_00109174(s32, void *, s32);            /* extern */
M2C_UNK func_00109644();                      /* extern */
M2C_UNK func_00109680();                      /* extern */
M2C_UNK func_001096A0();                      /* extern */
M2C_UNK func_001096C4();                      /* extern */
M2C_UNK func_0010CC1C();                         /* extern */
M2C_UNK func_0010CCF0();                         /* extern */
M2C_UNK func_0010CFFC();                            /* extern */
M2C_UNK func_0010D3DC();                         /* extern */
M2C_UNK func_0010D8B8();                            /* extern */
M2C_UNK func_0010DB08();                  /* extern */
M2C_UNK func_0010F634();            /* extern */
M2C_UNK func_0010F6E8();            /* extern */
M2C_UNK func_0015DC24();                         /* extern */
M2C_UNK func_0015DCF4();                    /* extern */
s32 *func_0016533C();                         /* extern */
s32 func_001C55B4();                                /* extern */
s32 func_001C55D8();                     /* extern */
s32 func_001C561C();                                /* extern */
s32 func_001C5D38();                     /* extern */
M2C_UNK func_0020AF68();                      /* extern */
void *func_0020B130();                        /* extern */
void func_0020B76C(void *, void *);              /* extern */
M2C_UNK func_0020BC18();                            /* extern */
s32 func_00236878();                                /* extern */
s32 func_00236908();                                /* extern */
s32 func_00236928();                                /* extern */
s32 func_0023C168();                     /* extern */
M2C_UNK func_0023C194();        /* extern */
s32 func_00246F88();                  /* extern */
M2C_UNK func_00267F8C();                 /* extern */
s32 func_00271764();                                /* extern */
M2C_UNK func_0027242C();      /* extern */
M2C_UNK func_00278014();                            /* extern */
M2C_UNK func_00280190();                 /* extern */
M2C_UNK func_002801EC();                    /* extern */
s32 func_00281870();                                /* extern */
s32 func_0028197C();                     /* extern */
s32 func_00281994();                             /* extern */
s32 func_003216BC();                                /* extern */
M2C_UNK func_0035AB88();           /* extern */
M2C_UNK func_00371424();            /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK **func_0041B800();                   /* extern */
M2C_UNK func_004270F0();            /* extern */
M2C_UNK func_0042C190();                 /* extern */
M2C_UNK func_0042C5A8();                 /* extern */
s32 func_0043FBA0();                                /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
M2C_UNK func_00441F40();                         /* extern */
M2C_UNK func_00442BA4();             /* extern */
M2C_UNK *func_0044E280();                    /* extern */
M2C_UNK func_0044E2D8(); /* extern */
M2C_UNK func_0044E3DC();          /* extern */
void func_00104434();           /* static */
void func_0010A3DC();                     /* static */
void func_0010C948();                     /* static */
void func_0010C97C();                     /* static */
void func_0010CD14();                 /* static */
void func_0010DEAC();                 /* static */
extern s32 D_0062EB94;
extern s32 D_0062EB98;
extern s32 D_0062EB9C;
extern s32 D_0062EBA0;
extern s32 D_0062EBAC;
extern M2C_UNK D_0062FEE0;
extern s32 D_0063023C;
extern M2C_UNK D_00630248;
extern u8 D_00630274;
extern M2C_UNK **D_00630278;
extern M2C_UNK **D_00630280;
extern s32 D_006496FC;
extern s32 D_00649910;
extern s32 D_00649D60;
extern M2C_UNK D_006A2E50;
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006A2F18;
extern M2C_UNK D_006A3280;
extern M2C_UNK D_006A3348;
extern M2C_UNK D_006A3510;
extern M2C_UNK D_006A3530;
extern M2C_UNK D_006A3550;
extern M2C_UNK D_006A3B68;
extern s32 D_006B7F90;
extern M2C_UNK D_006B8140;
extern M2C_UNK D_006B8298;
extern M2C_UNK D_006B9A00;
extern M2C_UNK D_006BA408;
extern M2C_UNK D_006BA480;
extern M2C_UNK D_0072D688;
extern M2C_UNK D_0072D858;
extern s8 D_0072DCF8;
extern M2C_UNK D_0072DD00;

s32 func_001092E0(s32 arg0, void *arg1, M2C_UNK *arg2) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = M2C_FIELD(arg1, s32 *, 0xFC);
    func_0035AB88(sp, arg2);
    func_00109174(arg0, arg1, func_0023C168(temp_s0, sp));
    return arg0;
}
