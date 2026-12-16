#include "common.h"
#include "m2c_macros.h"

f32 dptofp(s32);                                    /* extern */
s32 fptodp(s32, s32);                               /* extern */
M2C_UNK free(M2C_UNK *);                            /* extern */
M2C_UNK func_00165220(M2C_UNK *);                   /* extern */
void *func_001652F0(M2C_UNK *);                     /* extern */
void *func_0016533C(M2C_UNK *);                     /* extern */
M2C_UNK func_00165494(M2C_UNK *, s128 *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00165518(M2C_UNK *, s128 *, s128, M2C_UNK); /* extern */
M2C_UNK func_00165578(M2C_UNK *, s128 *, M2C_UNK);  /* extern */
M2C_UNK func_001656F4(M2C_UNK);                     /* extern */
M2C_UNK func_00168838(f32, f32);                    /* extern */
M2C_UNK func_00168888(f32, f32);                    /* extern */
M2C_UNK func_00168968(f32, f32, f32);               /* extern */
M2C_UNK func_00168AD8(f32, M2C_UNK);                /* extern */
M2C_UNK func_00168D1C(f32);                         /* extern */
s32 func_001C6C88(s32, s128 *);                     /* extern */
s32 func_001C6CCC();                                /* extern */
M2C_UNK func_001E1F5C(void *, M2C_UNK);             /* extern */
M2C_UNK func_001F23F0(void *, M2C_UNK);             /* extern */
s32 func_001F243C(void *);                          /* extern */
void *func_001F273C(void *);                        /* extern */
M2C_UNK func_001F28C4(s32 *, M2C_UNK **, M2C_UNK);  /* extern */
s128 *func_00207F78();                              /* extern */
M2C_UNK func_002081F4(M2C_UNK, s32);                /* extern */
M2C_UNK func_0020AE70(void *, M2C_UNK *, M2C_UNK, s128 *); /* extern */
M2C_UNK func_0020B3B8(void *);                      /* extern */
M2C_UNK func_0020B3F4(void *, s32);                 /* extern */
void **func_0020B468(void *);                       /* extern */
s32 func_0020B470(s32);                             /* extern */
M2C_UNK func_0020C0F8(f32, f32, f32, M2C_UNK);      /* extern */
M2C_UNK func_0020C62C(s32, M2C_UNK, M2C_UNK, f32, f32); /* extern */
s32 func_00221644();                                /* extern */
s32 func_00221668(void **);                         /* extern */
s32 func_00221680();                                /* extern */
s32 func_00236878();                                /* extern */
s32 func_00236928();                                /* extern */
s32 func_00238F04(s32, s32, M2C_UNK, s128);         /* extern */
M2C_UNK func_00239324(void *, M2C_UNK *, M2C_UNK, M2C_UNK, s128, s128); /* extern */
s32 func_002393A8(s32);                             /* extern */
s32 func_00246F88(M2C_UNK *, s32);                  /* extern */
s32 func_0025F0CC();                                /* extern */
s32 func_0025F14C(s32, s128 *);                     /* extern */
s32 func_00271710();                                /* extern */
M2C_UNK func_0028419C();                            /* extern */
M2C_UNK func_0028565C(M2C_UNK *, M2C_UNK, M2C_UNK, s32, f32); /* extern */
M2C_UNK func_0029023C(s128 *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_002903B8(void *, M2C_UNK, M2C_UNK, M2C_UNK, f32); /* extern */
void *func_002907FC(s32);                             /* extern */
M2C_UNK func_002B2964(s32, s32);                    /* extern */
M2C_UNK func_00315BAC(void *);                      /* extern */
M2C_UNK func_0031AF8C(s32, void *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_0031BD94(M2C_UNK *, f32, f32);         /* extern */
M2C_UNK func_0031C314(s32, M2C_UNK **);             /* extern */
M2C_UNK func_0032143C(void *, M2C_UNK);             /* extern */
M2C_UNK func_003214CC(M2C_UNK **);                  /* extern */
void **func_0032161C();                             /* extern */
M2C_UNK func_00323938(s32, M2C_UNK);                /* extern */
s32 func_00323FD4(s32);                             /* extern */
s32 func_00325E2C(void *, f32);                     /* extern */
s32 func_00326030(void *, f32);                     /* extern */
f32 func_003318A0(void *, f32);                     /* extern */
f32 func_00331948(void *);                          /* extern */
M2C_UNK func_003319A4(void *, M2C_UNK *, M2C_UNK *, f32); /* extern */
M2C_UNK func_00331AA8(void *);                      /* extern */
M2C_UNK func_00331C80(void *, M2C_UNK, M2C_UNK, M2C_UNK *, f32); /* extern */
M2C_UNK func_00332060(void *);                      /* extern */
M2C_UNK func_00332428(void *, M2C_UNK);             /* extern */
s32 func_00335F60(void *, M2C_UNK, s32, s32, s32);  /* extern */
M2C_UNK func_0033A980(s32, M2C_UNK);                /* extern */
M2C_UNK func_0033EF2C(M2C_UNK **, s32, M2C_UNK, M2C_UNK); /* extern */
s32 func_0033F318(void *, M2C_UNK, s32);            /* extern */
s32 func_0033F41C(void *, void *, s32, f32, s32);   /* extern */
s32 func_00343800(void *);                          /* extern */
s32 func_003439A0(void *, M2C_UNK);                 /* extern */
M2C_UNK func_00344798(void *);                      /* extern */
void *func_00344D90(void *);                        /* extern */
s32 func_00344DA0(void *);                          /* extern */
f32 func_00344DC4(void *);                          /* extern */
s32 func_00344E14(void *);                          /* extern */
M2C_UNK func_00344FF8(void *, s32);                 /* extern */
f32 func_0034522C(void *);                          /* extern */
s128 func_0034526C(void *);                         /* extern */
M2C_UNK func_0034528C(void *, f32);                 /* extern */
M2C_UNK func_003452F8(void *, M2C_UNK, M2C_UNK *, f32, f32); /* extern */
M2C_UNK func_00345370(void *);                      /* extern */
M2C_UNK func_00345520(void *, f32);                 /* extern */
M2C_UNK func_00345570(void *, f32);                 /* extern */
M2C_UNK func_00345610(void *, f32, f32, f32, f32);  /* extern */
M2C_UNK func_00346380(s32, s32, s128);              /* extern */
M2C_UNK func_00346480(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
void **func_003467DC(s32);                          /* extern */
M2C_UNK func_00346D44(M2C_UNK **);                  /* extern */
M2C_UNK func_00348A64(M2C_UNK, M2C_UNK, s32, M2C_UNK); /* extern */
s128 *func_00349680();                              /* extern */
M2C_UNK func_00349B2C(void *, M2C_UNK *);           /* extern */
M2C_UNK func_00349B50(void *, M2C_UNK *);           /* extern */
M2C_UNK func_00349B70(void *, M2C_UNK *, f32);      /* extern */
void *func_00349E7C(void *);                        /* extern */
s32 func_0034ABE0();                                /* extern */
s32 func_0034AC24(void);                                /* extern */
M2C_UNK func_0034AC38();                            /* extern */
s32 func_0034B504(f32);                             /* extern */
M2C_UNK func_0034B84C();                            /* extern */
M2C_UNK func_0034C02C(void *, M2C_UNK, s32);        /* extern */
M2C_UNK func_0034C0A8(void *);                      /* extern */
M2C_UNK func_0034CF08(M2C_UNK **, M2C_UNK);         /* extern */
M2C_UNK func_0034CF90();                            /* extern */
M2C_UNK func_0034D9D4(M2C_UNK **);                  /* extern */
M2C_UNK func_0034E1A8(void *, void *);              /* extern */
M2C_UNK func_0034FD30(void *, void *);              /* extern */
f32 func_003502D8(f32, f32, s32);                   /* extern */
M2C_UNK func_003503A0(void *, s128 *, M2C_UNK);     /* extern */
M2C_UNK func_00350968(s32);                         /* extern */
s32 func_00350970();                                /* extern */
M2C_UNK func_0035097C(s32);                         /* extern */
s32 func_00350988();                                /* extern */
M2C_UNK func_00350C18(s128 *, M2C_UNK *, s32, s32); /* extern */
M2C_UNK func_00350FA8(void *, M2C_UNK *);           /* extern */
s32 func_00351064();                                /* extern */
s32 func_00351130();                                /* extern */
s32 func_0035127C(M2C_UNK **, s32);                 /* extern */
M2C_UNK func_00351358(M2C_UNK **);                  /* extern */
M2C_UNK func_0035179C(s64, f32);                    /* extern */
s32 func_0035188C(void *, f32);                     /* extern */
M2C_UNK func_003518D8(void *, M2C_UNK, M2C_UNK, f32); /* extern */
M2C_UNK func_003519C8(void *);                      /* extern */
void **func_00352868(void *);                       /* extern */
M2C_UNK func_00352990();                            /* extern */
M2C_UNK func_00352B48();                            /* extern */
M2C_UNK func_00352CA4(void *);                      /* extern */
s32 func_00352DA4(void *, M2C_UNK);                 /* extern */
M2C_UNK func_0035368C(void **, s32);                /* extern */
M2C_UNK func_00353694(void *);                      /* extern */
M2C_UNK func_003544E0();                            /* extern */
f32 func_0035452C(s32, s32);                        /* extern */
M2C_UNK func_00354F18(void *);                      /* extern */
M2C_UNK func_003555C4();                            /* extern */
M2C_UNK func_00355794(void *);                      /* extern */
M2C_UNK func_003559C8(s128, M2C_UNK *);             /* extern */
M2C_UNK func_00356BB4(M2C_UNK **, s32);             /* extern */
s32 func_00357B80(void *, M2C_UNK **, void *);      /* extern */
M2C_UNK func_00357C84(void *);                      /* extern */
M2C_UNK func_00358C18(s32);                         /* extern */
M2C_UNK func_00358F18(void *, void *);              /* extern */
s32 func_00359208();                                /* extern */
M2C_UNK func_003592F4();                            /* extern */
M2C_UNK func_003593BC(s32);                         /* extern */
M2C_UNK func_003593F0(s32);                         /* extern */
M2C_UNK func_00359470(void *, M2C_UNK **);          /* extern */
s32 func_003594A4(s32, s32);                        /* extern */
f32 func_00359E48(M2C_UNK, M2C_UNK);                /* extern */
void *func_00359E74(s128 *, M2C_UNK);               /* extern */
M2C_UNK func_0035AB88(s128 *, s128 *);              /* extern */
M2C_UNK func_00362178(s128 *);                      /* extern */
M2C_UNK func_0036252C(s128 *, s128, M2C_UNK, M2C_UNK, f32); /* extern */
f32 func_0036DA14(f32);                             /* extern */
f32 func_0036DBF4(f32);                             /* extern */
f32 func_0036F4D4(M2C_UNK *);                       /* extern */
s32 func_0036F508(M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32, s32, s32); /* extern */
f32 func_0036F548(M2C_UNK *, f32, f32);             /* extern */
s32 func_003713F8(s32, M2C_UNK *);                  /* extern */
M2C_UNK func_00371424(s32, M2C_UNK *, s32);         /* extern */
M2C_UNK func_00415988(M2C_UNK *);                   /* extern */
M2C_UNK func_004159F8(M2C_UNK *, s32);              /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3D8(void *);                      /* extern */
M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
s32 *func_0041B8B0(s32);                            /* extern */
s32 func_00428C30(s8 *);                            /* extern */
s32 func_0042A450(s8);                              /* extern */
M2C_UNK func_0042BDA0(s32, M2C_UNK, M2C_UNK *, s32); /* extern */
M2C_UNK func_0042E408(void *, void *, s128, s128);  /* extern */
M2C_UNK func_00432630(void *, M2C_UNK, s32, s64 *); /* extern */
M2C_UNK func_00441F40(s128 *, s32);                 /* extern */
M2C_UNK func_00441F70(s128 *, s128 *, s128 *);      /* extern */
s128 func_0044BD3C(f32, f32, f32, f32);             /* extern */
M2C_UNK func_0044BE94(M2C_UNK *);                   /* extern */
f32 func_0044C3A8(s128, M2C_UNK);                   /* extern */
s128 func_0044C3C8(s128, f32);                      /* extern */
M2C_UNK func_0044C3DC(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_0044D264(s128 *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s128 func_0047DACC(s128, f32);                      /* extern */
M2C_UNK func_0049C0A4(M2C_UNK **, M2C_UNK *, void *, M2C_UNK *); /* extern */
M2C_UNK func_004A009C(void *, M2C_UNK **);          /* extern */
M2C_UNK func_004C59CC(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_004C5AFC(s32, s32);                    /* extern */
M2C_UNK func_00509B70(M2C_UNK **, M2C_UNK *, void *, M2C_UNK *); /* extern */
s32 func_0052575C(M2C_UNK);                         /* extern */
M2C_UNK func_00597C70(void *);                      /* extern */
M2C_UNK func_005B0878(void *, M2C_UNK, M2C_UNK, M2C_UNK, f32, f32, f32); /* extern */
M2C_UNK func_005B0894(M2C_UNK **, s32, s32, f32);   /* extern */
M2C_UNK func_005B090C(M2C_UNK **, s32, void *, void *, f32); /* extern */
M2C_UNK func_005B0AB4(void *);                      /* extern */
M2C_UNK func_005B11E8(M2C_UNK **, s32, s128 *, M2C_UNK, f32, f32); /* extern */
M2C_UNK func_005B2D54(void *, void *, void *);      /* extern */
M2C_UNK func_005B3320(void *);                      /* extern */
M2C_UNK func_005B36A0(void *);                      /* extern */
M2C_UNK func_005B36E0(void *);                      /* extern */
M2C_UNK func_005B3AC0(void *, s32 *);               /* extern */
s32 func_005B47D0(s32, s32, s32, M2C_UNK);          /* extern */
M2C_UNK func_005B4838(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_00626C68(M2C_UNK **);                  /* extern */
M2C_UNK func_00626C70(M2C_UNK *);                   /* extern */
M2C_UNK func_00626D48(void *, M2C_UNK *);           /* extern */
M2C_UNK func_00626D78(M2C_UNK **, M2C_UNK, s32, M2C_UNK); /* extern */
M2C_UNK func_00626FB0(M2C_UNK **, M2C_UNK **);      /* extern */
M2C_UNK func_00627128(M2C_UNK **, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_006271F8(s32);                         /* extern */
M2C_UNK func_00627550(M2C_UNK **, s32);             /* extern */
M2C_UNK func_00627718(M2C_UNK **, s32);             /* extern */
s32 func_00627C68(M2C_UNK **, M2C_UNK *, M2C_UNK, s32); /* extern */
M2C_UNK memcpy(M2C_UNK *, M2C_UNK *, u32);          /* extern */
M2C_UNK memmove(M2C_UNK *, M2C_UNK *, u32);         /* extern */
s32 sprintf(M2C_UNK *, M2C_UNK *, s32);             /* extern */
M2C_UNK strcpy(s32, void *);                        /* extern */
u32 strlen(M2C_UNK *);                              /* extern */
void func_0034A9CC(void *arg0);                     /* static */
void func_0034C9A8(M2C_UNK **arg0, void *arg1);     /* static */
void func_0034CFC8(M2C_UNK **arg0, s32 arg1);       /* static */
s32 func_0034DD10(M2C_UNK **arg0);                  /* static */
f32 func_00350108();                                /* static */
void func_003510C4(s32 arg0);                       /* static */
s32 func_00351218(M2C_UNK **arg0);                  /* static */
s32 func_00352AF8(void *arg0, M2C_UNK **arg1);      /* static */
void func_0035669C(void *arg0);                     /* static */
s32 func_00359D08();                                /* static */
extern f32 D_00635484;
extern f32 D_00635488;
extern M2C_UNK D_00649730;
extern s32 D_00649910;
extern f32 D_00697004;
extern f32 D_00697008;
extern s32 D_00697224;
extern M2C_UNK D_00697658;
extern s32 D_00697C34;
extern s128 D_00697C40;
extern s32 D_00697CF0;
extern s32 D_00697CF8;
extern void *D_00697D28;
extern M2C_UNK D_00698E48;
extern s64 D_006A2F28;
extern M2C_UNK D_006AD860;
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B39C8;
extern M2C_UNK D_006B3A68;
extern M2C_UNK D_006B3AB8;
extern M2C_UNK D_006B3B00;
extern M2C_UNK D_006B3B38;
extern M2C_UNK D_006B3BE0;
extern M2C_UNK D_006B3C10;
extern M2C_UNK D_006B3C58;
extern M2C_UNK D_006B3CE0;
extern M2C_UNK D_006B3D28;
extern M2C_UNK D_006B3D50;
extern M2C_UNK D_006B3D70;
extern M2C_UNK D_006B3DA8;
extern M2C_UNK D_00712338;
extern M2C_UNK D_00712710;
extern M2C_UNK D_00712730;
extern M2C_UNK D_00712738;
extern s128 D_007127E8;
extern s128 D_00712800;
extern M2C_UNK D_00712818;
extern M2C_UNK D_00712838;
extern f32 D_00712850;
extern f32 D_00712854;
extern f32 D_0071285C;
extern f32 D_00712860;
extern f32 D_00712864;
extern f32 D_00712868;
extern f32 D_0071286C;
extern f32 D_00712870;
extern f32 D_00712874;
extern f32 D_00712878;
extern f32 D_0071287C;
extern f32 D_00712880;
extern f32 D_00712884;
extern f32 D_00712888;
extern f32 D_0071288C;
extern s128 D_007128C0;
extern f32 D_007128D4;
extern f32 D_007128DC;
extern M2C_UNK D_00712938;
extern M2C_UNK D_00712978;
extern M2C_UNK D_007129B8;
extern s128 D_007129F0;
extern M2C_UNK D_00712A08;
extern f32 D_00712A14;
extern M2C_UNK D_00712A28;
extern f32 D_00712A34;
extern f32 D_00712A38;
extern f32 D_00712A3C;
extern f32 D_00712A40;
extern f32 D_00712A44;
extern f32 D_00712A48;
extern f32 D_00712A4C;
extern M2C_UNK D_00712A68;
extern s128 D_00712B30;
extern M2C_UNK D_00712B40;
extern f32 D_00712B48;
extern f32 D_00712B4C;
extern f32 D_00712B50;
extern f32 D_00712B60;
extern f32 D_00712B64;
extern f32 D_00712B68;
extern M2C_UNK D_00712B80;
extern f32 D_00712B88;
extern f32 D_00712B8C;
extern f32 D_00712B90;
extern f32 D_00712B94;
extern f32 D_00712B98;
extern f32 D_00712B9C;
extern f32 D_00712BA0;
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
extern M2C_UNK D_00712D08;
extern s32 D_00712D0C;
extern M2C_UNK D_00712D10;
extern s32 D_00712D14;
extern M2C_UNK D_00712D18;
extern s32 D_00712D1C;
extern f32 D_00712D20;
extern M2C_UNK D_00712D60;
extern M2C_UNK D_00712D80;
extern M2C_UNK D_00712DA0;
extern f32 D_00712DC0;
extern f32 D_00712DC4;
extern f32 D_00712DC8;
extern f32 D_00712DCC;
extern f32 D_00712DD0;
extern f32 D_00712DD4;
extern f32 D_00712DD8;
extern f32 D_00712DDC;
extern f32 D_00712DE0;
extern f32 D_00712EB0;
extern f32 D_00712EB4;
extern f32 D_00712EB8;
extern f32 D_00712EBC;
extern f32 D_00712EC0;
extern f32 D_00712EC4;
extern M2C_UNK D_00712ED0;
extern s128 D_00712EE8;
extern f32 D_00712F00;
extern f32 D_00712F04;
extern f32 D_00712F08;
extern f32 D_00712F0C;
extern f32 D_00712F10;
extern f32 D_00712F14;
extern f32 D_00712F18;
extern f32 D_00712F1C;
extern f32 D_00712F20;
extern M2C_UNK D_00712F40;
extern M2C_UNK D_00712F60;
extern f32 D_00712F6C;
extern f32 D_00712F70;
extern f32 D_00712F78;
extern f32 D_00712F7C;
extern f32 D_00712F80;
extern f32 D_00712F84;
extern f32 D_00712F88;
extern f32 D_00712F8C;
extern f32 D_00712F90;
extern f32 D_00712F94;
extern f32 D_00712F98;
extern f32 D_00712FE8;
extern f32 D_00712FEC;
extern f32 D_00712FF0;
extern f32 D_00712FF4;
extern f32 D_00712FF8;
extern f32 D_00713010;
extern f32 D_00713014;
extern f32 D_00713018;
extern f32 D_0071301C;
extern s128 D_00713110;
extern M2C_UNK D_00713190;
extern M2C_UNK D_007131B0;
extern M2C_UNK D_007131F0;
extern M2C_UNK D_00713210;
extern M2C_UNK32 D_00713250;
extern s128 D_00713270;
extern M2C_UNK D_00713280;
extern M2C_UNK D_00713298;
extern s128 D_007132B0;
extern s128 D_007132C8;
extern M2C_UNK D_007132D8;
extern M2C_UNK D_007132E8;
extern s128 D_007132F8;
extern M2C_UNK D_00713310;
extern f32 D_00713328;
extern f32 D_0071332C;
extern f32 D_00713334;
extern f32 D_00713338;
extern f32 D_0071333C;
extern f32 D_00713340;
extern f32 D_00713344;
extern f32 D_00713354;
extern f32 D_00713358;
extern f32 D_0071335C;
extern f32 D_00713360;
extern f32 D_00713364;
extern f32 D_00713368;
extern f32 D_0071336C;
extern s128 D_00713380;
extern M2C_UNK D_00713390;
extern f32 D_007133B0;
extern f32 D_007133B4;
extern f32 D_007133B8;
extern f32 D_007133BC;
extern f32 D_007133C0;
extern f32 D_007133C4;
extern s128 D_007133D0;
extern f32 D_007133E0;
extern f32 D_007133E4;
extern f32 D_007133E8;
extern f32 D_007133F4;
extern f32 D_0071341C;
extern f32 D_00713420;
extern f32 D_00713424;
extern f32 D_00713428;
extern f32 D_00713434;
extern f32 D_00713438;
extern f32 D_0071343C;
extern f32 D_00713440;
extern f32 D_00713444;
extern f32 D_00713448;
extern f32 D_0071344C;
extern f32 D_00713450;
extern f32 D_00713458;
extern f32 D_0071345C;
extern f32 D_00713690;
extern f32 D_00713694;
extern f32 D_00713698;
extern f32 D_0071369C;
extern f32 D_007136A0;
extern f32 D_007136A4;
extern f32 D_007136AC;
extern f32 D_007136B8;
extern f32 D_007136BC;
extern f32 D_007136C0;
extern f32 D_007136C8;
extern f32 D_007136CC;
extern f32 D_007136D4;
extern f32 D_007136D8;
extern f32 D_007136DC;
extern f32 D_007136E0;
extern s128 D_00713760;
extern M2C_UNK D_00713770;
extern M2C_UNK D_00713820;
extern M2C_UNK D_00713838;
extern M2C_UNK D_00713840;
extern M2C_UNK D_00713850;
extern M2C_UNK D_007138B8;
extern M2C_UNK D_00713958;
extern M2C_UNK D_00713960;
extern M2C_UNK D_00713968;
extern M2C_UNK D_00713970;
extern M2C_UNK D_00713988;
extern u32 D_0072BFB0;
extern u8 D_0072BFB4;
extern s8 D_0072D538;
extern s8 D_0072D540;
extern s8 D_0072D548;
extern s8 D_00742240;
extern M2C_UNK D_00742250;
extern s8 D_007422A8;
extern M2C_UNK D_007422B0;
extern M2C_UNK D_00742308;
extern M2C_UNK D_00772880;
extern M2C_UNK D_007728A0;
extern M2C_UNK D_007728C0;
extern M2C_UNK D_00772900;
extern M2C_UNK func_003317FC;
extern M2C_UNK func_00331860;
extern M2C_UNK func_0034E694;
extern M2C_UNK func_0034F684;
extern M2C_UNK func_0034F9A0;
extern M2C_UNK func_0057F63C;
extern M2C_UNK func_0057F644;
extern M2C_UNK func_0057F64C;
extern M2C_UNK func_0057F658;
/*
Decompilation failure in function func_00357804:
Found jr instruction at _chunk_523.s line 7783, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/


void func_00358FB0(void *arg0)
{
  s32 temp_s0;
  void *temp_s1;
  s32 temp_s2;
  int new_var2;
  s8 *new_var;
  temp_s1 = *((void **) (((s8 *) arg0) + 8));
  new_var = (s8 *) temp_s1;
  temp_s0 = *((s32 *) (new_var + 0x124));
  temp_s2 = *((s32 *) (new_var + 0x120));
  func_005B4838(func_005B47D0(temp_s0, temp_s0, temp_s2, 0), (((((*((s32 *) (((s8 *) temp_s1) + 0x124))) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu) & (new_var2 = 0xFFFFFFFFFFFFFFFFu)) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu, 0);
  *((s32 *) (new_var + 0x124)) = (s32) ((*((s32 *) (new_var + 0x124))) - (((((s32) (temp_s0 - temp_s2)) >> 1) >> 1) * 4));
}
