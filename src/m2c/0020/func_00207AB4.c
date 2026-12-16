#include "common.h"
#include "m2c_macros.h"

M2C_UNK LoadExecPS2(s32, s32, s32);                 /* extern */
f32 cosf(f32);                                      /* extern */
M2C_UNK free(M2C_UNK *);                            /* extern */
M2C_UNK *func_00159C20();                           /* extern */
M2C_UNK func_0015C07C(s32, M2C_UNK *);              /* extern */
M2C_UNK func_0015C098(s32, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_0015C0B4(s32, M2C_UNK *);              /* extern */
s32 func_0015C180(s32);                             /* extern */
M2C_UNK func_0015C19C(s32, s32);                    /* extern */
s32 func_0015C1E8();                                /* extern */
u8 *func_0015DA88();                                /* extern */
M2C_UNK func_0015DAD0(void *, M2C_UNK);             /* extern */
M2C_UNK func_0015DAD8(void *, M2C_UNK, M2C_UNK, u8); /* extern */
M2C_UNK func_0015DAE0(void *, M2C_UNK);             /* extern */
M2C_UNK func_0015DAE8(void *, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_0015DB9C(M2C_UNK *);                   /* extern */
M2C_UNK func_0015DC24(M2C_UNK *);                   /* extern */
M2C_UNK func_0015DC68(M2C_UNK *, void *, M2C_UNK *, void *); /* extern */
s32 func_001DD6B0();                                /* extern */
M2C_UNK func_001DD930(M2C_UNK **, void *, s32, M2C_UNK); /* extern */
M2C_UNK func_001E2194(s32, M2C_UNK *);              /* extern */
M2C_UNK func_001E2658(s32, f32, f32);               /* extern */
M2C_UNK func_001E2664(s32, M2C_UNK, M2C_UNK, M2C_UNK, f32); /* extern */
M2C_UNK func_001E26AC(s32, f32, f32);               /* extern */
M2C_UNK func_001E825C(s32, s32, s32, M2C_UNK);      /* extern */
void *func_001E96BC(u16);                             /* extern */
M2C_UNK func_001EEC78(M2C_UNK *);                   /* extern */
s32 func_001EEE34(M2C_UNK **);                      /* extern */
M2C_UNK func_001EF084(M2C_UNK **, s32);             /* extern */
M2C_UNK func_001EF424(s32);                         /* extern */
s32 func_001EF4CC(s32, M2C_UNK **);                 /* extern */
M2C_UNK func_001EF664(M2C_UNK *, void *);           /* extern */
M2C_UNK func_001EF708(s32, M2C_UNK *);              /* extern */
s32 func_001EF938(M2C_UNK *, M2C_UNK **);           /* extern */
s32 func_001EFA94(s32, M2C_UNK **);                 /* extern */
s32 func_001EFC10();                                /* extern */
M2C_UNK func_001EFCE0(M2C_UNK *);                   /* extern */
M2C_UNK func_001F00E4(M2C_UNK *);                   /* extern */
M2C_UNK func_001F0268(M2C_UNK *);                   /* extern */
M2C_UNK func_001F0430(M2C_UNK **, s32);             /* extern */
M2C_UNK func_001F04C4(M2C_UNK **, M2C_UNK *, s32);  /* extern */
M2C_UNK func_001F13AC(s32);                         /* extern */
M2C_UNK func_001F23F0(s32, s32);                    /* extern */
M2C_UNK func_001F2414(M2C_UNK **);                  /* extern */
s32 func_001F6EAC(s32, s32);                        /* extern */
f32 func_001F6FCC(s32, s32, f32);                   /* extern */
f32 func_001F7094(s32, s32, f32);                   /* extern */
f32 func_001F715C(s32, s32, f32);                   /* extern */
s32 func_001F7224(s32, f32, f32, f32);              /* extern */
M2C_UNK func_001F792C(void *);                      /* extern */
M2C_UNK func_001F7964(void *, s32);                 /* extern */
s32 func_001F7A34(void *);                          /* extern */
s32 func_001F7B28(void *);                          /* extern */
M2C_UNK func_001FEE18(void *, s32, void *, s32);    /* extern */
s32 func_0020299C();                                /* extern */
s32 func_002029AC();                                /* extern */
s32 func_00202A8C(void *);                          /* extern */
M2C_UNK func_002038A8();                            /* extern */
M2C_UNK func_00203B60();                            /* extern */
M2C_UNK func_00203D90();                            /* extern */
M2C_UNK func_00208734();                            /* extern */
M2C_UNK func_002090D4();                            /* extern */
M2C_UNK func_0020A4CC();                            /* extern */
s32 func_0020BA78();                                /* extern */
void *func_0020BA94();                              /* extern */
void *func_0020BAAC(s32);                           /* extern */
s32 func_0020BB7C(s32);                             /* extern */
M2C_UNK func_0020BD78(void *, M2C_UNK, M2C_UNK);    /* extern */
M2C_UNK func_0021AA74(s32);                         /* extern */
M2C_UNK func_002465D0(void *);                      /* extern */
M2C_UNK func_002478EC(M2C_UNK *);                   /* extern */
M2C_UNK func_00247918(M2C_UNK *, M2C_UNK, s32, M2C_UNK); /* extern */
M2C_UNK func_00247D3C(M2C_UNK *, M2C_UNK, s128, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_0024B820(M2C_UNK *, s32);              /* extern */
M2C_UNK func_0024B828(M2C_UNK *);                   /* extern */
M2C_UNK func_0024DA28(M2C_UNK *);                   /* extern */
M2C_UNK func_0024DAC0(M2C_UNK *);                   /* extern */
s32 func_0024DBAC(M2C_UNK *);                       /* extern */
s32 func_0024DBD0(M2C_UNK *);                       /* extern */
s32 func_0024DBEC(M2C_UNK *);                       /* extern */
M2C_UNK func_0024DC54(M2C_UNK *);                   /* extern */
s32 func_0024DC68(M2C_UNK *);                       /* extern */
s32 func_0024DC84(M2C_UNK *, M2C_UNK *);            /* extern */
s32 func_0024DC9C(M2C_UNK *, M2C_UNK *);            /* extern */
M2C_UNK func_00252BC4(s32, M2C_UNK *, M2C_UNK *, M2C_UNK *); /* extern */
s32 func_00252E1C();                                /* extern */
s32 func_002540C0(s32);                             /* extern */
M2C_UNK *func_002559A0();                           /* extern */
M2C_UNK func_00256CD0(void *);                      /* extern */
M2C_UNK func_00256D2C(void *);                      /* extern */
M2C_UNK func_00256DA4(void *, M2C_UNK, s32, M2C_UNK); /* extern */
M2C_UNK func_00256EE0(void *, M2C_UNK, s32);        /* extern */
void *func_00256F00(void *);                        /* extern */
M2C_UNK func_00256F90(void *, M2C_UNK, s32, s8);    /* extern */
s32 func_00257058(void *);                          /* extern */
s8 func_00257080(void *, M2C_UNK, M2C_UNK);         /* extern */
M2C_UNK func_00257C78(void *);                      /* extern */
M2C_UNK func_00257D1C(void *);                      /* extern */
M2C_UNK func_002580AC(void *);                      /* extern */
M2C_UNK func_00258758(s32, M2C_UNK);                /* extern */
s32 func_0025B1E0(s32);                             /* extern */
M2C_UNK func_0025B284(s32, M2C_UNK);                /* extern */
M2C_UNK func_0025B550();                            /* extern */
M2C_UNK func_0025B5F0(void *);                      /* extern */
s32 func_00271764();                                /* extern */
M2C_UNK func_0027242C(void *, M2C_UNK *, s32);      /* extern */
M2C_UNK func_002801EC(s32, s32);                    /* extern */
M2C_UNK func_00288498(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
M2C_UNK func_00288530(M2C_UNK);                     /* extern */
M2C_UNK func_002885D8(M2C_UNK, M2C_UNK *);          /* extern */
s32 func_00288684(s32, M2C_UNK *, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32); /* extern */
void *func_002886C0(s32);                           /* extern */
M2C_UNK func_002889A8(void *, f32, f32, f32, f32);  /* extern */
M2C_UNK func_00288AB0(void *, s32, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00288BD4(void *, s32, M2C_UNK);        /* extern */
s32 func_0028A31C();                                /* extern */
s32 func_0028A4B0(s32, s32);                        /* extern */
M2C_UNK func_0028A4DC(s32, s32);                    /* extern */
s32 func_0028A508(s32, M2C_UNK *);                  /* extern */
M2C_UNK func_0028E6A4(void *);                      /* extern */
M2C_UNK func_0028E700(void *);                      /* extern */
M2C_UNK func_0028EA44(void *);                      /* extern */
void *func_00290F68(void *);                        /* extern */
void *func_0032180C();                              /* extern */
M2C_UNK func_00322C28(M2C_UNK *);                   /* extern */
M2C_UNK func_00322D60();                            /* extern */
M2C_UNK func_003583F0(M2C_UNK **, M2C_UNK **);      /* extern */
M2C_UNK func_00359024(M2C_UNK **);                  /* extern */
M2C_UNK func_003590A8();                            /* extern */
void *func_00359E74(s128 *, M2C_UNK);               /* extern */
void *func_00359F44(s128 *, s32);                   /* extern */
M2C_UNK func_0035AB88(s128 *, s32);                 /* extern */
M2C_UNK func_0035E4AC(s32);                         /* extern */
M2C_UNK func_0035E678(s32, f32);                    /* extern */
s32 func_00362B2C(void *, M2C_UNK);                 /* extern */
M2C_UNK func_00362C1C(s32);                         /* extern */
M2C_UNK func_00362C94(s32);                         /* extern */
M2C_UNK func_00362CD4(s32);                         /* extern */
M2C_UNK func_00362D14(s32, M2C_UNK);                /* extern */
M2C_UNK func_00362DA4(s32, f32);                    /* extern */
M2C_UNK func_00363028(s32);                         /* extern */
s32 func_00363924();                                /* extern */
M2C_UNK func_003679A4(s32, f32, f32);               /* extern */
s32 func_00368354();                                /* extern */
M2C_UNK func_003695E4(s32);                         /* extern */
M2C_UNK func_0036C308(void *, M2C_UNK *);           /* extern */
M2C_UNK func_0036C3B4(void *, s32, s32, M2C_UNK);   /* extern */
M2C_UNK func_0036CD2C(s32 *);                       /* extern */
M2C_UNK func_0036CD6C(s32 *);                       /* extern */
M2C_UNK func_0036CD84(s32 *, s32, s32, s32);        /* extern */
M2C_UNK func_0036CE20(s32 *, M2C_UNK *, s64 *);     /* extern */
M2C_UNK func_0036CEEC(void *, s32 *, M2C_UNK *);    /* extern */
f32 func_0036DA14(f32);                             /* extern */
f32 func_0036DBF4(f32);                             /* extern */
M2C_UNK *func_003704E8(s32);                        /* extern */
s32 func_0037052C(s32);                             /* extern */
M2C_UNK func_00370560(s32, M2C_UNK *);              /* extern */
s32 func_003705AC();                                /* extern */
M2C_UNK func_003714A0(void *, s32, s128 *);         /* extern */
M2C_UNK func_0037C3B0();                            /* extern */
s32 func_0038AA78(M2C_UNK *, M2C_UNK);              /* extern */
M2C_UNK func_003CEF80(s32, s32, M2C_UNK *, M2C_UNK *, s32, s32); /* extern */
M2C_UNK func_004159F8(M2C_UNK *);                   /* extern */
M2C_UNK func_0041A3B0(M2C_UNK ***);                 /* extern */
M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
f32 func_0041D640(M2C_UNK, f32, s128 *, s32, s128 *, s32, s128 *, s32, s128 *, s32, s128 *, s32, s128 *, s32, s128 *, s32, s128 *, s32); /* extern */
s32 func_0042A468(s8);                              /* extern */
M2C_UNK func_0042BDA0(void *, M2C_UNK, M2C_UNK *, s32); /* extern */
M2C_UNK func_0042EE98(s8);                          /* extern */
M2C_UNK func_00441F40(s128 *, s128, s128);          /* extern */
M2C_UNK func_00441F70(s128 *, s128 *, s128 *);      /* extern */
s128 func_0044BD3C(f32, M2C_UNK, f32, M2C_UNK);     /* extern */
s128 func_0044BD80(M2C_UNK, M2C_UNK, s32, s128 *, s32, s128 *, s32, s128 *, s32, s128 *, s32); /* extern */
s32 func_0044BDD8(s128, s128);                      /* extern */
M2C_UNK func_0044C3C8(M2C_UNK, f32);                /* extern */
M2C_UNK *func_0044E420(M2C_UNK);                    /* extern */
M2C_UNK func_0049BF08(M2C_UNK **, M2C_UNK **, M2C_UNK **); /* extern */
M2C_UNK func_0049C148(M2C_UNK **);                  /* extern */
M2C_UNK func_0049FEAC(void *, M2C_UNK **, M2C_UNK **); /* extern */
M2C_UNK func_004C5A28(void *, M2C_UNK **);          /* extern */
M2C_UNK func_004CEF88(s32, s32);                    /* extern */
M2C_UNK func_004CF00C(void *, M2C_UNK ***, M2C_UNK, M2C_UNK *); /* extern */
M2C_UNK func_004CF090(M2C_UNK **);                  /* extern */
M2C_UNK func_004CF474(M2C_UNK ***);                 /* extern */
M2C_UNK func_004CF5C8(M2C_UNK ***);                 /* extern */
M2C_UNK func_004CF654(M2C_UNK ***);                 /* extern */
M2C_UNK func_004CF918(M2C_UNK *, M2C_UNK ***, void *); /* extern */
M2C_UNK func_004CFA74(M2C_UNK ***);                 /* extern */
M2C_UNK func_004CFCC8(void *, M2C_UNK ***);         /* extern */
M2C_UNK func_004D0154(void *);                      /* extern */
M2C_UNK func_004D0F84(void *, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_004D10A8(void *, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_004D1180(void *, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_004D1258(void *, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_004D2F28(void *, s32);                 /* extern */
M2C_UNK func_004D2F64(void *);                      /* extern */
M2C_UNK func_004D6118(M2C_UNK *);                   /* extern */
s32 func_004D9EB4(M2C_UNK *, M2C_UNK);              /* extern */
M2C_UNK func_004D9FC8(void *);                      /* extern */
M2C_UNK func_00626C68(M2C_UNK **);                  /* extern */
M2C_UNK func_00626C70(M2C_UNK *);                   /* extern */
M2C_UNK func_00626C88(void **);                     /* extern */
M2C_UNK func_00626D48(void *, M2C_UNK *);           /* extern */
M2C_UNK func_00626D78(M2C_UNK **, M2C_UNK, s32, M2C_UNK); /* extern */
M2C_UNK func_00626EF0(s8 **);                       /* extern */
M2C_UNK func_00626F38(M2C_UNK **, void *, M2C_UNK *); /* extern */
M2C_UNK func_00626FB0(M2C_UNK **, M2C_UNK **);      /* extern */
M2C_UNK func_00627128(M2C_UNK **, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_00627248(M2C_UNK **, M2C_UNK *, s32);  /* extern */
M2C_UNK func_00627600(M2C_UNK **, M2C_UNK *, s32);  /* extern */
M2C_UNK func_00627718(M2C_UNK **, M2C_UNK **);      /* extern */
M2C_UNK func_00627A78(M2C_UNK **, void *, void *, M2C_UNK); /* extern */
M2C_UNK func_00627FC0(void *, M2C_UNK *);           /* extern */
M2C_UNK memcpy(s32, s32, s32);                      /* extern */
M2C_UNK memmove(M2C_UNK ****, void *, s32);         /* extern */
f32 sinf(f32);                                      /* extern */
M2C_UNK sprintf(M2C_UNK *, M2C_UNK *, s32);         /* extern */
s32 strcmp(s32, s32);                               /* extern */
s32 strlen(M2C_UNK *, M2C_UNK, M2C_UNK);            /* extern */
void func_001EF33C(M2C_UNK ***arg0);                /* static */
s32 func_001EF898(void *arg0, M2C_UNK *arg1);       /* static */
void func_001EFDB4(M2C_UNK *arg0, s32 arg1);        /* static */
M2C_UNK func_001F0328(s32);                         /* static */
void func_00203A74();                               /* static */
extern s32 D_00635268;
extern f32 D_00635488;
extern s32 D_006354CC;
extern u8 D_006354D0;
extern u8 D_006354FB;
extern M2C_UNK D_0063F980;
extern s32 D_0063F9B8;
extern M2C_UNK D_00646540;
extern s32 D_00646544;
extern s32 D_006465D0;
extern s32 D_006465D8;
extern s32 *D_006477E8;
extern s8 D_006478CC;
extern void *D_006478D0;
extern void **D_006478E0;
extern M2C_UNK D_006478F0;
extern s32 D_00647920;
extern s32 D_00647924;
extern s32 D_00647928;
extern s32 D_0064792C;
extern s8 D_00647930;
extern s32 D_00647934;
extern s32 D_00647938;
extern s32 D_00647940;
extern s32 D_0064943C;
extern M2C_UNK D_006496F8;
extern s32 D_006496FC;
extern s32 D_00649710;
extern s32 D_00649DC4;
extern s32 D_006981A8;
extern s32 D_006981D0;
extern M2C_UNK D_00699D38;
extern M2C_UNK D_006A5B78;
extern M2C_UNK *D_006AD6A8;
extern M2C_UNK *D_006AD6C0;
extern M2C_UNK *D_006AD730;
extern M2C_UNK *D_006AD780;
extern M2C_UNK *D_006AD7B8;
extern M2C_UNK *D_006AD7F0;
extern M2C_UNK *D_006AD828;
extern M2C_UNK D_006AD8A8;
extern M2C_UNK D_006AD8B8;
extern M2C_UNK D_006AD8C8;
extern M2C_UNK D_006AD8D8;
extern M2C_UNK D_006AD908;
extern M2C_UNK *D_006AD980;
extern M2C_UNK *D_006ADA10;
extern M2C_UNK D_006ADAE0;
extern M2C_UNK D_006DC3D0;
extern M2C_UNK D_006DC3D8;
extern M2C_UNK D_006DC3E0;
extern M2C_UNK D_006DC3E8;
extern M2C_UNK D_006DC440;
extern M2C_UNK D_006DC448;
extern M2C_UNK D_006DC458;
extern M2C_UNK D_006DC460;
extern M2C_UNK D_006DC468;
extern M2C_UNK D_006DC478;
extern M2C_UNK D_006DC4B8;
extern M2C_UNK D_006DC4D0;
extern M2C_UNK D_006DC520;
extern f32 D_006DC524;
extern f32 D_006DC528;
extern M2C_UNK D_006DC610;
extern M2C_UNK D_006DC658;
extern M2C_UNK D_006DC660;
extern M2C_UNK D_006DC668;
extern M2C_UNK D_006DC670;
extern M2C_UNK D_006DC820;
extern M2C_UNK D_006DCAC8;
extern M2C_UNK D_006DCC80;
extern M2C_UNK D_006DCFE8;
extern f32 D_006DCFF0;
extern f32 D_006DCFF4;
extern f32 D_006DCFF8;
extern f32 D_006DCFFC;
extern f32 D_006DD000;
extern f32 D_006DD05C;
extern f32 D_006DD060;
extern M2C_UNK D_006DD098;
extern M2C_UNK D_006DD648;
extern M2C_UNK D_006DDAA8;
extern f32 D_006DDE08;
extern f32 D_006DDE0C;
extern f32 D_006DDE10;
extern f32 D_006DDE14;
extern f32 D_006DDE18;
extern M2C_UNK D_006DE050;
extern f32 D_006DE080;
extern f32 D_006DE08C;
extern f32 D_006DE090;
extern M2C_UNK D_006DE0A0;
extern f32 D_006DE0C0;
extern f32 D_006DE0C4;
extern f32 D_006DE0C8;
extern f32 D_006DE0D8;
extern f32 D_006DE0DC;
extern f32 D_006DE0E8;
extern M2C_UNK D_006DE100;
extern M2C_UNK D_006DE120;
extern M2C_UNK D_006DE130;
extern M2C_UNK D_006DE150;
extern M2C_UNK D_006DE158;
extern M2C_UNK D_006DE170;
extern M2C_UNK D_006DE180;
extern M2C_UNK D_006DE7A8;
extern M2C_UNK D_006DE858;
extern M2C_UNK D_006DEDA0;
extern f32 D_006DEDA8;
extern M2C_UNK D_006DEE10;
extern M2C_UNK D_006DEED0;
extern M2C_UNK D_006DEF10;
extern s128 D_006DEF50;
extern s128 D_006DEF70;
extern M2C_UNK D_006DEFF0;
extern M2C_UNK D_006DF010;
extern M2C_UNK D_006DFAA0;
extern M2C_UNK D_006DFBE0;
extern M2C_UNK D_006DFBF0;
extern M2C_UNK D_006DFBF8;
extern M2C_UNK D_006DFC70;
extern f32 D_006DFC8C;
extern f32 D_006DFC90;
extern f32 D_006DFDB0;
extern f32 D_006DFDB4;
extern f32 D_006DFDB8;
extern f32 D_006DFDBC;
extern f32 D_006DFDC0;
extern u8 D_0072BFB4;
extern s8 D_0072C6C8;
extern M2C_UNK D_0072C6E0;
extern s8 D_0072D3C8;
extern s8 D_0072D3D8;
extern M2C_UNK D_0073A1E0;
extern s32 D_0073A1E4;
extern M2C_UNK D_0073A1F0;
extern s8 D_0073B210;
extern M2C_UNK D_0073B220;
extern M2C_UNK D_0073B3C8;
extern M2C_UNK D_0073B3E0;
extern s128 D_0073B400;
extern s128 D_0073B420;
extern s128 D_0073B440;
extern M2C_UNK D_00772030;
extern M2C_UNK D_00772110;
extern M2C_UNK D_00772900;
/*
Decompilation failure in function func_001F0328:
Found jr instruction at _chunk_522.s line 793, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_001F36F4:
Found jr instruction at _chunk_522.s line 2293, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_001F8334:
Found jr instruction at _chunk_522.s line 3344, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_001FE970:
Found jr instruction at _chunk_522.s line 4147, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/


void *func_00207AB4(s32 arg0, s32 arg1)
{
  M2C_UNK **temp_v0;
  unsigned char new_var;
  new_var = (s8) (arg1 & 0xFF);
  temp_v0 = func_0041B800(0xC);
  *((s32 *) (((s8 *) temp_v0) + 4)) = arg0;
  *((s8 *) (((s8 *) temp_v0) + 8)) = new_var;
  *((M2C_UNK **) (((s8 *) temp_v0) + 0)) = &D_006ADA10;
    return temp_v0;
}
