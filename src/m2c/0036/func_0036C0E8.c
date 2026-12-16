#include "common.h"
#include "m2c_macros.h"

s32 DIntr();                                        /* extern */
M2C_UNK _ZN13MotNodeStruct7reserveEi(M2C_UNK **, s32); /* extern */
s32 errorProcessor(s32, s32, void *);               /* extern */
M2C_UNK func_001043E8(void *, M2C_UNK, M2C_UNK);    /* extern */
M2C_UNK func_00104470(void *, M2C_UNK);             /* extern */
f32 func_001044B8(void *, M2C_UNK);                 /* extern */
s32 func_001082F4();                                /* extern */
M2C_UNK func_00108548();                            /* extern */
s128 func_00108830();                               /* extern */
M2C_UNK func_0010CD14(void *);                      /* extern */
M2C_UNK func_001653D0(M2C_UNK *);                   /* extern */
M2C_UNK func_00165578(M2C_UNK *, s128 *, M2C_UNK);  /* extern */
M2C_UNK func_00168838(f32, f32);                    /* extern */
M2C_UNK func_001DDB60(s32);                         /* extern */
M2C_UNK func_001F0268(s32);                         /* extern */
M2C_UNK func_0020BC3C(s32, M2C_UNK, f32);           /* extern */
M2C_UNK func_0020BD78(s128 *, M2C_UNK, f32);        /* extern */
M2C_UNK func_0020C0F8(f32, f32, f32, M2C_UNK);      /* extern */
M2C_UNK func_0020C2F4(void *, M2C_UNK);             /* extern */
f32 func_0021B468(s32);                             /* extern */
M2C_UNK func_00239324(s128 *, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
s32 func_0023C194(s32, s128 *, M2C_UNK);            /* extern */
s32 func_0023CDB4(s32);                             /* extern */
M2C_UNK func_0023CF80(s32);                         /* extern */
M2C_UNK func_002478EC(M2C_UNK *);                   /* extern */
M2C_UNK func_00247A9C(M2C_UNK *, s128, s128, s128); /* extern */
s32 func_0025EE38(s32, M2C_UNK **);                 /* extern */
M2C_UNK func_0025F738(M2C_UNK *);                   /* extern */
s32 func_002658D4(s16);                             /* extern */
void *func_00265918(s16, s32);                      /* extern */
M2C_UNK func_00266E68(f32);                         /* extern */
void *func_00266EB8();                              /* extern */
M2C_UNK func_0026CCF0(M2C_UNK);                     /* extern */
s32 func_002716BC();                                /* extern */
void *func_0027F8CC(s32, s128 *, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_002814A0(s32, s128 *, s128 *, s128 *); /* extern */
s32 func_00281870();                                /* extern */
s32 func_00281994(s32);                             /* extern */
s32 func_0028A31C();                                /* extern */
s32 func_0028A700(s32, s32);                        /* extern */
M2C_UNK func_0029023C(s128 *, M2C_UNK, M2C_UNK, M2C_UNK, s128, s128, s128, s128); /* extern */
M2C_UNK func_002BC154(void *, s128 *, s128, s128);  /* extern */
M2C_UNK func_002BD2A0(void *, s128 *, s128 *, s128 *, s128, s128); /* extern */
s32 func_002BD32C(void *, s128, s128);              /* extern */
M2C_UNK func_002BD378(s128 *, M2C_UNK, s128, s128); /* extern */
M2C_UNK func_002BD3D8(s128 *, M2C_UNK, s128, s128); /* extern */
M2C_UNK func_002BD604(void *);                      /* extern */
M2C_UNK func_002BD9EC(void *, M2C_UNK);             /* extern */
void *func_002BE028();                            /* extern */
M2C_UNK func_002BFDD4();                            /* extern */
s32 func_002BFE0C();                                /* extern */
M2C_UNK func_002E4D14(void *, M2C_UNK);             /* extern */
s32 func_002E4E1C(void *, M2C_UNK);                 /* extern */
s32 func_002E4E2C(void *, M2C_UNK);                 /* extern */
M2C_UNK func_002E9D04(void *);                      /* extern */
s32 func_002EA150(void *);                          /* extern */
s32 func_002EA2A8(void *);                          /* extern */
M2C_UNK func_002EA36C(void *);                      /* extern */
void *func_0031AF8C(void *, M2C_UNK *, M2C_UNK, f32); /* extern */
s32 func_003216BC();                                /* extern */
s32 func_00325F08(void *);                          /* extern */
M2C_UNK **func_0032FB64(void *);                    /* extern */
M2C_UNK **func_0032FBA8(void *);                    /* extern */
M2C_UNK **func_0032FCEC(void *);                    /* extern */
M2C_UNK **func_0032FFD8(void *);                    /* extern */
M2C_UNK func_00332428(s32, M2C_UNK);                /* extern */
M2C_UNK func_0033A980(s32, M2C_UNK);                /* extern */
void *func_0033E5D8(void *);                          /* extern */
M2C_UNK *func_0034367C(void *, M2C_UNK *, M2C_UNK); /* extern */
s32 func_00343800(void *);                          /* extern */
s32 func_003439A0(void *, M2C_UNK);                 /* extern */
M2C_UNK func_00343FB8(void *);                      /* extern */
s32 func_00344C58(void *);                          /* extern */
s32 func_00344CAC(void *);                          /* extern */
s32 func_00344CF4(void *);                          /* extern */
void *func_00344DA0(void *);                        /* extern */
M2C_UNK func_00349B50(void *, M2C_UNK *);           /* extern */
s32 func_00350988();                                /* extern */
M2C_UNK func_00350FA8(M2C_UNK *, M2C_UNK *);        /* extern */
s32 func_00351218(void *);                          /* extern */
M2C_UNK func_00359D08();                            /* extern */
void *func_00359E74(s128 *, M2C_UNK);               /* extern */
s128 func_0035A17C(M2C_UNK *);                      /* extern */
M2C_UNK func_0035AB88(s128 *, M2C_UNK *);           /* extern */
M2C_UNK func_00362178(s128 *);                      /* extern */
M2C_UNK func_0036252C(s128 *, s128, M2C_UNK, M2C_UNK, f32); /* extern */
M2C_UNK func_0036D610(void *, s128 *, s128 *);      /* extern */
s128 *func_0036D6F4(void *, s128 *);                /* extern */
M2C_UNK func_0036D7C8(void *, s128 *, s128 *);      /* extern */
f32 func_0036DA14(f32);                             /* extern */
f32 func_0036DBF4(f32);                             /* extern */
M2C_UNK func_0036E1C4(M2C_UNK *);                   /* extern */
M2C_UNK func_0036EDE8(s32);                         /* extern */
M2C_UNK func_0036EE38();                            /* extern */
s128 *func_0036F1EC(void *);                        /* extern */
M2C_UNK func_0036F274(void *, s128 *);              /* extern */
f32 func_0036F548(M2C_UNK *, f32, f32);             /* extern */
M2C_UNK func_0036F6DC(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s128 func_0036F83C(void *);                         /* extern */
M2C_UNK func_0036F8C8(void *);                      /* extern */
M2C_UNK func_0036F954(void *, f32);                 /* extern */
s32 func_003704E8(s32);                             /* extern */
s32 func_00370CF8();                                /* extern */
s32 func_00370DEC(s32, s32 *);                      /* extern */
M2C_UNK func_003714F4(s32, s128 *, void *);         /* extern */
f32 func_00377AF4(f32, f32);                        /* extern */
f32 func_00377CB8();                                /* extern */
M2C_UNK func_00378100(M2C_UNK **, s128 *);          /* extern */
M2C_UNK func_003781D0(void *, M2C_UNK **);          /* extern */
M2C_UNK func_0037A6DC(M2C_UNK **, M2C_UNK);         /* extern */
f32 func_0037A6E4(s32);                             /* extern */
M2C_UNK func_0037A738(s32, f32);                    /* extern */
M2C_UNK func_0037A948();                            /* extern */
f32 func_0037B960(M2C_UNK *, M2C_UNK);              /* extern */
M2C_UNK func_0037C384(void *);                      /* extern */
f32 func_00383384(f32, f32);                        /* extern */
M2C_UNK func_0038FFA8();                            /* extern */
M2C_UNK func_003900B8();                            /* extern */
M2C_UNK func_00390908(f32);                         /* extern */
M2C_UNK func_00390A54(f32);                         /* extern */
M2C_UNK func_00390B0C(f32);                         /* extern */
M2C_UNK func_00390C10(f32);                         /* extern */
M2C_UNK func_00390DC0(f32);                         /* extern */
s32 func_003ADD08(void *, s32, M2C_UNK, M2C_UNK);   /* extern */
M2C_UNK func_003AE868(void *);                      /* extern */
M2C_UNK func_003AFB90(void *, void *);              /* extern */
void *func_003AFDD8(s32, s32, M2C_UNK, M2C_UNK);    /* extern */
s32 func_003B3680(void *, void *);                  /* extern */
M2C_UNK func_003B3740(void *, void *);              /* extern */
M2C_UNK func_003B3D98(void *, void *);              /* extern */
s32 func_003B7820(s32);                             /* extern */
M2C_UNK func_003B7840(s32, s32);                    /* extern */
M2C_UNK func_003B89D0(s32, s32);                    /* extern */
void *func_003B8FE0(s32, M2C_UNK, M2C_UNK, s32);    /* extern */
s32 func_003B9C48(s32, u16);                        /* extern */
M2C_UNK func_003BD338(s128 *, void *, f32);         /* extern */
M2C_UNK func_003BD3B0(s128 *, M2C_UNK *, s128 *);   /* extern */
f32 func_003BD470(void *, s128 *);                  /* extern */
f32 func_003C17B0(void *, s32, s32, void *);        /* extern */
s32 func_003C3A98(void *, s32, s128, void *);       /* extern */
M2C_UNK func_003E5730(s32, M2C_UNK);                /* extern */
M2C_UNK *func_003E5C70(s32, M2C_UNK);               /* extern */
s32 func_003E69A0(s32, s32);                        /* extern */
M2C_UNK func_003FC6F8(s32);                         /* extern */
M2C_UNK func_00402F70(s32);                         /* extern */
M2C_UNK func_00403118(M2C_UNK *);                   /* extern */
s32 func_00403808(s32);                             /* extern */
M2C_UNK func_0041A3B0(s32);                         /* extern */
M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
s128 *func_0041B8B0(s32, M2C_UNK **);               /* extern */
f32 func_00428C18(M2C_UNK *, M2C_UNK **);           /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
M2C_UNK func_00441F40(s128 *);                      /* extern */
M2C_UNK func_00441F70(s128 *, void *, s128 *);      /* extern */
s128 func_0044BD3C(f32, f32, f32, f32);             /* extern */
s128 func_0044BD80(s128, M2C_UNK, f32, s128 *, s32, s128 *, s32); /* extern */
f32 func_0044C39C(M2C_UNK);                         /* extern */
f32 func_0044C3A8(s128);                            /* extern */
f32 func_0044C3B8(M2C_UNK);                         /* extern */
M2C_UNK func_0044C3C8(M2C_UNK, f32);                /* extern */
M2C_UNK func_0044C3DC(M2C_UNK, M2C_UNK);            /* extern */
f32 func_004748AC(M2C_UNK, M2C_UNK);                /* extern */
s128 func_0047DACC(s128, f32);                      /* extern */
s32 *func_004DDED4(s32 **, s32 **);                 /* extern */
M2C_UNK func_00508FB8(void *, s32 *);               /* extern */
M2C_UNK func_00509010(void *, void *);              /* extern */
M2C_UNK func_005090EC(void *);                      /* extern */
M2C_UNK func_005094A4(void *, M2C_UNK *);           /* extern */
s32 *func_0050ED80();                               /* extern */
s32 func_0050F65C(void *, void *, s128 *);          /* extern */
M2C_UNK func_00514E60(M2C_UNK **, s128 *);          /* extern */
M2C_UNK func_00515024(M2C_UNK **, s128 *);          /* extern */
s32 func_00521648(void *, s128 *);                  /* extern */
s32 func_005222B4(void *, s128 *, M2C_UNK);         /* extern */
M2C_UNK func_00522398(void *, s32, s128 *, s32);    /* extern */
M2C_UNK func_00542B10(M2C_UNK **, s32, s32, s32);   /* extern */
M2C_UNK func_005736E4(s32, s128 *);                 /* extern */
M2C_UNK func_00588C9C(void *);                      /* extern */
M2C_UNK func_00593C60(M2C_UNK **, void *);          /* extern */
s32 func_005952B4(void *);                          /* extern */
s32 func_00595304(void *);                          /* extern */
M2C_UNK func_005D80F4(void *);                      /* extern */
M2C_UNK func_005D8108(s32 *, s32 *);                /* extern */
M2C_UNK func_005D8330(M2C_UNK *);                   /* extern */
M2C_UNK func_005D8384(M2C_UNK *, M2C_UNK);          /* extern */
s128 func_006123D8(void *);                         /* extern */
s32 lua_gettop(s32);                                /* extern */
M2C_UNK lua_pushnil(s32);                           /* extern */
f32 lua_tonumber(M2C_UNK);                          /* extern */
M2C_UNK *malloc(s32);                               /* extern */
M2C_UNK memcpy(s32, void *, s32);                   /* extern */
s32 sh_iterator();                                  /* extern */
s32 sh_next_class();                                /* extern */
s32 strcmp(M2C_UNK *, M2C_UNK **);                  /* extern */
extern s32 D_00635470;
extern f32 D_00635488;
extern s128 D_00649110;
extern s32 *D_00649434;
extern M2C_UNK D_006496F8;
extern M2C_UNK D_00693A28;
extern s32 D_00693A4C;
extern s32 D_00698E38;
extern M2C_UNK D_00698E48;
extern s32 D_00699D60;
extern M2C_UNK D_00699D70;
extern M2C_UNK D_006B2930;
extern M2C_UNK D_006B2950;
extern M2C_UNK D_006B6E30;
extern f32 D_006BDE80;
extern f32 D_006BDE84;
extern f32 D_006BDE88;
extern f32 D_006BDEE8;
extern f32 D_006BE1D4;
extern f32 D_006C1074;
extern f32 D_006C1078;
extern f32 D_006C1A64;
extern f32 D_006C1A68;
extern f32 D_006C1A70;
extern f32 D_006C3520;
extern M2C_UNK *D_006DFC40;
extern M2C_UNK *D_006DFC48;
extern M2C_UNK *D_006DFC50;
extern M2C_UNK *D_006DFC58;
extern f32 D_006E3F00;
extern M2C_UNK *D_006EC1F0;
extern M2C_UNK D_006ECB68;
extern M2C_UNK D_006ECB78;
extern M2C_UNK D_006ECB98;
extern M2C_UNK D_006ECBB8;
extern M2C_UNK D_006ECBC0;
extern M2C_UNK D_006ECBC8;
extern M2C_UNK D_006ECBD0;
extern M2C_UNK *D_006ECBE0;
extern M2C_UNK *D_006ECBE8;
extern M2C_UNK *D_006ECBF0;
extern f32 D_006ECBF8;
extern f32 D_006ECBFC;
extern f32 D_006ECC00;
extern f32 D_006ECC04;
extern f32 D_006ECC08;
extern M2C_UNK D_006EE7E8;
extern M2C_UNK D_006F9050;
extern M2C_UNK D_006F9070;
extern M2C_UNK D_006F9370;
extern M2C_UNK D_006F9390;
extern s128 D_00700BB0;
extern s128 D_00700BC0;
extern M2C_UNK D_00700BD0;
extern M2C_UNK D_00700BF0;
extern M2C_UNK D_00700C10;
extern M2C_UNK D_00700C30;
extern M2C_UNK D_00700C50;
extern M2C_UNK D_00700C70;
extern M2C_UNK D_00700C90;
extern M2C_UNK D_00700CB0;
extern M2C_UNK D_00700CC8;
extern f32 D_00700CD8;
extern f32 D_00700CDC;
extern f32 D_00700CE0;
extern M2C_UNK *D_00708170;
extern M2C_UNK *D_00708180;
extern M2C_UNK *D_00708190;
extern M2C_UNK D_00709FF0;
extern M2C_UNK D_0070A010;
extern M2C_UNK D_0070A018;
extern M2C_UNK D_0070A028;
extern M2C_UNK D_0070A038;
extern M2C_UNK D_0070A048;
extern M2C_UNK D_0070A060;
extern M2C_UNK D_0070A070;
extern M2C_UNK D_0070A080;
extern M2C_UNK D_0070A090;
extern f32 D_0070A09C;
extern f32 D_0070A0A0;
extern f32 D_0070A0A4;
extern f32 D_0070A0A8;
extern f32 D_0070A0AC;
extern M2C_UNK D_0070AB50;
extern s32 D_0070AB5C;
extern f32 D_0070AC5C;
extern s128 D_0070D400;
extern M2C_UNK D_0070D410;
extern s128 D_0070D420;
extern M2C_UNK D_0070D430;
extern f32 D_0070D438;
extern f32 D_00718C8C;
extern M2C_UNK D_0071C990;
extern M2C_UNK D_0071C9C8;
extern M2C_UNK D_0071CA50;
extern f32 D_0071CA70;
extern f32 D_0071CA74;
extern f32 D_0071CA78;
extern f32 D_0071E2D0;
extern f32 D_0071E2D4;
extern f32 D_00721764;
extern M2C_UNK D_0072C4C0;
extern s8 D_0072C6C8;
extern M2C_UNK D_0072C6E0;
extern s8 D_0072D3D8;
extern M2C_UNK *D_00744DB4;
extern M2C_UNK *D_00744DB8;
extern s32 D_00744DBC;
extern M2C_UNK D_007450B0;
extern M2C_UNK D_00772110;
extern M2C_UNK func_002DEEB4;
extern M2C_UNK func_002E2AA8;
extern M2C_UNK func_002E2CA4;
extern M2C_UNK func_005872A4;
/*
Decompilation failure in function func_003DFF38:
Found jr instruction at _chunk_538.s line 1188, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/

void func_0036C0E8(void *arg0) {
    s32 temp_s0;

    if (M2C_FIELD(arg0, s32 *, 0x14) != 0) {
        func_00402F70(M2C_FIELD(arg0, s32 *, 0x18));
        temp_s0 = M2C_FIELD(arg0, s32 *, 0x14);
        if (temp_s0 != 0) {
            func_001DDB60(temp_s0);
            func_0041A3B0(temp_s0);
        }
        M2C_FIELD(arg0, s32 *, 0x14) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x28) != 0) {
        func_00402F70(M2C_FIELD(arg0, s32 *, 0x18));
        if (M2C_FIELD(arg0, u8 *, 0x2C) == 0) {
            func_0036EDE8(M2C_FIELD(arg0, s32 *, 0x28));
            M2C_FIELD(arg0, s32 *, 0x28) = 0;
        }
    }
    func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 0x24)));
}
