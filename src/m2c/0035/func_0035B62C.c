#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2SepSetParam(s32, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
f32 dptofp(s32);                                    /* extern */
void *fptodp(s32, s32);                             /* extern */
s32 func_0010091C(s32, void *);                     /* extern */
M2C_UNK func_00100958(s32, s32, void *, s32 *);     /* extern */
void *func_00159C20();                              /* extern */
void *func_0015BA58(s32, M2C_UNK);                    /* extern */
s32 func_0015BDE0();                                /* extern */
M2C_UNK func_0015BE30(s32, M2C_UNK *, s32, s32, s32); /* extern */
M2C_UNK func_0015BE88(s32, M2C_UNK, M2C_UNK);       /* extern */
s32 func_001651E4(s32, s8);                         /* extern */
M2C_UNK func_00165220(s32);                         /* extern */
void *func_0016533C(s32);                           /* extern */
M2C_UNK func_00165410(s32, f32);                    /* extern */
M2C_UNK func_00165578(void *, s128 *, s128);        /* extern */
M2C_UNK func_00168838(f32, f32);                    /* extern */
M2C_UNK func_00168888(f32, f32);                    /* extern */
M2C_UNK func_00168968(f32, f32, f32);               /* extern */
s32 func_001DD6B0();                                /* extern */
M2C_UNK func_001DD930(s128 **, s128 *, s32, M2C_UNK); /* extern */
M2C_UNK func_001E1F5C(void *, M2C_UNK);             /* extern */
M2C_UNK func_001EDFFC(void *, M2C_UNK *);           /* extern */
M2C_UNK func_001EE308();                            /* extern */
M2C_UNK func_001EF33C(void *);                      /* extern */
s32 func_001EF4CC(s32 *, s128 **);                  /* extern */
M2C_UNK func_001EF664(s32 *, void *);               /* extern */
M2C_UNK func_001EF708(s32 *, s128 *);               /* extern */
s32 func_001EF82C(s32 *, M2C_UNK *);                /* extern */
M2C_UNK func_001F0268(s32 *);                       /* extern */
M2C_UNK func_001F28C4(void **, s128 **, M2C_UNK);   /* extern */
void *func_00207F78();                              /* extern */
M2C_UNK func_002081F4(M2C_UNK, s32);                /* extern */
M2C_UNK func_0020B3B8(void *);                      /* extern */
M2C_UNK func_0020B3F4(s32, s32);                    /* extern */
s32 func_0020B470(s32);                             /* extern */
M2C_UNK func_0020C0F8(f32, f32, f32, M2C_UNK);      /* extern */
void **func_00221644();                             /* extern */
M2C_UNK func_00239324(void *, M2C_UNK *, M2C_UNK, M2C_UNK, s128, s128); /* extern */
s32 func_0025F0CC();                                /* extern */
s32 func_0025F14C(s32, s128 *);                     /* extern */
M2C_UNK func_0026B524(s32, M2C_UNK);                /* extern */
M2C_UNK func_0026FAE8(M2C_UNK *, s32, s32);         /* extern */
s32 func_002716BC();                                /* extern */
s32 func_00271710();                                /* extern */
M2C_UNK func_0029023C(s128 *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_002903B8(void *, M2C_UNK, M2C_UNK, M2C_UNK, f32); /* extern */
void *func_002907FC(s32);                             /* extern */
M2C_UNK func_0031AD24(M2C_UNK *);                   /* extern */
M2C_UNK func_0031AE68(M2C_UNK *, s128 *, M2C_UNK *); /* extern */
void *func_0031AF8C(s32, M2C_UNK *, M2C_UNK, f32);  /* extern */
s32 func_0031B15C(s32);                             /* extern */
s32 func_0031B7BC(s128 *);                          /* extern */
M2C_UNK func_0031BD94(M2C_UNK *, f32, f32);         /* extern */
M2C_UNK func_0031C314(s32, s128 **);                /* extern */
M2C_UNK func_0032143C(void *, M2C_UNK);             /* extern */
M2C_UNK func_003214CC(void *);                      /* extern */
M2C_UNK func_00323938(s32, M2C_UNK);                /* extern */
s32 func_00323FD4(s32);                             /* extern */
s32 func_00325E2C(void *, f32);                     /* extern */
s32 func_00326030(void *, f32);                     /* extern */
f32 func_003318A0(void *, f32);                     /* extern */
M2C_UNK func_00331948(void *);                      /* extern */
M2C_UNK func_003319A4(s32, M2C_UNK, M2C_UNK *, f32); /* extern */
M2C_UNK func_00331AA8(s32);                         /* extern */
s32 func_00335F60(void *, M2C_UNK, s32, s32, s32);  /* extern */
M2C_UNK func_0033A980(s32, M2C_UNK);                /* extern */
s32 func_0033F318(void *, M2C_UNK, s32);            /* extern */
s32 func_0033F41C(void *, void *, s32, f32, s32);   /* extern */
s32 func_00343800(void *);                          /* extern */
s32 func_003439A0(void *, M2C_UNK);                 /* extern */
void *func_00344D90(void *);                        /* extern */
f32 func_00344DC4(void *);                          /* extern */
f32 func_00344DEC(void *);                          /* extern */
s32 func_00344E14(void *);                          /* extern */
M2C_UNK func_00344FF8(void *, M2C_UNK);             /* extern */
f32 func_0034522C(void *);                          /* extern */
s128 func_0034526C(void *);                         /* extern */
M2C_UNK func_0034528C(void *, f32);                 /* extern */
M2C_UNK func_00345520(void *, f32);                 /* extern */
M2C_UNK func_00346480(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00348A64(M2C_UNK, M2C_UNK, s32, M2C_UNK); /* extern */
M2C_UNK func_00349344(void *, M2C_UNK, M2C_UNK, f32); /* extern */
M2C_UNK func_003497A8(s32, s32);                    /* extern */
M2C_UNK func_00349B2C(s32, M2C_UNK *);              /* extern */
M2C_UNK func_00349B50(s32, s32);                    /* extern */
s32 func_00349E6C(s32);                             /* extern */
s32 func_0034ABE0();                                /* extern */
M2C_UNK func_0034C0A8(void *);                      /* extern */
M2C_UNK func_0034CF08(void *, M2C_UNK);             /* extern */
M2C_UNK func_0034DF0C(void *, M2C_UNK);             /* extern */
M2C_UNK func_0034F144(void *);                      /* extern */
s32 func_00350970();                                /* extern */
s32 func_00350988();                                /* extern */
M2C_UNK func_00350C18(s128 *, M2C_UNK *, s32, s32); /* extern */
s32 func_00351218(void *);                          /* extern */
s32 func_003512F4(void *, s32);                     /* extern */
M2C_UNK func_00351324(void *, s32);                 /* extern */
M2C_UNK func_00351358(void *);                      /* extern */
s32 func_003513D0(void *);                          /* extern */
s32 func_0035188C(void *, f32);                     /* extern */
M2C_UNK func_003519C8(void *);                      /* extern */
s32 func_00352868(void *);                          /* extern */
M2C_UNK func_00352990();                            /* extern */
M2C_UNK func_00352A28(void *);                      /* extern */
M2C_UNK func_00352CA4(void *);                      /* extern */
M2C_UNK func_003531A4(void *, void *, M2C_UNK, M2C_UNK, s128, s128, s32, f32, f32, f32); /* extern */
M2C_UNK func_0035368C(void *, s32);                 /* extern */
M2C_UNK func_0035383C(void *, f32);                 /* extern */
M2C_UNK func_00353B08(s128 **, void *, void *, M2C_UNK *); /* extern */
M2C_UNK func_00353C74(void *);                      /* extern */
M2C_UNK func_003544E0();                            /* extern */
M2C_UNK func_00354F18(void *);                      /* extern */
M2C_UNK func_00355934(void *, M2C_UNK, M2C_UNK *, f32); /* extern */
M2C_UNK func_003559C8(s128, M2C_UNK *, M2C_UNK *, f32); /* extern */
M2C_UNK func_00357C84(void *);                      /* extern */
M2C_UNK func_00359368(s32);                         /* extern */
M2C_UNK func_00359470(void *, s128 **);             /* extern */
M2C_UNK func_00359D08();                            /* extern */
f32 func_00359E48(M2C_UNK, s128, s128, s128, s128); /* extern */
s32 func_0035AC14(s32, void *);                     /* extern */
M2C_UNK func_0035ADCC(s128 **, void *, s32, s32);   /* extern */
s32 func_0035B0A8(s32, void *, s128, s128);         /* extern */
M2C_UNK func_0035B258(s32, s128 *, M2C_UNK, M2C_UNK, f32); /* extern */
M2C_UNK func_0035C44C(s32 *, s32);                  /* extern */
M2C_UNK func_0035CFCC(s32 *);                       /* extern */
M2C_UNK func_0035D4A4(s32 *);                       /* extern */
M2C_UNK func_0035D518(s32 *);                       /* extern */
M2C_UNK func_0035D700(s32 *, s32);                  /* extern */
s32 func_0035E404(void *);                          /* extern */
s32 func_0035E474(s32);                             /* extern */
M2C_UNK func_0035E4AC(s32);                         /* extern */
s32 func_0035E4E4(s32, s32);                        /* extern */
M2C_UNK func_0035E5FC(s32, M2C_UNK);                /* extern */
M2C_UNK func_0035E638(s32, M2C_UNK);                /* extern */
M2C_UNK func_0035E678(s32, s32);                    /* extern */
M2C_UNK func_0035EA90(void *);                      /* extern */
s32 func_00360204(s128 **, s128 **);                /* extern */
s32 func_00361EF4(s128 **, s128 *);                 /* extern */
s32 func_00362368(s128 *, void *);                  /* extern */
M2C_UNK func_003639C8(M2C_UNK);                     /* extern */
M2C_UNK func_00363AD8(s128);                        /* extern */
void *func_00363CE8();                              /* extern */
f32 func_00363D38(void *, M2C_UNK);                 /* extern */
s32 func_003647AC();                                /* extern */
M2C_UNK func_00366BF4(void *, s128, s128);          /* extern */
s32 func_00366C58();                                /* extern */
s32 func_00366D68(void *, s128, s128);              /* extern */
M2C_UNK func_003679A4(s32, f32);                    /* extern */
f32 func_00367B04(s32);                             /* extern */
s32 func_0036BBE0(s32 *);                           /* extern */
M2C_UNK func_0036BE30(s32 *, s128 *, s128 *, s32);  /* extern */
M2C_UNK func_0036D498(void *);                      /* extern */
f32 func_0036DA14(f32);                             /* extern */
f32 func_0036DBF4(f32);                             /* extern */
f32 func_0036F4D4(M2C_UNK *);                       /* extern */
s32 func_0036F508(M2C_UNK *, M2C_UNK, s32);         /* extern */
f32 func_0036F548(M2C_UNK *, f32, f32);             /* extern */
s32 *func_003704E8(s32);                            /* extern */
s32 func_0037052C();                                /* extern */
M2C_UNK func_00370560(s32, M2C_UNK *);              /* extern */
s32 func_003705AC(void *);                          /* extern */
s32 func_003713F8(s32, s128 *, s128, s128);         /* extern */
M2C_UNK func_00371424(s32, M2C_UNK *, s32);         /* extern */
s32 func_003C72E8(M2C_UNK, s32, s32, s32);          /* extern */
M2C_UNK func_003C7FD0(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_003F7848(M2C_UNK *);                   /* extern */
s32 func_003FC3B0(s32, s32, s32, M2C_UNK);          /* extern */
M2C_UNK func_003FC590(s32);                         /* extern */
s32 func_00400E80(s32, s32, M2C_UNK);               /* extern */
M2C_UNK func_004014F8(s32, M2C_UNK, s32, M2C_UNK);  /* extern */
s32 func_00403808(s32);                             /* extern */
M2C_UNK func_00415988(M2C_UNK *);                   /* extern */
M2C_UNK func_004159F8(M2C_UNK *);                   /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */
M2C_UNK func_0041A3D8(void *);                      /* extern */
s128 **func_0041B800(M2C_UNK);                      /* extern */
s32 *func_0041B8B0(s32);                            /* extern */
s32 func_00428C30(s8 *);                            /* extern */
s32 func_0042A450(s8);                              /* extern */
M2C_UNK func_0042BDA0(void *, M2C_UNK, M2C_UNK *, void *); /* extern */
M2C_UNK func_00441F40(s128 *);                      /* extern */
s128 func_0044BD3C(f32, f32, f32, f32);             /* extern */
f32 func_0044C3A8(M2C_UNK, M2C_UNK);                /* extern */
void *func_0044E280(M2C_UNK);                       /* extern */
s128 func_0047DACC(M2C_UNK, M2C_UNK);               /* extern */
M2C_UNK func_0049C0A4(s128 **, s128 *, void *, s128 *); /* extern */
M2C_UNK func_004A009C(void *, s128 **);             /* extern */
M2C_UNK func_004A03F8(s128 **, M2C_UNK *);          /* extern */
M2C_UNK func_004A0408(M2C_UNK *);                   /* extern */
M2C_UNK func_004A04A0(s128 **);                     /* extern */
M2C_UNK func_004A052C(s128 **, M2C_UNK);            /* extern */
M2C_UNK func_004C59CC(void *, s32, M2C_UNK);        /* extern */
M2C_UNK func_004C5AFC(void *, s32);                 /* extern */
M2C_UNK func_00509B70(s128 **, s128 *, void *, s128 *); /* extern */
M2C_UNK func_00597C70(void *);                      /* extern */
M2C_UNK func_005B0894(s128 **, s32, s32, f32);      /* extern */
M2C_UNK func_005B0AB4(void *);                      /* extern */
M2C_UNK func_005B3CEC(s32 *, s128 **, s128 **);     /* extern */
M2C_UNK func_005B3DA4(void **, s128 **, s128 **);   /* extern */
M2C_UNK func_005B3E24(void **, s128 **, s32 *, s128 **); /* extern */
M2C_UNK func_005B3F8C(s128 **, s128 ***, s128 ***); /* extern */
M2C_UNK func_005B4A68(s128 **);                     /* extern */
M2C_UNK func_005B4B28(void **, s32);                /* extern */
s128 ***func_005B4B30(s128 **, s128 **);            /* extern */
M2C_UNK func_005B4BFC(s32 *, void **);              /* extern */
M2C_UNK func_005B4C08(s128 **, s128 ***);           /* extern */
M2C_UNK func_005B4C60(s128 **, M2C_UNK *);          /* extern */
M2C_UNK func_005B4CA0(s32, M2C_UNK *, M2C_UNK);     /* extern */
M2C_UNK func_005B4FB4(void *, s128 ***, s128 ***);  /* extern */
M2C_UNK func_005B5230(s128 **, s128 **, s32, s32);  /* extern */
M2C_UNK func_005B62E0(void *);                      /* extern */
M2C_UNK func_005B6578(void *, M2C_UNK);             /* extern */
M2C_UNK func_005B6888(s128 **);                     /* extern */
M2C_UNK func_005B6A38(void *);                      /* extern */
M2C_UNK func_00626C68(s128 **);                     /* extern */
M2C_UNK func_00626C70(s128 *);                      /* extern */
M2C_UNK func_00626D48(void *, s128 *);              /* extern */
M2C_UNK func_00626FB0(s128 **, s128 **);            /* extern */
M2C_UNK func_00627128(s128 **, s128 *, s128 *);     /* extern */
M2C_UNK func_006271F8(s128 **);                     /* extern */
M2C_UNK func_00627248(s32, s128 *, u32);            /* extern */
M2C_UNK func_00627718(s128 **, s128 **);            /* extern */
s32 func_00627C68(s128 **, s128 *, M2C_UNK, s32);   /* extern */
s32 func_00627E60(s128 **, s128 **);                /* extern */
M2C_UNK func_00627FC0(void *, s128 *);              /* extern */
void *malloc(M2C_UNK);                              /* extern */
s32 memcmp(s128 *, s128 *, u32);                    /* extern */
M2C_UNK memcpy(s128 *, s128 *, u32);                /* extern */
M2C_UNK memmove(s128 *, s128 *, u32);               /* extern */
M2C_UNK printf(M2C_UNK *, s32, s32, u8);            /* extern */
s32 sceDeci2Open(M2C_UNK, M2C_UNK *, M2C_UNK *);    /* extern */
M2C_UNK sprintf(s128 *, M2C_UNK *, s32, s128, s128); /* extern */
u32 strlen(s128 *);                                 /* extern */
s32 strncmp(s8 *, M2C_UNK *, M2C_UNK);              /* extern */
void func_0034CFC8(void *arg0, s32 arg1);           /* static */
void func_00355A50(s128 *arg0, M2C_UNK, f32);       /* static */
void func_003560F4(void *arg0, s32 arg1);           /* static */
void func_00359378(s128 **arg0);                    /* static */
void func_0035AB88(s128 *arg0, s8 *arg1);           /* static */
void func_0035FE34(s128 **);                        /* static */
s32 func_00360554(s128 **arg0, s128 *arg1, s128 *arg2, s32 arg3); /* static */
void func_00361AD4(s128 **arg0);                    /* static */
s32 func_00362178(s128 *arg0);                      /* static */
extern s32 D_00635478;
extern f32 D_00635484;
extern f32 D_00635488;
extern u8 D_006354D0;
extern s32 D_00647A60;
extern M2C_UNK D_00649910;
extern f32 D_00697004;
extern M2C_UNK D_00697C40;
extern s32 D_00697CF0;
extern s32 D_00697CF8;
extern void *D_00697D28;
extern s32 D_00697D40;
extern s32 D_00697D44;
extern s32 D_00697D4C;
extern u8 D_00697D70;
extern s128 **D_00697F10;
extern s32 D_00697F34;
extern s32 D_00697F8C;
extern void *D_00698020;
extern s32 D_006981A8;
extern M2C_UNK D_00698E48;
extern s128 D_006AD860;
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B3A68;
extern M2C_UNK D_006B3AB8;
extern s128 D_006B3B38;
extern M2C_UNK D_006B3C10;
extern M2C_UNK D_006B3C58;
extern M2C_UNK D_006B3D28;
extern M2C_UNK D_006B3D70;
extern s128 D_006B3DC8;
extern s128 D_006B3DF0;
extern s128 D_006B3E18;
extern s128 D_006B3E40;
extern s128 D_006B3E58;
extern s128 D_006B3E70;
extern s128 D_006B3E88;
extern s128 D_006B3EA0;
extern s128 **D_006B3EB0;
extern M2C_UNK D_006B3EC0;
extern M2C_UNK D_006B3EF8;
extern M2C_UNK D_00712960;
extern M2C_UNK D_00712A28;
extern f32 D_00712A34;
extern f32 D_00712A38;
extern f32 D_00712A3C;
extern s128 D_00712A50;
extern M2C_UNK D_00712A68;
extern f32 D_00712A6C;
extern f32 D_00712A70;
extern f32 D_00712A74;
extern f32 D_00712A7C;
extern f32 D_00712A80;
extern s128 D_00712B30;
extern s32 D_00712B40;
extern f32 D_00712B54;
extern f32 D_00712B58;
extern f32 D_00712B5C;
extern s32 D_00712BA8;
extern s32 D_00712BB0;
extern s32 D_00712BB8;
extern f32 D_00712BC0;
extern M2C_UNK D_00712D10;
extern f32 D_00712D24;
extern f32 D_00712D28;
extern f32 D_00712D2C;
extern f32 D_00712D30;
extern f32 D_00712D38;
extern f32 D_00712D3C;
extern f32 D_00712D40;
extern f32 D_00712D44;
extern f32 D_00712D48;
extern f32 D_00712D4C;
extern f32 D_00712D50;
extern f32 D_00712D54;
extern f32 D_00712EB0;
extern f32 D_00712EB4;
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
extern f32 D_00712FD4;
extern f32 D_00712FD8;
extern f32 D_00712FDC;
extern f32 D_00712FE4;
extern f32 D_00713010;
extern f32 D_00713014;
extern f32 D_00713018;
extern f32 D_0071301C;
extern M2C_UNK D_007131B0;
extern M2C_UNK D_007131D8;
extern M2C_UNK D_00713210;
extern M2C_UNK32 D_0071324C;
extern f32 D_00713378;
extern s128 D_007133D0;
extern f32 D_0071341C;
extern f32 D_00713420;
extern f32 D_00713424;
extern f32 D_00713428;
extern f32 D_0071342C;
extern f32 D_00713430;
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
extern f32 D_00713680;
extern f32 D_00713684;
extern f32 D_00713688;
extern f32 D_0071368C;
extern f32 D_007136AC;
extern f32 D_007136B8;
extern f32 D_007136BC;
extern f32 D_007136C4;
extern f32 D_007136D0;
extern f32 D_007136E8;
extern M2C_UNK D_00713710;
extern s8 D_00713730;
extern s8 D_00713740;
extern f32 D_00713754;
extern s128 D_00713838;
extern M2C_UNK D_00713840;
extern M2C_UNK D_00713850;
extern s128 D_007138C0;
extern s128 D_007138C8;
extern s128 D_007138D0;
extern s128 D_007138D8;
extern s128 D_007138E0;
extern M2C_UNK D_00713970;
extern M2C_UNK D_00713988;
extern f32 D_00713A24;
extern f32 D_00713A28;
extern f32 D_00713A2C;
extern f32 D_00713A30;
extern f32 D_00713A34;
extern f32 D_00713A38;
extern f32 D_00713A3C;
extern M2C_UNK D_00713A58;
extern M2C_UNK D_00713A60;
extern M2C_UNK D_00713BF0;
extern M2C_UNK D_00713C08;
extern M2C_UNK D_00713C48;
extern s8 D_00713C80;
extern M2C_UNK32 D_00713C98;
extern M2C_UNK32 D_00713C9C;
extern f32 D_00713D74;
extern s128 D_00713D88;
extern M2C_UNK D_00713E08;
extern M2C_UNK D_00713E18;
extern M2C_UNK D_00713F80;
extern s128 D_00713F88;
extern s128 D_00713F90;
extern M2C_UNK D_00713FC0;
extern s8 D_00713FC8;
extern M2C_UNK D_00713FF0;
extern M2C_UNK D_007140C0;
extern M2C_UNK D_007140E0;
extern M2C_UNK D_00714130;
extern s128 D_007141D8;
extern s128 D_007141F8;
extern M2C_UNK D_00714218;
extern M2C_UNK D_00714580;
extern s8 D_007145B0;
extern f32 D_007145BC;
extern u32 D_0072BFB0;
extern u8 D_0072BFB4;
extern s8 D_0072D540;
extern M2C_UNK D_00742308;
extern M2C_UNK D_00742C48;
extern s32 D_00742C68;
extern void *D_00744CD0;
extern M2C_UNK D_007728C0;
extern M2C_UNK D_00772900;
extern M2C_UNK func_003317FC;
extern M2C_UNK func_00331860;
extern M2C_UNK func_0035F418;
extern M2C_UNK func_0057F63C;
extern M2C_UNK func_0057F658;
/*
Decompilation failure in function func_00357804:
Found jr instruction at _chunk_477.s line 4027, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_0035DF30:
Found jr instruction at _chunk_477.s line 6454, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_0035E27C:
Found jr instruction at _chunk_477.s line 6572, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_0036356C:
Found jr instruction at _chunk_477.s line 7784, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/


void func_0035B62C(s128 ***arg0)
{
  u8 sp[0x20];
  s128 **temp_v0;
  temp_v0 = func_0041B800(0x20);
  *((s128 **) (((s8 *) temp_v0) + 0)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 4)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 8)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x10)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x14)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x18)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x1C)) = 0;
  *arg0 = temp_v0;
}
