#include "common.h"
#include "m2c_macros.h"

s32 DIntr();                                        /* extern */
M2C_UNK Sg2ExStAdpcmOpenFake(s32);                  /* extern */
s32 fptodp(s32, s32);                               /* extern */
M2C_UNK func_00168838(f32, f32);                    /* extern */
M2C_UNK func_00168888(f32, f32);                    /* extern */
M2C_UNK func_00168968(f32, f32, f32);               /* extern */
M2C_UNK func_00168A3C();                            /* extern */
s32 func_001E1A58(void *);                          /* extern */
M2C_UNK func_001E1AA8(s128 *, void *, f32);         /* extern */
M2C_UNK func_001E3F70(s32);                         /* extern */
M2C_UNK func_001E4A64(s32, M2C_UNK, f32, f32, f32, f32, M2C_UNK); /* extern */
M2C_UNK func_001E4BC4(s32, M2C_UNK, f32, f32, f32, f32, M2C_UNK); /* extern */
M2C_UNK func_001E744C(s32, M2C_UNK);                /* extern */
M2C_UNK func_001E7484(s32, M2C_UNK);                /* extern */
M2C_UNK func_001E7490(s32, M2C_UNK);                /* extern */
M2C_UNK func_001E7510(s32, M2C_UNK);                /* extern */
M2C_UNK func_001E7708(s32, s128);                   /* extern */
M2C_UNK func_001E8728(void *, s128 *, void *, M2C_UNK); /* extern */
M2C_UNK func_001E8884(void *, void *);              /* extern */
s32 func_001E8BE8(void *, s128 *, s128 *);          /* extern */
M2C_UNK func_001F0268(s32);                         /* extern */
M2C_UNK func_00202DE8(M2C_UNK, f32);                /* extern */
M2C_UNK func_0020B2FC(M2C_UNK **, M2C_UNK);         /* extern */
M2C_UNK func_0020C0F8(f32, f32, f32, M2C_UNK);      /* extern */
s32 func_002216C0(s32);                             /* extern */
M2C_UNK func_0023C3D8(s32, s128 *);                 /* extern */
M2C_UNK func_0023C898(s32, s32);                    /* extern */
s32 func_0023F4A0();                                /* extern */
M2C_UNK func_0023F684(s32, s128 *);                 /* extern */
s32 func_002410F8();                                /* extern */
M2C_UNK func_002411E4(s32, s128 *);                 /* extern */
M2C_UNK func_002478EC(M2C_UNK *);                   /* extern */
M2C_UNK func_00247A9C(M2C_UNK *, s128, M2C_UNK, s128); /* extern */
s32 func_00252C18(s32);                             /* extern */
s32 func_00252C70(s32, M2C_UNK *, s32, M2C_UNK);    /* extern */
M2C_UNK func_00252CA4(s32, s32, s32);               /* extern */
M2C_UNK func_00252CBC(s32, s32, s32);               /* extern */
void *func_00252CD8(s32, s32, s32);                   /* extern */
M2C_UNK func_00252CF0(s32, M2C_UNK);                /* extern */
void *func_00252D10(s32, s32);                      /* extern */
M2C_UNK func_00252D28(s32, s32, s32, M2C_UNK);      /* extern */
s32 func_00252E1C();                                /* extern */
s32 func_00253074();                                /* extern */
M2C_UNK func_00253324(s32, s128 *, s32);            /* extern */
M2C_UNK func_00253FBC(s32, M2C_UNK, s32);           /* extern */
M2C_UNK func_00254094(s32, f32);                    /* extern */
M2C_UNK func_002540E4(s32, s128, s128, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00254560(s32, M2C_UNK);                /* extern */
void *func_00256F00(s32);                           /* extern */
s32 func_0025B1E0(void **, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK func_0025B208(void **, M2C_UNK, s32);       /* extern */
M2C_UNK func_0025B2AC(void **);                     /* extern */
M2C_UNK func_0025B320(void **);                     /* extern */
s32 func_0025F0CC();                                /* extern */
s32 func_0025F14C(s32, M2C_UNK **);                 /* extern */
M2C_UNK func_0025F1A4(s32, s128 *, s32);            /* extern */
s32 func_00263384();                                /* extern */
s32 func_00263480(s32, s32, s32);                   /* extern */
M2C_UNK func_002678C4(void *);                      /* extern */
M2C_UNK func_00267E74(void *);                      /* extern */
M2C_UNK func_00269838(s32, s32);                    /* extern */
M2C_UNK func_0026AEEC(void *, M2C_UNK, f32);        /* extern */
s32 func_0026B74C();                                /* extern */
s32 func_0026DDF4(void *, M2C_UNK *);               /* extern */
M2C_UNK func_0026E24C(M2C_UNK **, s32);             /* extern */
M2C_UNK func_0026E704(M2C_UNK *, s32);              /* extern */
M2C_UNK func_0026E7D8(M2C_UNK *);                   /* extern */
s32 func_0026E8D4(M2C_UNK *, M2C_UNK);              /* extern */
s32 func_002716BC();                                /* extern */
f32 func_00275FF8(s32);                             /* extern */
s32 func_00276380(s32, void *, M2C_UNK, s128, s128); /* extern */
M2C_UNK func_002764E4(s32);                         /* extern */
M2C_UNK func_0027CE10(s32);                         /* extern */
M2C_UNK func_0027EF34();                            /* extern */
void *func_0027F8CC(s32, s128 *, s128 *, M2C_UNK);  /* extern */
s32 func_00281870();                                /* extern */
s32 func_002818B8(s32, s128 *);                     /* extern */
s32 func_0028A31C();                                /* extern */
M2C_UNK func_0028A3D0(s32, M2C_UNK *, s32, M2C_UNK); /* extern */
M2C_UNK func_0028A820(s32, M2C_UNK *, s32);         /* extern */
M2C_UNK func_0028FA34(s32, s128 *, f32, f32);       /* extern */
M2C_UNK func_0029023C(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 func_00292F1C(s32, s32, s32, M2C_UNK);          /* extern */
M2C_UNK func_002937C4(void *);                      /* extern */
M2C_UNK func_00295658(void *, M2C_UNK, s32);        /* extern */
M2C_UNK func_00295870(void *);                      /* extern */
M2C_UNK func_00295A58(void *);                      /* extern */
M2C_UNK func_002A7CF0(void *);                      /* extern */
M2C_UNK func_002A81D4(s32, M2C_UNK);                /* extern */
M2C_UNK func_002A88C0(s32, M2C_UNK *, u8);          /* extern */
M2C_UNK func_002A8930(void *, M2C_UNK);             /* extern */
M2C_UNK func_002A8988(s32, f32, f32, f32);          /* extern */
M2C_UNK func_002A89E8(void *, M2C_UNK);             /* extern */
s32 func_002A8F60(s32, s128 *);                     /* extern */
void *func_002A8FFC(void *, M2C_UNK *);             /* extern */
void *func_002A91D8(void *, M2C_UNK *);             /* extern */
f32 func_002ABCB4(s32);                             /* extern */
f32 func_002EB8F0(void *);                          /* extern */
M2C_UNK func_002EB964(void *);                      /* extern */
M2C_UNK func_002EBF94(void *, M2C_UNK *);           /* extern */
M2C_UNK func_002EC028(void *, void *);              /* extern */
M2C_UNK func_002EC0C0(void *);                      /* extern */
M2C_UNK func_002EC93C(void *, M2C_UNK);             /* extern */
M2C_UNK func_002ECB58(M2C_UNK *, void *, M2C_UNK);  /* extern */
M2C_UNK func_002ED174(void *, M2C_UNK);             /* extern */
M2C_UNK func_002ED3DC(void *, M2C_UNK, void **);    /* extern */
M2C_UNK func_002ED498(void *, M2C_UNK);             /* extern */
M2C_UNK func_002ED4DC(void *, s32, s32);            /* extern */
s32 func_002F80D0(void *);                          /* extern */
M2C_UNK func_00312CB8();                            /* extern */
M2C_UNK func_0031BDB0(void *);                      /* extern */
M2C_UNK func_00330AE8(void *, M2C_UNK);             /* extern */
M2C_UNK func_0033BC38(s32, M2C_UNK, s128 *, M2C_UNK); /* extern */
s32 func_0033E3F8(void *);                          /* extern */
s32 func_0033E930(void *, M2C_UNK, f32, f32);       /* extern */
s32 func_0033FDC4(void *, s128, M2C_UNK);           /* extern */
M2C_UNK func_0033FE28(void *, M2C_UNK);             /* extern */
M2C_UNK func_003404D4(void *);                      /* extern */
M2C_UNK func_0034054C(void *);                      /* extern */
M2C_UNK func_00340744(void *);                      /* extern */
M2C_UNK func_00340CEC(void *);                      /* extern */
M2C_UNK func_0034147C(void *);                      /* extern */
M2C_UNK func_0034163C(void *);                      /* extern */
s32 func_00343800(void *);                          /* extern */
M2C_UNK func_003451A0(void *, s128);                /* extern */
f32 func_0034522C();                                /* extern */
M2C_UNK func_0034526C(void *);                      /* extern */
M2C_UNK func_0034528C(void *, f32);                 /* extern */
M2C_UNK func_00345520(void *, f32);                 /* extern */
s128 func_0034628C(void *);                         /* extern */
M2C_UNK func_00346548(void *, M2C_UNK, M2C_UNK);    /* extern */
s32 func_003467DC(s32);                             /* extern */
M2C_UNK func_00349B50(s32, s32);                    /* extern */
void *func_00349E7C(void *);                        /* extern */
s32 func_0034AB70();                                /* extern */
s32 func_0034AC24(void);                                /* extern */
M2C_UNK func_0034AC38();                            /* extern */
M2C_UNK func_0034AC78(void *, M2C_UNK);             /* extern */
s32 func_0034B504(f32);                             /* extern */
M2C_UNK func_0034DD10();                            /* extern */
f32 func_003502D8(f32, f32);                        /* extern */
s32 func_00350970();                                /* extern */
s32 func_00350988();                                /* extern */
M2C_UNK func_003510C4(M2C_UNK);                     /* extern */
s32 func_00351130();                                /* extern */
M2C_UNK func_00351218(void *);                      /* extern */
M2C_UNK func_003559C8(s128, M2C_UNK *);             /* extern */
s128 func_0035A17C(u8 *);                           /* extern */
M2C_UNK func_0035AB88(s128 *, M2C_UNK *);           /* extern */
M2C_UNK func_0035C378(void *, M2C_UNK);             /* extern */
M2C_UNK func_0035FE34(M2C_UNK **);                  /* extern */
M2C_UNK func_003607CC(M2C_UNK **, s32);             /* extern */
M2C_UNK func_00361AD4(M2C_UNK **);                  /* extern */
M2C_UNK func_00362178(void *);                      /* extern */
M2C_UNK func_00363AD8(s128);                        /* extern */
s32 func_003647AC();                                /* extern */
void *func_0036D6F4(s32, void *, s128, s128);       /* extern */
M2C_UNK func_0036D7C8(s32, void *);                 /* extern */
M2C_UNK func_0036D7FC(s32);                         /* extern */
M2C_UNK func_0036D844(s32, M2C_UNK **);             /* extern */
f32 func_0036DA14(f32);                             /* extern */
f32 func_0036DBF4(f32);                             /* extern */
M2C_UNK func_0036E22C(u32);                         /* extern */
M2C_UNK func_0036EDE8(s32);                         /* extern */
M2C_UNK func_0036F150(M2C_UNK **, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 func_0036F508(M2C_UNK *, M2C_UNK, M2C_UNK);     /* extern */
f32 func_0036F548(M2C_UNK *, f32, f32);             /* extern */
s128 func_0036F83C(void *);                         /* extern */
s32 func_003704E8(s32);                             /* extern */
s32 func_0037052C(s32);                             /* extern */
s32 func_00370660(f32);                             /* extern */
u32 func_003713F8(s32, s128 *);                     /* extern */
M2C_UNK func_00374BDC(void *);                      /* extern */
M2C_UNK func_00378100(M2C_UNK **, s128 *);          /* extern */
M2C_UNK func_00378820(M2C_UNK **, M2C_UNK **);      /* extern */
M2C_UNK func_00378AEC(M2C_UNK **, M2C_UNK **);      /* extern */
M2C_UNK func_00379150(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
M2C_UNK func_0037A6DC(M2C_UNK **, f32);             /* extern */
M2C_UNK func_0037A738(s32, f32);                    /* extern */
M2C_UNK func_0037B064(void *);                      /* extern */
void *func_0037B2D4(void *, M2C_UNK *);             /* extern */
f32 func_0037EFCC(void *);                          /* extern */
f32 func_0037F008(void *);                          /* extern */
s32 func_0037F044(void *);                          /* extern */
M2C_UNK func_0037FAF0(void *, M2C_UNK *);           /* extern */
M2C_UNK func_0038A5D0(void *, M2C_UNK);             /* extern */
s32 func_0038AA78(M2C_UNK *, M2C_UNK);              /* extern */
M2C_UNK func_0038D2DC(M2C_UNK **, s32);             /* extern */
M2C_UNK func_0038D610(M2C_UNK **, M2C_UNK);         /* extern */
M2C_UNK func_0038D9CC(s32, M2C_UNK);                /* extern */
M2C_UNK func_0038DA5C(M2C_UNK **, M2C_UNK);         /* extern */
M2C_UNK func_0038DAC8(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_0038DBF8(s32, M2C_UNK, f32);           /* extern */
M2C_UNK func_0038DC78(s32, s32, M2C_UNK, f32);      /* extern */
M2C_UNK func_0038E0F4(M2C_UNK **, M2C_UNK);         /* extern */
s32 func_0038E4BC(M2C_UNK **, M2C_UNK *);           /* extern */
M2C_UNK func_0038EC34(s32, s32, M2C_UNK, f32, f32); /* extern */
M2C_UNK func_0038F10C(s32, f32);                    /* extern */
M2C_UNK func_0038F5D4(s32, s32, f32);               /* extern */
M2C_UNK func_0038F858(s32, f32, f32, f32);          /* extern */
M2C_UNK func_0038F998(s32, s32, f32, f32);          /* extern */
s32 func_0038FCC4(M2C_UNK **, M2C_UNK *, M2C_UNK *, M2C_UNK *); /* extern */
s32 func_003C72E8(M2C_UNK, s32, s32, s32);          /* extern */
M2C_UNK func_003C7FD0(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_003F7CC8(s32);                         /* extern */
s32 func_003FC3B0(s32, s32, s32, M2C_UNK);          /* extern */
M2C_UNK func_003FC590(s32);                         /* extern */
s32 func_00403808(s32);                             /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */
M2C_UNK func_0041A3D8(s32);                         /* extern */
M2C_UNK **func_0041B800(M2C_UNK, s128, s128);       /* extern */
M2C_UNK func_0042BDA0(s32, M2C_UNK *, M2C_UNK *, s32); /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
M2C_UNK func_00441F40(s128 *);                      /* extern */
M2C_UNK func_00441F70(s128 *, s128 *, s128 *);      /* extern */
s128 func_0044BD3C(f32, f32, f32, f32);             /* extern */
void *func_0044E280(M2C_UNK);                       /* extern */
void *func_0044E420(M2C_UNK);                       /* extern */
M2C_UNK func_0050ECB0(M2C_UNK **, M2C_UNK);         /* extern */
void *func_00519620(M2C_UNK *, void *);             /* extern */
M2C_UNK func_00519BA8(M2C_UNK **);                  /* extern */
M2C_UNK func_0052A338(M2C_UNK);                     /* extern */
M2C_UNK func_0052A418(M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
M2C_UNK func_0053CA28(M2C_UNK **, s32, s32, s32);   /* extern */
M2C_UNK func_0057F53C(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_0057F6A0(void *, s32, void *, s32);    /* extern */
M2C_UNK func_005B63A8(void *);                      /* extern */
M2C_UNK func_005B63F0(void *);                      /* extern */
s32 **func_005B643C(s32 **, u32);                   /* extern */
M2C_UNK func_005B6A4C(s32 **, s32 **);              /* extern */
M2C_UNK func_005B6A70(s32 **);                      /* extern */
M2C_UNK func_005B6AB0(s32 **, s32);                 /* extern */
s32 **func_005B6AC8(s32 **);                        /* extern */
M2C_UNK func_005D7FA4(M2C_UNK **, void *);          /* extern */
void *func_005E9A20(s32, void *, s128, s128);       /* extern */
M2C_UNK func_005E9ABC(s32, void *);                 /* extern */
M2C_UNK func_005EED70(M2C_UNK **, void *);          /* extern */
M2C_UNK func_00626C70(M2C_UNK *);                   /* extern */
void *malloc(M2C_UNK);                              /* extern */
M2C_UNK memmove(s32 *, s32 *, s32);                 /* extern */
M2C_UNK sprintf(M2C_UNK *, M2C_UNK *, s32);         /* extern */
s32 strcmp(s32, M2C_UNK *);                         /* extern */
M2C_UNK strcpy(void *, M2C_UNK *);                  /* extern */
s32 strncmp(s32, M2C_UNK *, M2C_UNK);               /* extern */
extern f32 D_00635488;
extern s32 D_006354CC;
extern u8 D_006354D0;
extern s32 D_00647A60;
extern s32 D_0064943C;
extern M2C_UNK D_00649910;
extern M2C_UNK *D_0064991C;
extern s32 D_00649DC4;
extern M2C_UNK D_00693FF0;
extern M2C_UNK D_006943B0;
extern M2C_UNK D_00694BF0;
extern f32 D_00694C84;
extern M2C_UNK D_00695040;
extern M2C_UNK D_00695FE0;
extern M2C_UNK D_006961B8;
extern M2C_UNK D_00696850;
extern s32 D_00697224;
extern s32 D_00697D40;
extern s32 D_00697D44;
extern s32 D_00697F10;
extern s32 D_00698E3C;
extern M2C_UNK D_00698E48;
extern M2C_UNK D_00699D38;
extern s64 D_006A2F28;
extern M2C_UNK D_006A31C0;
extern s32 D_006A3318;
extern M2C_UNK **D_006A3320;
extern M2C_UNK D_006AF670;
extern M2C_UNK D_006AF948;
extern M2C_UNK D_006AFEF0;
extern M2C_UNK D_006AFF68;
extern M2C_UNK D_006AFF80;
extern M2C_UNK D_006AFFC8;
extern M2C_UNK D_006B0AC0;
extern M2C_UNK D_006B1958;
extern M2C_UNK D_006B1990;
extern M2C_UNK **D_006B3EB0;
extern M2C_UNK D_006B4ED8;
extern M2C_UNK D_006B5970;
extern M2C_UNK D_006B59A8;
extern M2C_UNK D_006B59E0;
extern M2C_UNK D_006B5A18;
extern M2C_UNK D_006B5A50;
extern M2C_UNK D_006B5A88;
extern M2C_UNK D_006B5AC0;
extern M2C_UNK D_006B5AF8;
extern M2C_UNK D_006B5B30;
extern M2C_UNK D_006B5B68;
extern M2C_UNK D_006B5BA0;
extern M2C_UNK D_006B5BD8;
extern M2C_UNK D_006ECF50;
extern M2C_UNK D_006ECF58;
extern M2C_UNK D_006ECF60;
extern M2C_UNK D_006ECF68;
extern M2C_UNK D_006ECF78;
extern M2C_UNK D_006ED020;
extern M2C_UNK D_006ED028;
extern M2C_UNK D_006ED030;
extern M2C_UNK D_006ED040;
extern M2C_UNK D_006ED048;
extern M2C_UNK D_006EE650;
extern f32 D_006EE670;
extern M2C_UNK D_006F0430;
extern M2C_UNK D_006F0A70;
extern M2C_UNK D_006F0A88;
extern M2C_UNK D_006F0AC0;
extern M2C_UNK D_006F0B30;
extern M2C_UNK D_006F0B68;
extern M2C_UNK D_006F0BB8;
extern f32 D_006F0BD0;
extern f32 D_006F0BD4;
extern M2C_UNK D_006F0BE0;
extern M2C_UNK D_006F0C20;
extern M2C_UNK D_006F0DC8;
extern M2C_UNK D_006F0DD0;
extern M2C_UNK D_006F0DE0;
extern f32 D_006F0DF4;
extern f32 D_006F0DF8;
extern f32 D_006F0DFC;
extern f32 D_006F0E00;
extern f32 D_006F0E04;
extern f32 D_006F0E08;
extern M2C_UNK D_006F1400;
extern M2C_UNK D_006F1418;
extern M2C_UNK D_006F14C0;
extern M2C_UNK D_006F69C0;
extern M2C_UNK D_006F69C8;
extern f32 D_006F6ECC;
extern f32 D_006F6ED0;
extern f32 D_006F6ED4;
extern M2C_UNK D_006F70E8;
extern M2C_UNK D_006F70F8;
extern M2C_UNK D_006F7100;
extern f32 D_006F7108;
extern f32 D_006F7288;
extern f32 D_006F728C;
extern f32 D_006F7290;
extern M2C_UNK D_00701C50;
extern f32 D_00701C58;
extern M2C_UNK D_00701D18;
extern M2C_UNK D_00701D20;
extern f32 D_00701D28;
extern f32 D_00701D2C;
extern f32 D_00701FDC;
extern f32 D_00702AC8;
extern f32 D_00702ACC;
extern f32 D_00702AD0;
extern M2C_UNK D_00703E70;
extern M2C_UNK D_00703E80;
extern f32 D_007045E0;
extern f32 D_007045E4;
extern f32 D_007045E8;
extern M2C_UNK D_00707880;
extern f32 D_007078AC;
extern s128 D_00707900;
extern f32 D_00709548;
extern M2C_UNK D_0070CC88;
extern M2C_UNK D_0070CD90;
extern M2C_UNK D_0070CEE0;
extern M2C_UNK D_0070CEF0;
extern M2C_UNK D_0070CF00;
extern f32 D_0070CF08;
extern f32 D_0070CF0C;
extern f32 D_0070CF10;
extern f32 D_0070FB10;
extern f32 D_0070FB14;
extern f32 D_00711200;
extern f32 D_00711204;
extern f32 D_00711584;
extern f32 D_00711588;
extern f32 D_0071158C;
extern M2C_UNK D_00712BC8;
extern f32 D_00712BD0;
extern f32 D_00712BD4;
extern f32 D_00712BD8;
extern f32 D_00712BDC;
extern f32 D_00712BE0;
extern f32 D_00712BE4;
extern f32 D_00712BE8;
extern f32 D_00712BEC;
extern f32 D_00712BF0;
extern f32 D_00712BF4;
extern f32 D_00712BF8;
extern f32 D_00712BFC;
extern f32 D_00712C00;
extern f32 D_00712C04;
extern f32 D_00712C08;
extern f32 D_00712C0C;
extern f32 D_00712C10;
extern f32 D_00712C14;
extern f32 D_00712C18;
extern f32 D_00712C1C;
extern f32 D_00712C20;
extern f32 D_00712C24;
extern f32 D_00712C28;
extern f32 D_00712C2C;
extern f32 D_00712C30;
extern M2C_UNK D_00713970;
extern M2C_UNK D_00713988;
extern M2C_UNK32 D_00713C98;
extern M2C_UNK32 D_00713C9C;
extern f32 D_007157C8;
extern f32 D_007157CC;
extern M2C_UNK D_00715820;
extern M2C_UNK D_00715828;
extern M2C_UNK D_00719FE8;
extern f32 D_00719FF4;
extern M2C_UNK D_0071A0B0;
extern M2C_UNK D_0071A0C0;
extern M2C_UNK D_0071A0D8;
extern M2C_UNK D_0071A0E8;
extern M2C_UNK D_0071A0F8;
extern M2C_UNK D_0071A108;
extern M2C_UNK D_0071A118;
extern M2C_UNK D_0071A130;
extern M2C_UNK D_0071A140;
extern M2C_UNK D_0071A158;
extern M2C_UNK D_0071A178;
extern M2C_UNK D_0071A188;
extern M2C_UNK D_0071A1A0;
extern M2C_UNK D_0071A1A8;
extern M2C_UNK D_0071A1B8;
extern M2C_UNK D_0071A1D0;
extern M2C_UNK D_0071A1D8;
extern M2C_UNK D_0071A1E8;
extern M2C_UNK D_0071A1F8;
extern M2C_UNK D_0071A210;
extern M2C_UNK D_0071A220;
extern s8 D_0072C6A8;
extern s8 D_0072C6C8;
extern M2C_UNK D_0072C6E0;
extern M2C_UNK D_0072D488;
extern u32 D_00744DB4;
extern u32 D_00744DB8;
extern M2C_UNK D_00772900;
extern M2C_UNK func_0057F63C;
/*
Decompilation failure in function func_00296DF4:
Found jr instruction at _chunk_649.s line 1552, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_002F1524:
Found jr instruction at _chunk_649.s line 3098, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_00303D40:
Found jr instruction at _chunk_649.s line 4230, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_00305A2C:
Found jr instruction at _chunk_649.s line 4701, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_0030B758:
Found jr instruction at _chunk_649.s line 5465, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/

void func_00356AB8(void *arg0, M2C_UNK (***arg1)(M2C_UNK, s32)) {
    s32 *temp_t7;
    s32 var_s0;

    var_s0 = 0;
    if (M2C_FIELD(arg0, s32 *, 8) > 0) {
        do {
            temp_t7 = (var_s0 * 4) + M2C_FIELD(arg0, s32 *, 4);
            var_s0 += 1;
            (**arg1)(arg1, *temp_t7);
        } while (var_s0 < M2C_FIELD(arg0, s32 *, 8));
    }
}
