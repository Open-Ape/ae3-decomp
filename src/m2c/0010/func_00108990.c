#include "common.h"
#include "m2c_macros.h"

/* Warning: missing "jr $ra" in last block of func_00100388 (initial). */
s32 DIntr();                                        /* extern */
u32 _Z31MemoryManager_allocate_dlmallocj(M2C_UNK);  /* extern */
M2C_UNK _ZN11ClutBlender10initializeEPKcb(void *, s32, M2C_UNK); /* extern */
u32 func_001004A8(s8 *);                            /* extern */
s32 func_00100518(s8);                              /* extern */
s32 func_001005A4(s8 *, s32);                       /* extern */
s32 func_00100654(void *, void *, s8 *, s32);       /* extern */
s32 func_00100F7C();                                /* extern */
M2C_UNK func_00101298();                            /* extern */
M2C_UNK func_00101574(u32);                         /* extern */
M2C_UNK *func_00102018(u32);                        /* extern */
M2C_UNK func_00102608(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_001029B4(s32, s32);                    /* extern */
M2C_UNK func_00103004(void *);                      /* extern */
s32 func_00103444(s32, s32, s32, s32);              /* extern */
M2C_UNK func_00104170();                            /* extern */
M2C_UNK func_00104434(s32, s32);                    /* extern */
f32 func_00105A18(s32, s32);                        /* extern */
M2C_UNK func_00105C74(s32, s32, s32);               /* extern */
M2C_UNK func_0010611C(void *, s32, s128, s128, s128); /* extern */
M2C_UNK func_001072A4(void *, s32);                 /* extern */
M2C_UNK func_0010732C(void *);                      /* extern */
M2C_UNK func_00107440(void *);                      /* extern */
M2C_UNK func_0010771C(M2C_UNK *, void *, s32);      /* extern */
M2C_UNK func_00107948(void *);                      /* extern */
void *func_00108280();                              /* extern */
M2C_UNK func_0010AD6C(void *, M2C_UNK);             /* extern */
s32 func_0010BF1C(M2C_UNK *, s32, s128 *);          /* extern */
s32 func_0010C134(M2C_UNK *, s32, s128 *);          /* extern */
M2C_UNK func_0010C97C(s32);                         /* extern */
M2C_UNK func_0010CD14(void *, s8);                  /* extern */
M2C_UNK func_0010CEF4(void *, M2C_UNK);             /* extern */
M2C_UNK func_0010D13C(void *, M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_0010D1AC(void *, M2C_UNK *);           /* extern */
M2C_UNK func_0010DA84(void *);                      /* extern */
M2C_UNK func_0010DB3C(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_0010DB50(M2C_UNK *);                   /* extern */
M2C_UNK func_0010DE0C(s32);                         /* extern */
M2C_UNK func_0010F89C(M2C_UNK);                     /* extern */
M2C_UNK func_0010F8AC(M2C_UNK);                     /* extern */
M2C_UNK func_0010F8BC(s32);                         /* extern */
M2C_UNK func_0010FEDC();                            /* extern */
M2C_UNK func_00111B14(void ***, s32);               /* extern */
M2C_UNK func_00159728(s32, s32);                    /* extern */
M2C_UNK func_0015993C();                            /* extern */
M2C_UNK func_00159AAC();                            /* extern */
M2C_UNK func_00159B68();                            /* extern */
M2C_UNK func_00159BEC();                            /* extern */
M2C_UNK func_0015B720(s32, void *);                 /* extern */
M2C_UNK func_0015B750();                            /* extern */
M2C_UNK func_0015B834();                            /* extern */
M2C_UNK func_0015B894();                            /* extern */
M2C_UNK func_00168838(f32, f32);                    /* extern */
M2C_UNK func_00168AD8(f32, f32);                    /* extern */
void **func_00180F28(M2C_UNK *, s32, M2C_UNK *, s128); /* extern */
void *func_00207F78();                              /* extern */
M2C_UNK func_0020AD90(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_0020AE18(s32 *, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK func_0020AE70(void ***, M2C_UNK *, s32, M2C_UNK *); /* extern */
M2C_UNK func_0020AF68(void ***, M2C_UNK, M2C_UNK);  /* extern */
M2C_UNK func_0020B0E4(s32);                         /* extern */
void *func_0020B130(M2C_UNK *);                     /* extern */
M2C_UNK func_0020B2FC(s32, void **);                /* extern */
s32 func_0020B470(s32);                             /* extern */
M2C_UNK func_0020BC18();                            /* extern */
M2C_UNK func_0020BC24();                            /* extern */
M2C_UNK func_0020BC3C(s32, M2C_UNK, f32);           /* extern */
M2C_UNK func_0020BD78(M2C_UNK *, M2C_UNK, f32);     /* extern */
void **func_00221644();                             /* extern */
s32 func_00221668(void **);                         /* extern */
M2C_UNK func_00234FEC(M2C_UNK, void *, s128 *);     /* extern */
s32 func_0023F4A0();                                /* extern */
M2C_UNK func_0023F6C4(s32, M2C_UNK *, s32);         /* extern */
M2C_UNK func_0023F930(s32);                         /* extern */
s32 func_002410F8();                                /* extern */
M2C_UNK func_00241200(s32, M2C_UNK *, s32);         /* extern */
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
s32 func_002564AC(s32, M2C_UNK *, s128 *);          /* extern */
s32 func_0025F0CC();                                /* extern */
s32 func_0025F14C(s32, void *);                     /* extern */
M2C_UNK func_0025F5DC(void ***, s32);               /* extern */
s32 func_00268AA4(s32);                             /* extern */
M2C_UNK func_0026CC74(M2C_UNK);                     /* extern */
s32 func_002716BC();                                /* extern */
void *func_0027240C(s32, M2C_UNK *);                /* extern */
M2C_UNK func_002767F4(s32);                         /* extern */
s32 func_00276B68(s32, M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_002773D4(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK func_002782D0(s32);                         /* extern */
s32 func_0027F8CC(s32, M2C_UNK *, void *, M2C_UNK); /* extern */
s32 func_00281870();                                /* extern */
s32 func_0028197C(s32, M2C_UNK *);                  /* extern */
M2C_UNK func_00283F08();                            /* extern */
M2C_UNK func_00285494(M2C_UNK *, s128, s32, M2C_UNK); /* extern */
void func_0028552C(void *, s128, void *, u8, f32); /* extern */
void func_002855C4(void *, s128, s128, void *, u8);  /* extern */
M2C_UNK func_0028565C(M2C_UNK *, s128, s128, s32, f32); /* extern */
M2C_UNK func_0028572C(s32, s128, void *, s128);     /* extern */
M2C_UNK func_00285774(s32, s128, s32, s32, f32);    /* extern */
M2C_UNK func_002857AC(s32, s128, s128, s32, f32);   /* extern */
s32 func_00288498(M2C_UNK, M2C_UNK, M2C_UNK);       /* extern */
void *func_00290F68(void *);                        /* extern */
M2C_UNK func_002ABCA0(s32, M2C_UNK, f32);           /* extern */
s32 func_002B803C(s32);                             /* extern */
M2C_UNK func_002B81CC(s32, M2C_UNK);                /* extern */
M2C_UNK func_002B8354(s32, M2C_UNK, f32);           /* extern */
s32 func_003216BC();                                /* extern */
void *func_0032D214();                              /* extern */
M2C_UNK func_0035AB88(M2C_UNK *, M2C_UNK *);        /* extern */
s32 func_0035E4E4(s32, M2C_UNK);                    /* extern */
M2C_UNK func_00364890(void *, s128, s128);          /* extern */
f32 func_0036DA14(f32);                             /* extern */
f32 func_0036DBF4(f32);                             /* extern */
f32 func_0036DEC8(f32);                             /* extern */
s32 func_0036F508(M2C_UNK *, M2C_UNK, s32);         /* extern */
M2C_UNK func_003714A0(s128 *, s32, s128 *);         /* extern */
M2C_UNK func_0038BF50(void ***);                    /* extern */
M2C_UNK func_0038BF68(void ***, s32, M2C_UNK);      /* extern */
s32 func_0038FCC4(void ***, s32, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_003AFC08(M2C_UNK *);                   /* extern */
s32 func_003AFE58(s32, M2C_UNK, M2C_UNK);           /* extern */
M2C_UNK func_003B2AE0(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_003B76D0(s32, s32);                    /* extern */
s32 func_003B7740(s32, M2C_UNK);                    /* extern */
M2C_UNK func_003B7798(s32, s32);                    /* extern */
s32 func_003B7A00(s32, M2C_UNK *);                  /* extern */
M2C_UNK func_003B7DF0(s32);                         /* extern */
M2C_UNK func_003BE100(void *, s32, s32);            /* extern */
M2C_UNK func_0041A3B0(void ***);                    /* extern */
void ***func_0041B800(M2C_UNK);                     /* extern */
M2C_UNK func_00429358(s32, M2C_UNK *, s32);         /* extern */
s32 func_0042D528(M2C_UNK *, M2C_UNK *);            /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
M2C_UNK func_00441F40(s128 *, s128, s128);          /* extern */
M2C_UNK func_00441F70(s128 *, void *, M2C_UNK *);   /* extern */
M2C_UNK func_00442150(void ***);                    /* extern */
M2C_UNK func_00442374(void ***);                    /* extern */
M2C_UNK func_0044BD3C(f32, f32, f32, f32);          /* extern */
s128 func_0044BD80(M2C_UNK, M2C_UNK, M2C_UNK32, s128 *, s32); /* extern */
s32 func_0044BDD8(s128, s128);                      /* extern */
M2C_UNK func_0044BE94(M2C_UNK *);                   /* extern */
M2C_UNK func_0044D2AC(void ***);                    /* extern */
M2C_UNK memcpy(M2C_UNK *, M2C_UNK *, u32);          /* extern */
M2C_UNK memset(M2C_UNK *, M2C_UNK, u32, s32, u16, u8); /* extern */
M2C_UNK sprintf(M2C_UNK *, M2C_UNK *, s32, M2C_UNK *); /* extern */
M2C_UNK strcat(M2C_UNK *, void *);                  /* extern */
s32 strcmp(s32, void *);                            /* extern */
void func_001024CC(M2C_UNK *arg0);                  /* static */
f32 func_00106E84(s128 arg0, s128 arg1);            /* static */
s32 func_0010C028(M2C_UNK *arg0, s32 arg1, s128 *arg2); /* static */
s32 func_0010C240(M2C_UNK *arg0, s32 arg1, s128 *arg2); /* static */
f32 func_0010C3DC(s32 fparg0, s32 fparg1, s128 *, s32, s128 *, s32); /* static */
extern s32 D_0062EB90;
extern s32 D_0062EB94;
extern s32 D_0062EB98;
extern s32 D_0062EB9C;
extern s32 D_0062EBA0;
extern s32 D_0062F020;
extern s32 D_0062F024;
extern u8 D_0062F028;
extern M2C_UNK D_0062FBA0;
extern M2C_UNK D_0062FEE0;
extern s32 D_00630244;
extern f32 D_00630250;
extern f32 D_00630254;
extern f32 D_00630258;
extern M2C_UNK **D_00630278;
extern f32 D_00635488;
extern s32 D_00635544;
extern s128 D_00649110;
extern s32 D_0064942C;
extern f32 D_00649918;
extern s32 D_00649D60;
extern M2C_UNK D_00698E48;
extern void *D_006A1300;
extern M2C_UNK D_006A2E50;
extern void *D_006A2ED0;
extern s64 D_006A2F28;
extern s32 D_006A3318;
extern s32 D_006A331C;
extern void ***D_006A3320;
extern void *D_006A33A8;
extern void *D_006A3400;
extern M2C_UNK D_006A3450;
extern void *D_006A3468;
extern M2C_UNK D_006B8008;
extern M2C_UNK D_006B8028;
extern M2C_UNK D_006B8048;
extern M2C_UNK32 D_006B8110;
extern void **D_006B8130;
extern M2C_UNK D_006B8148;
extern M2C_UNK D_006B8160;
extern M2C_UNK D_006B82C0;
extern M2C_UNK D_006B82E0;
extern s128 D_006B9850;
extern f32 D_006B9860;
extern f32 D_006B98E8;
extern f32 D_006B98EC;
extern s128 D_006B9900;
extern f32 D_006B9918;
extern f32 D_006B9924;
extern f32 D_006B992C;
extern f32 D_006B9930;
extern M2C_UNK D_006B9938;
extern M2C_UNK D_006B9940;
extern M2C_UNK D_006B9950;
extern f32 D_006B99C0;
extern f32 D_006B99C4;
extern f32 D_006B99C8;
extern s128 D_006B99D0;
extern f32 D_006B99FC;
extern M2C_UNK D_006B9A00;
extern M2C_UNK D_006B9A08;
extern M2C_UNK D_006B9A18;
extern M2C_UNK D_006B9A38;
extern f32 D_006B9A48;
extern f32 D_006B9A4C;
extern f32 D_006B9A50;
extern f32 D_006B9A54;
extern f32 D_006B9A58;
extern f32 D_006B9A68;
extern f32 D_006B9A70;
extern f32 D_006B9A74;
extern f32 D_006B9A7C;
extern f32 D_006B9A84;
extern M2C_UNK D_006B9A90;
extern M2C_UNK D_006B9AA0;
extern M2C_UNK D_006B9AB8;
extern M2C_UNK D_006B9AC8;
extern f32 D_006B9AD4;
extern f32 D_006B9AD8;
extern M2C_UNK D_006B9BA0;
extern f32 D_006B9BE0;
extern s128 D_006B9BF0;
extern M2C_UNK D_006B9C00;
extern M2C_UNK D_006B9C10;
extern M2C_UNK D_006B9C28;
extern M2C_UNK D_006B9C38;
extern M2C_UNK D_006B9C40;
extern M2C_UNK D_006B9C48;
extern f32 D_006B9C50;
extern M2C_UNK D_006B9C60;
extern M2C_UNK D_006B9C80;
extern M2C_UNK D_006B9CA0;
extern M2C_UNK D_006B9CC0;
extern f32 D_006B9CFC;
extern f32 D_006B9D00;
extern f32 D_006B9D04;
extern f32 D_006B9D08;
extern f32 D_0070C5B8;
extern s8 D_0072C6C8;
extern M2C_UNK D_0072C6E0;
extern s32 D_0072D840;
extern s32 D_0072D844;
extern s32 D_0072D848;
extern s32 D_0072D850;
extern u32 D_0072D854;
extern M2C_UNK D_0072D858;
extern s8 D_0072DBDC;
extern u8 D_0072DBE0;
extern s8 D_0072DCC0;
extern M2C_UNK D_60000;

void func_00108990(M2C_UNK *arg0, f32 fparg0) {
    u8 sp[0x20];
    func_0035AB88(sp, arg0);
    func_0020BD78(sp, 0, fparg0);
}
