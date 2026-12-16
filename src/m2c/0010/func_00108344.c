#include "common.h"
#include "m2c_macros.h"

s32 DIntr();                                        /* extern */
u32 func_001004A8(u32);                             /* extern */
u32 func_00100600(u32);                             /* extern */
s32 func_00100654(void *, void *, u32, s8 *);       /* extern */
M2C_UNK func_00101298();                            /* extern */
M2C_UNK func_00101574(u32);                         /* extern */
s32 func_00101AA8(u32);                             /* extern */
void *func_00101B94(u32, M2C_UNK *);                /* extern */
M2C_UNK func_001024CC(void *);                      /* extern */
M2C_UNK func_00102608(M2C_UNK *);                   /* extern */
M2C_UNK func_001029B4(s32, s32);                    /* extern */
M2C_UNK func_00102CAC(void *, M2C_UNK, s32, s32);   /* extern */
M2C_UNK func_00103004(void *);                      /* extern */
s32 func_00103444(s32, s32, s32, s32);              /* extern */
M2C_UNK func_00104170();                            /* extern */
f32 func_00105A18(void *, s32);                     /* extern */
s32 func_00105A28(s32, s32);                        /* extern */
M2C_UNK func_00105B30(s32 *, M2C_UNK);              /* extern */
M2C_UNK func_00105C24(f32 *, M2C_UNK, f32);         /* extern */
M2C_UNK func_001063EC(M2C_UNK, s128);               /* extern */
f32 func_00106E84();                                /* extern */
M2C_UNK func_0010732C(void *);                      /* extern */
s32 func_00107898(void *, s32);                     /* extern */
f32 func_001082C4();                                /* extern */
s128 func_00108830();                               /* extern */
M2C_UNK func_00108990(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_00108B18(s128 *, s128, s128, s128, s128, s128); /* extern */
M2C_UNK func_0010B334();                            /* extern */
M2C_UNK func_0010C624(s32);                         /* extern */
M2C_UNK func_0010C83C(void *);                      /* extern */
M2C_UNK func_0010C9B0(void *, void *);              /* extern */
M2C_UNK func_0010CCF0(s32);                         /* extern */
M2C_UNK func_0010CD14(void *, s8);                  /* extern */
M2C_UNK func_0010CD9C(void *);                      /* extern */
M2C_UNK func_0010CEF4(s32, M2C_UNK);                /* extern */
M2C_UNK func_0010CFFC();                            /* extern */
M2C_UNK func_0010D13C(s32, M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_0010D1AC(s32, M2C_UNK *);              /* extern */
M2C_UNK func_0010D8B8();                            /* extern */
M2C_UNK func_0010DA84(void *);                      /* extern */
M2C_UNK func_0010DB3C(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_0010DB50(M2C_UNK *);                   /* extern */
M2C_UNK func_0010DB5C();                            /* extern */
M2C_UNK func_0010DE0C(s32);                         /* extern */
M2C_UNK func_0010E734(void *);                      /* extern */
s32 func_0010ECFC(void *, s32);                     /* extern */
s128 func_0010FC30(M2C_UNK *, M2C_UNK *);           /* extern */
M2C_UNK func_0010FDB4(M2C_UNK *, s32);              /* extern */
M2C_UNK func_00110018();                            /* extern */
M2C_UNK func_00111B14(void ***, s32);               /* extern */
s32 func_00112CC4();                                /* extern */
M2C_UNK func_00115008(void *);                      /* extern */
M2C_UNK func_00159728(s32, s32);                    /* extern */
M2C_UNK func_0015993C();                            /* extern */
M2C_UNK func_00159AAC();                            /* extern */
M2C_UNK func_00159B68();                            /* extern */
M2C_UNK func_00159BEC();                            /* extern */
M2C_UNK func_0015B720(s32, void *);                 /* extern */
M2C_UNK func_0015B750();                            /* extern */
M2C_UNK func_0015B834();                            /* extern */
M2C_UNK func_0015B894();                            /* extern */
s32 func_0015C128(s32);                             /* extern */
s32 func_0015C1E8();                                /* extern */
M2C_UNK func_0015DC24(s32);                         /* extern */
M2C_UNK func_0015DC68(s32, void *);                 /* extern */
void *(***func_0015DCDC(s32, s32))(M2C_UNK);        /* extern */
s32 func_0015DCF4(s32);                             /* extern */
s32 func_001651E4(void *);                          /* extern */
s32 *func_0016533C(void *);                         /* extern */
void *func_001C55B4(s32, M2C_UNK);                  /* extern */
s32 func_001C561C();                                /* extern */
M2C_UNK func_001E4A64(s32, M2C_UNK, f32, f32, f32, f32, M2C_UNK); /* extern */
M2C_UNK func_001E4BC4(s32, M2C_UNK, f32, f32, f32, f32, M2C_UNK); /* extern */
M2C_UNK func_001E744C(s32, M2C_UNK);                /* extern */
M2C_UNK func_001E7464(s32, M2C_UNK);                /* extern */
M2C_UNK func_001E7484(s32, M2C_UNK);                /* extern */
M2C_UNK func_001E7490(s32, M2C_UNK);                /* extern */
M2C_UNK func_001E74AC(s32, f32);                    /* extern */
M2C_UNK func_001E7614(s32, M2C_UNK, M2C_UNK);       /* extern */
s32 func_001E8D68(M2C_UNK *, s32);                  /* extern */
M2C_UNK func_001F0268(s32);                         /* extern */
void *func_00207F78();                              /* extern */
M2C_UNK func_0020AE18(s32 *, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK func_0020AE70(void ***, M2C_UNK *, s32, M2C_UNK *); /* extern */
M2C_UNK func_0020AF68(void ***, M2C_UNK, M2C_UNK);  /* extern */
M2C_UNK func_0020B0E4(s32);                         /* extern */
M2C_UNK func_0020B114();                            /* extern */
M2C_UNK func_0020B2FC(M2C_UNK *, void **);          /* extern */
M2C_UNK func_0020B350(M2C_UNK *, M2C_UNK *, M2C_UNK *, s32); /* extern */
M2C_UNK func_0020B3B8(M2C_UNK *, M2C_UNK *);        /* extern */
s32 func_0020B470(M2C_UNK *);                       /* extern */
M2C_UNK func_0020B498(void ***, M2C_UNK *);         /* extern */
void func_0020B76C(s32, M2C_UNK *);              /* extern */
M2C_UNK func_0020B8F0(void ***);                    /* extern */
M2C_UNK func_0020BC18();                            /* extern */
M2C_UNK func_0020BC24();                            /* extern */
M2C_UNK func_0020BC3C(s32, M2C_UNK, f32);           /* extern */
void **func_00221644();                             /* extern */
s32 func_00221668(void **);                         /* extern */
M2C_UNK func_00234FEC(M2C_UNK, void *, s128 *);     /* extern */
M2C_UNK func_0023C41C(s32, s32, s32, M2C_UNK);      /* extern */
M2C_UNK func_0023C578(s32, s32, s32, s32);          /* extern */
M2C_UNK func_0023C860(s32, M2C_UNK, f32);           /* extern */
M2C_UNK func_0023C87C(s32, M2C_UNK, f32);           /* extern */
s32 func_0023CAA4(s32, M2C_UNK);                    /* extern */
f32 func_0023CAC8(s32, M2C_UNK);                    /* extern */
f32 func_0023CAD8(s32, M2C_UNK);                    /* extern */
M2C_UNK func_0023F930(s32);                         /* extern */
s32 func_00246F88(M2C_UNK *, s32);                  /* extern */
M2C_UNK func_002478EC(M2C_UNK *);                   /* extern */
M2C_UNK func_00247A9C(M2C_UNK *, s128, s128, s128); /* extern */
M2C_UNK func_00247D3C(M2C_UNK *, s128, s128, M2C_UNK, f32); /* extern */
M2C_UNK func_00247D84(M2C_UNK *, s128, s128, f32);  /* extern */
M2C_UNK func_002480B8(M2C_UNK *, s128, s128, s128, f32); /* extern */
M2C_UNK func_00253898();                            /* extern */
M2C_UNK func_00253904();                            /* extern */
M2C_UNK func_00253920();                            /* extern */
M2C_UNK func_00253B44();                            /* extern */
M2C_UNK func_00253B98(M2C_UNK);                     /* extern */
M2C_UNK func_00253BB0();                            /* extern */
M2C_UNK func_00254094(s32, f32);                    /* extern */
M2C_UNK func_002540E4(s32, s128, s128, M2C_UNK, M2C_UNK); /* extern */
s32 func_0025F0CC();                                /* extern */
s32 func_0025F14C(s32, void *);                     /* extern */
void *func_0025F250(s32, s32);                      /* extern */
M2C_UNK func_0025F5DC(void ***, s32);               /* extern */
M2C_UNK func_0026CC74(M2C_UNK);                     /* extern */
s32 func_002716BC();                                /* extern */
M2C_UNK func_00275344(void *, s32, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_002767F4(s32);                         /* extern */
s32 func_00276B68(s32, M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00277138(s32, s128 *, s128 *);         /* extern */
M2C_UNK func_002773D4(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK func_002782D0(s32);                         /* extern */
M2C_UNK func_00283F08();                            /* extern */
M2C_UNK func_0028552C(s32 *, M2C_UNK, void *, M2C_UNK, f32); /* extern */
s32 func_00288498(M2C_UNK, M2C_UNK, M2C_UNK);       /* extern */
void *func_00290F68(void *);                        /* extern */
M2C_UNK func_002ABCA0(s32, f32, f32);               /* extern */
s32 func_002B803C(s32);                             /* extern */
M2C_UNK func_002B81CC(s32, M2C_UNK);                /* extern */
M2C_UNK func_002B8354(s32, f32, f32);               /* extern */
void **func_0032161C();                             /* extern */
s32 func_003216BC();                                /* extern */
s32 func_0032D214();                                /* extern */
M2C_UNK func_00359E74(s128 *, M2C_UNK);             /* extern */
M2C_UNK func_0035AB88(M2C_UNK *, M2C_UNK *);        /* extern */
s32 func_0035E404(s32);                             /* extern */
M2C_UNK func_0035E4AC(s32);                         /* extern */
M2C_UNK func_0035E678(s32, f32);                    /* extern */
M2C_UNK func_00362688(s32, s128, M2C_UNK, M2C_UNK, f32); /* extern */
M2C_UNK func_00364890(void *, s128, s128);          /* extern */
M2C_UNK func_00367C60(s32, f32);                    /* extern */
f32 func_0036DA14(f32);                             /* extern */
f32 func_0036DBF4(f32);                             /* extern */
f32 func_0036DEC8(f32);                             /* extern */
s32 func_0036EDAC(s32, M2C_UNK *, M2C_UNK *);       /* extern */
s32 func_003704E8(s32);                             /* extern */
s32 func_0037052C(s32);                             /* extern */
M2C_UNK func_003714A0(s128 *, s32, s128 *);         /* extern */
M2C_UNK func_0038BF50(void ***);                    /* extern */
M2C_UNK func_0038BF68(void ***, s32, M2C_UNK);      /* extern */
s32 func_0038FCC4(void ***, s32, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_003AFC08(M2C_UNK *);                   /* extern */
s32 func_003AFE58(s32, M2C_UNK, M2C_UNK);           /* extern */
M2C_UNK func_003B76D0(s32, s32);                    /* extern */
s32 func_003B7740(s32, M2C_UNK);                    /* extern */
M2C_UNK func_003B7798(s32, s32);                    /* extern */
s32 func_003B7A00(s32, M2C_UNK *);                  /* extern */
M2C_UNK func_003B7DF0(s32);                         /* extern */
M2C_UNK func_003BE100(void *, s32, s32);            /* extern */
M2C_UNK func_0041A3B0(void ***);                    /* extern */
void ***func_0041B800(M2C_UNK);                     /* extern */
void ***func_0041B8B0(s32);                         /* extern */
M2C_UNK func_00428C70(s32, s32);                    /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
M2C_UNK func_00440258();                            /* extern */
M2C_UNK func_00441F40(s128 *, s128, s128);          /* extern */
M2C_UNK func_00441F70(s128 *, void *, s32);         /* extern */
s128 func_0044BD3C(f32, f32, f32, f32);             /* extern */
s128 func_0044BD80(M2C_UNK, M2C_UNK, M2C_UNK32, s128 *, s32); /* extern */
s32 func_0044BDD8(s128, s128);                      /* extern */
M2C_UNK func_0044BE94(s32 *);                       /* extern */
M2C_UNK func_0044C3C8(M2C_UNK, f32);                /* extern */
M2C_UNK func_0044D2AC(void ***);                    /* extern */
M2C_UNK func_0044E2D8(M2C_UNK **, void *, void *);  /* extern */
M2C_UNK *func_0044E420(M2C_UNK);                    /* extern */
M2C_UNK func_00452AB8(void ***);                    /* extern */
M2C_UNK func_00452B40(void ***, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_00457E30(void ***, s32, s32, M2C_UNK); /* extern */
M2C_UNK func_0046CA74(void ***, s32);               /* extern */
M2C_UNK func_0048EBD0(void ***);                    /* extern */
M2C_UNK func_0048F4F8(void ***, void ***);          /* extern */
M2C_UNK memcpy(void *, void *, u32);                /* extern */
M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK, s32, u16, u8); /* extern */
M2C_UNK strcat(M2C_UNK *, void *);                  /* extern */
s32 strcmp(u32, void *);                            /* extern */
void func_00107948(void *arg0, s32 arg1, void *arg2); /* static */
void func_0010AD6C(void *arg0, s32 arg1);           /* static */
void func_0010FE38();                               /* static */
extern s32 D_0062EB90;
extern s32 D_0062EB94;
extern s32 D_0062EB98;
extern s32 D_0062EB9C;
extern s32 D_0062EBA0;
extern M2C_UNK D_0062FEE0;
extern f32 D_00630240;
extern f32 D_00630250;
extern f32 D_00630254;
extern f32 D_00630258;
extern u8 D_00630274;
extern M2C_UNK **D_00630278;
extern s8 D_006305E0;
extern M2C_UNK D_00631868;
extern s32 D_006318A8;
extern s32 D_00635470;
extern f32 D_00635488;
extern u8 D_006354E0;
extern u8 D_006354EA;
extern s32 D_00635544;
extern s128 D_00649110;
extern s32 D_0064942C;
extern s32 D_0064943C;
extern M2C_UNK D_006496F8;
extern f32 D_00649918;
extern s32 D_006981A8;
extern M2C_UNK D_006A2E50;
extern s64 D_006A2F28;
extern s32 D_006A3318;
extern s32 D_006A331C;
extern void ***D_006A3320;
extern void *D_006A33A8;
extern void *D_006A3400;
extern M2C_UNK D_006A3450;
extern void *D_006A3468;
extern M2C_UNK D_006A3510;
extern M2C_UNK D_006A3530;
extern M2C_UNK D_006A3550;
extern M2C_UNK D_006A3638;
extern M2C_UNK D_006A3A88;
extern M2C_UNK D_006A3B50;
extern M2C_UNK D_006A3B68;
extern void *D_006A3C48;
extern void *D_006A3CF0;
extern void *D_006A43B8;
extern void *D_006A56A8;
extern void *D_006A59F8;
extern void **D_006B8130;
extern s128 D_006B9850;
extern f32 D_006B9860;
extern f32 D_006B98E8;
extern f32 D_006B98EC;
extern f32 D_006B9918;
extern f32 D_006B9928;
extern M2C_UNK D_006B9940;
extern M2C_UNK D_006B9950;
extern f32 D_006B99FC;
extern M2C_UNK D_006B9A00;
extern M2C_UNK D_006B9A08;
extern M2C_UNK D_006B9A18;
extern M2C_UNK D_006B9A38;
extern f32 D_006B9A48;
extern f32 D_006B9A5C;
extern f32 D_006B9A60;
extern f32 D_006B9A64;
extern f32 D_006B9A70;
extern f32 D_006B9A74;
extern f32 D_006B9A80;
extern M2C_UNK D_006B9A90;
extern M2C_UNK D_006B9AA0;
extern M2C_UNK D_006B9AB8;
extern M2C_UNK D_006B9AC8;
extern M2C_UNK D_006B9B00;
extern M2C_UNK D_006B9B20;
extern M2C_UNK D_006B9B60;
extern f32 D_006B9BD8;
extern f32 D_006B9BDC;
extern s128 D_006B9BF0;
extern M2C_UNK D_006B9C00;
extern M2C_UNK D_006B9C10;
extern M2C_UNK D_006B9C60;
extern M2C_UNK D_006B9C80;
extern M2C_UNK D_006B9CA0;
extern M2C_UNK D_006B9CC0;
extern f32 D_006B9CFC;
extern f32 D_006B9D00;
extern f32 D_006B9D04;
extern f32 D_006B9D08;
extern M2C_UNK D_006B9F98;
extern f32 D_006B9F9C;
extern f32 D_006B9FA8;
extern f32 D_006BA3E8;
extern M2C_UNK D_006BA420;
extern M2C_UNK D_006BA480;
extern M2C_UNK D_006BA4A8;
extern M2C_UNK D_006BA4B0;
extern M2C_UNK D_006BA500;
extern M2C_UNK D_006BA508;
extern M2C_UNK D_006BA510;
extern M2C_UNK D_006BA5B8;
extern M2C_UNK D_006BA5C0;
extern M2C_UNK D_006BCBB0;
extern f32 D_006BCBD0;
extern f32 D_006BCBD4;
extern f32 D_006BCBD8;
extern M2C_UNK D_006C1AD0;
extern M2C_UNK D_006C2F30;
extern M2C_UNK D_006C2F50;
extern M2C_UNK D_006C2F60;
extern M2C_UNK D_006C3FB0;
extern M2C_UNK D_006C3FD0;
extern M2C_UNK D_006C3FE0;
extern f32 D_006C3FF4;
extern f32 D_006C3FF8;
extern M2C_UNK D_006C4068;
extern f32 D_006C4070;
extern f32 D_0070C5B8;
extern s8 D_0072C6C8;
extern M2C_UNK D_0072C6E0;
extern s32 D_0072D844;
extern s32 D_0072D848;
extern M2C_UNK D_0072D858;
extern s8 D_0072DBE8;
extern s128 D_0072DBF0;
extern M2C_UNK D_0072DCD8;
extern s8 D_0072DCF8;
extern M2C_UNK D_0072DD00;
/*
Decompilation failure in function func_0010321C:
Found jr instruction at _chunk_471.s line 1183, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_0010DCD8:
Found jr instruction at _chunk_471.s line 4283, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/

s32 func_00108344(void) {
    s32 var_v0;

    var_v0 = 1;
    if (func_001082C4() != D_0070C5B8) {
        var_v0 = 0;
    }
    return var_v0;
}
