#include "common.h"
#include "m2c_macros.h"

s32 DIntr();                                        /* extern */
M2C_UNK Sg2SepSetParam(s32, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
f32 dptofp(s32);                                    /* extern */
s64 fptodp(s32, s32);                               /* extern */
void *func_0015BA58();                    /* extern */
s32 func_0015BDE0();                                /* extern */
M2C_UNK func_0015BE30(); /* extern */
M2C_UNK func_0015BE88();       /* extern */
s32 func_001651E4();                         /* extern */
M2C_UNK func_00165220();                         /* extern */
void *func_0016533C();                           /* extern */
M2C_UNK func_00165410();                    /* extern */
M2C_UNK func_00165578();        /* extern */
M2C_UNK func_001BBC2C();     /* extern */
M2C_UNK func_001E0D74(); /* extern */
M2C_UNK func_001E1F5C();               /* extern */
M2C_UNK func_001F23F0();             /* extern */
s32 func_001F243C();                          /* extern */
void *func_001F273C();                        /* extern */
M2C_UNK func_001F28C4();  /* extern */
M2C_UNK func_0020AE70(); /* extern */
void *func_0020B130();                        /* extern */
M2C_UNK func_0020B3B8();                      /* extern */
M2C_UNK func_0020B3F4();                 /* extern */
void **func_0020B468();                       /* extern */
s32 func_0020B470();                          /* extern */
M2C_UNK func_00221644();                            /* extern */
s32 func_00221680();                                /* extern */
s32 func_00238F04();            /* extern */
s32 func_00238F88();         /* extern */
s32 func_002393A8();                             /* extern */
s32 func_002716BC();                                /* extern */
M2C_UNK func_0028FA34();   /* extern */
M2C_UNK func_0029023C(); /* extern */
M2C_UNK func_00331948();                      /* extern */
M2C_UNK func_003319A4(); /* extern */
M2C_UNK func_00331AA8();                      /* extern */
M2C_UNK func_00331EE4();    /* extern */
s32 func_00352868();                             /* extern */
M2C_UNK func_00352990();                            /* extern */
M2C_UNK func_00352A28();                  /* extern */
M2C_UNK func_00352BFC();                /* extern */
M2C_UNK func_00352CA4();                      /* extern */
s32 func_00352DA4();                 /* extern */
M2C_UNK func_003544E0();                            /* extern */
M2C_UNK func_00355794();                        /* extern */
M2C_UNK func_00355934(); /* extern */
M2C_UNK func_003575FC();                      /* extern */
s32 func_00357B80();        /* extern */
M2C_UNK func_00358C18();                         /* extern */
M2C_UNK func_003592F4();                            /* extern */
M2C_UNK func_00359368();                         /* extern */
s32 func_003594A4();                     /* extern */
s32 func_0035AC60();                             /* extern */
M2C_UNK func_0035AC6C();                         /* extern */
M2C_UNK func_0035AEDC();                  /* extern */
s32 func_0035C5A8();                      /* extern */
M2C_UNK func_0035C7EC();        /* extern */
M2C_UNK func_0035CA1C();                  /* extern */
M2C_UNK func_00362178();                      /* extern */
s32 func_00363AD8();                            /* extern */
s32 func_00363DC8();                      /* extern */
s32 func_003647AC();                                /* extern */
s32 func_00365EE0();                       /* extern */
s32 func_00365F78();                       /* extern */
M2C_UNK func_00366038();        /* extern */
s32 func_00366724();                          /* extern */
s32 func_00366880();           /* extern */
s32 func_00366B48();                       /* extern */
s8 func_00366BB8();            /* extern */
s32 func_00366C64();           /* extern */
f32 func_00367B04();                             /* extern */
f32 func_0036DA14();                             /* extern */
f32 func_0036DBF4();                             /* extern */
f32 func_0036DEC8();                             /* extern */
s32 func_00370488();                       /* extern */
M2C_UNK **func_003704E8();                       /* extern */
s32 func_0037052C();                             /* extern */
M2C_UNK func_00370568();                         /* extern */
M2C_UNK func_003713F8();                 /* extern */
M2C_UNK func_0037BDC8(); /* extern */
M2C_UNK func_0037C0D8();       /* extern */
s32 func_003C72E8();    /* extern */
M2C_UNK func_003C7D78();                     /* extern */
M2C_UNK func_003C7FD0();            /* extern */
M2C_UNK func_003C8A60();                    /* extern */
M2C_UNK func_003C8D28();                    /* extern */
s32 func_003C9648();                             /* extern */
M2C_UNK func_003FC658();                         /* extern */
s32 func_00403808();                             /* extern */
M2C_UNK func_004159F8();              /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_0041A3D8();                      /* extern */
M2C_UNK *func_0041B800();                    /* extern */
s32 *func_0041B8B0();                            /* extern */
s32 func_00428C30();                            /* extern */
s32 func_0042A450();                              /* extern */
M2C_UNK func_0042BDA0(); /* extern */
M2C_UNK func_00432630(); /* extern */
M2C_UNK func_00436E30();                /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
M2C_UNK func_00441F40();                      /* extern */
M2C_UNK func_00441F70();         /* extern */
s128 func_0044BD3C(f32, f32, f32, f32);          /* extern */
f32 func_0044C3A8();                /* extern */
M2C_UNK func_0049FEAC(); /* extern */
M2C_UNK func_004C59CC();           /* extern */
M2C_UNK func_004C5AFC();                    /* extern */
M2C_UNK func_005B0894();    /* extern */
M2C_UNK func_005B33F0();                      /* extern */
M2C_UNK func_005B36A0();                      /* extern */
M2C_UNK func_005B36E0();                      /* extern */
M2C_UNK func_005B3AC0();               /* extern */
M2C_UNK func_005B3CEC();            /* extern */
s32 func_005B47D0();          /* extern */
M2C_UNK func_005B4838();           /* extern */
M2C_UNK func_005B4B28();                  /* extern */
s32 *func_005B4B30();                       /* extern */
M2C_UNK func_005B4C08();               /* extern */
M2C_UNK func_005B4E14();        /* extern */
M2C_UNK func_005B4FB4(); /* extern */
M2C_UNK func_005B514C(); /* extern */
M2C_UNK func_005B5230(); /* extern */
M2C_UNK func_005B5534();               /* extern */
M2C_UNK func_005B558C();           /* extern */
M2C_UNK func_005B559C();                  /* extern */
M2C_UNK func_005B55E0();     /* extern */
M2C_UNK func_005B55F0();        /* extern */
M2C_UNK func_005B5600();                   /* extern */
M2C_UNK func_005B5608();                         /* extern */
M2C_UNK func_00626C68();                  /* extern */
M2C_UNK func_00626C70();                        /* extern */
M2C_UNK func_00626D48();                  /* extern */
M2C_UNK func_00626D78();  /* extern */
M2C_UNK func_00626EF0();                       /* extern */
M2C_UNK func_00626FB0(); /* extern */
M2C_UNK func_00627128();      /* extern */
M2C_UNK func_006271F8();                       /* extern */
M2C_UNK func_00627550();                    /* extern */
M2C_UNK func_00627600();            /* extern */
M2C_UNK func_00627718();             /* extern */
M2C_UNK func_00627FC0();                /* extern */
M2C_UNK memmove(M2C_UNK ***, M2C_UNK ***, s32);     /* extern */
s32 sceDeci2Open(M2C_UNK, u8 *, M2C_UNK *);         /* extern */
M2C_UNK sceVu0CameraMatrix(void *, M2C_UNK *, s128 *, s128); /* extern */
s32 sprintf(M2C_UNK *, s128, u8);                   /* extern */
M2C_UNK strcpy(s32, void *);                        /* extern */
s32 strlen(void *);                                 /* extern */
f32 func_00356894();     /* static */
s32 func_00359208();                                /* static */
void func_003593BC();                     /* static */
void func_003593F0();                     /* static */
void func_00359470();                /* static */
s32 func_00359D08();                                /* static */
f32 func_00359E48(); /* static */
f32 func_0035AA50();     /* static */
void func_0035AB88();           /* static */
s32 func_0035BD30();           /* static */
void func_0035C054();                 /* static */
void func_0035C378();       /* static */
void func_0035C5B0();                 /* static */
extern f32 D_00635488;
extern s32 D_00647A60;
extern void *D_00697D28;
extern s128 D_00697D30;
extern s32 D_00697D44;
extern u8 D_00697D48;
extern void **D_00697D4C;
extern s32 D_00697F90;
extern s32 D_006981A8;
extern M2C_UNK D_006AD860;
extern M2C_UNK D_006B3CE0;
extern M2C_UNK D_006B3D28;
extern M2C_UNK D_006B3D50;
extern M2C_UNK D_006B3D70;
extern f32 D_007136D0;
extern f32 D_007136D4;
extern f32 D_007136D8;
extern f32 D_007136DC;
extern f32 D_007136E0;
extern f32 D_007136E4;
extern f32 D_007136E8;
extern f32 D_007136EC;
extern f32 D_007136F0;
extern f32 D_007136F4;
extern f32 D_007136F8;
extern M2C_UNK D_00713710;
extern s8 D_00713730;
extern s8 D_00713740;
extern f32 D_00713754;
extern s128 D_00713760;
extern M2C_UNK D_00713770;
extern s8 D_00713820;
extern M2C_UNK D_007138B8;
extern M2C_UNK D_00713958;
extern M2C_UNK D_00713960;
extern M2C_UNK D_00713968;
extern M2C_UNK D_00713970;
extern M2C_UNK D_00713988;
extern M2C_UNK D_007139A0;
extern f32 D_00713A24;
extern f32 D_00713A28;
extern f32 D_00713A2C;
extern f32 D_00713A30;
extern f32 D_00713A34;
extern f32 D_00713A38;
extern f32 D_00713A3C;
extern f32 D_00713A40;
extern f32 D_00713A44;
extern f32 D_00713A48;
extern f32 D_00713A4C;
extern f32 D_00713A50;
extern f32 D_00713A54;
extern M2C_UNK D_00713A58;
extern M2C_UNK D_00713A60;
extern M2C_UNK D_00713A80;
extern M2C_UNK D_00713A90;
extern M2C_UNK D_00713A98;
extern f32 D_00713AB8;
extern f32 D_00713ABC;
extern M2C_UNK D_00713AC0;
extern M2C_UNK D_00713AF8;
extern M2C_UNK D_00713B38;
extern M2C_UNK D_00713B68;
extern M2C_UNK D_00713BA0;
extern f32 D_00713BC8;
extern f32 D_00713BCC;
extern M2C_UNK D_00713BF0;
extern M2C_UNK D_00713C08;
extern M2C_UNK D_00713C48;
extern s8 D_00713C80;
extern u8 D_0072BFB4;
extern u8 D_00742308;
extern M2C_UNK D_00742440;
extern M2C_UNK D_00742840;
extern M2C_UNK D_00772900;
extern M2C_UNK func_003317FC;
extern M2C_UNK func_0057F63C;
extern M2C_UNK func_0057F658;
/*
Decompilation failure in function func_00357804:
Found jr instruction at _chunk.s line 1839, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/

void func_0035C4D0(M2C_UNK **arg0, s32 arg1) {
    s32 temp_t6;
    s32 temp_v0;
    u8 temp_s1;

    temp_s1 = arg1 & 0xFF;
    temp_v0 = DIntr();
    M2C_FIELD(arg0, s8 *, 0xC4) = 1;
    if (M2C_FIELD(arg0, u8 *, 0xC) != 0) {
        goto block_7;
    }
    if (func_00403808(M2C_FIELD(arg0, s32 *, 0x68)) == 0) {
        goto block_3;
    }
    func_003FC658(M2C_FIELD(arg0, s32 *, 0x68));
    D_00697D44 -= 1;
block_3:
    if (temp_v0 == 0) {
        goto block_6;
    }
    func_0043FBF0();
    return;
block_6:
    return;
block_7:
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x88);
    if (temp_t6 != 0) {
        goto block_9;
    }
    M2C_FIELD(arg0, s8 *, 0x78) = 1;
    M2C_FIELD(arg0, u8 *, 0x79) = temp_s1;
    func_003C8D28(M2C_FIELD(arg0, s32 *, 0x6C), 0);
    goto block_3;
block_9:
    if (temp_t6 != 1) {
        goto block_3;
    }
    func_003C7D78(M2C_FIELD(arg0, s32 *, 0x6C), temp_s1);
    goto block_3;
}
