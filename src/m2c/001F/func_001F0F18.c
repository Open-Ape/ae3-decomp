#include "common.h"
#include "m2c_macros.h"

M2C_UNK LoadExecPS2(s32, s32, s128 *);              /* extern */
s32 dpsub(s32, s32);                                /* extern */
M2C_UNK dptofp(s32);                                /* extern */
s32 dptoli(s32);                                    /* extern */
s32 fptodp(f32);                                    /* extern */
M2C_UNK func_0015C07C(s32, M2C_UNK **);             /* extern */
M2C_UNK func_0015C098(s32, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_0015C0B4(s32, M2C_UNK *);              /* extern */
M2C_UNK func_0015C19C(s32, M2C_UNK *);              /* extern */
s32 func_0015C1E8(M2C_UNK *);                       /* extern */
u8 *func_0015DA88();                                /* extern */
M2C_UNK func_0015DAD8(void *, s32, s32, u8);        /* extern */
M2C_UNK func_0015DB9C(M2C_UNK *);                   /* extern */
M2C_UNK func_0015DC24(s32);                         /* extern */
M2C_UNK func_0015DC68(M2C_UNK *, M2C_UNK **, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_001DE4FC();                            /* extern */
M2C_UNK func_001DF98C(M2C_UNK, u16 *, u16 *);       /* extern */
M2C_UNK func_001DFB80(s32);                         /* extern */
s32 func_001DFC2C();                                /* extern */
M2C_UNK func_001E23BC(s32);                         /* extern */
M2C_UNK func_001E2658(s64, f32, f32);               /* extern */
M2C_UNK func_001E2664(s64, M2C_UNK, M2C_UNK, M2C_UNK, f32); /* extern */
M2C_UNK func_001E26AC(s64, f32, f32);               /* extern */
M2C_UNK func_001E3B9C(M2C_UNK *, s128 *);           /* extern */
M2C_UNK func_001E3CE4(M2C_UNK *, s128 *);           /* extern */
M2C_UNK func_001E3F58(M2C_UNK **, M2C_UNK);         /* extern */
M2C_UNK func_001E438C(M2C_UNK **, M2C_UNK **, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_001E4D54(M2C_UNK **, s32);             /* extern */
M2C_UNK func_001E5DBC(void *, M2C_UNK);             /* extern */
M2C_UNK func_001E7088(void *);                      /* extern */
M2C_UNK func_001E71D0(void *);                      /* extern */
M2C_UNK func_001E744C(M2C_UNK **, M2C_UNK);         /* extern */
M2C_UNK func_001E7490(M2C_UNK **, M2C_UNK);         /* extern */
M2C_UNK func_001E7578(void *);                      /* extern */
M2C_UNK func_001E7708(M2C_UNK **, M2C_UNK);         /* extern */
M2C_UNK func_001E79C4();                            /* extern */
s32 func_001E7B80(M2C_UNK **, M2C_UNK *);           /* extern */
void *func_001E7C60(M2C_UNK **, M2C_UNK **, M2C_UNK); /* extern */
M2C_UNK func_001E825C(u8 *, s32, void *, M2C_UNK);  /* extern */
s32 func_001E8BE8(M2C_UNK *, M2C_UNK *, s128 *);    /* extern */
M2C_UNK **func_001E8D68(M2C_UNK *, M2C_UNK *, s32); /* extern */
void *func_001E96BC(u16);                             /* extern */
M2C_UNK func_001E96E8();                            /* extern */
M2C_UNK func_001E98D0();                            /* extern */
M2C_UNK func_001E9CE8();                            /* extern */
M2C_UNK func_001E9DFC();                            /* extern */
M2C_UNK func_001E9F40(M2C_UNK **, s128 *, s128 *);  /* extern */
M2C_UNK func_001EABC8(M2C_UNK **);                  /* extern */
M2C_UNK func_001EAC28();                            /* extern */
M2C_UNK func_001EAFEC(M2C_UNK *);                   /* extern */
M2C_UNK func_001EC550(M2C_UNK **);                  /* extern */
s32 func_001EE10C(s32, s32);                        /* extern */
M2C_UNK func_001EE308();                            /* extern */
M2C_UNK **func_001EEE34();                          /* extern */
M2C_UNK **func_001EEE40(M2C_UNK **);                /* extern */
M2C_UNK func_001EF084(M2C_UNK **, M2C_UNK **);      /* extern */
M2C_UNK func_001EF418(void *);                      /* extern */
M2C_UNK func_001EF424(M2C_UNK **);                  /* extern */
M2C_UNK func_001EF664(M2C_UNK **, M2C_UNK *);       /* extern */
M2C_UNK func_001EF708(M2C_UNK **, M2C_UNK *);       /* extern */
M2C_UNK **func_001EF76C(M2C_UNK **, M2C_UNK **);    /* extern */
s32 func_001EF938(s32, M2C_UNK **);                 /* extern */
M2C_UNK **func_001EFA94(M2C_UNK **, M2C_UNK **);    /* extern */
M2C_UNK func_001F0188(M2C_UNK **);                  /* extern */
M2C_UNK func_001F0430(M2C_UNK **, s32);             /* extern */
M2C_UNK func_001F04C4(M2C_UNK **, s128 *, u32);     /* extern */
s32 func_001F1210(s32);                             /* extern */
M2C_UNK func_001F13AC(s32);                         /* extern */
M2C_UNK func_001F23F0(s32, s32);                    /* extern */
M2C_UNK func_001F2414(M2C_UNK **);                  /* extern */
M2C_UNK func_001F28C4(void *, M2C_UNK **, M2C_UNK); /* extern */
s32 func_001F6F88(s32, void *);                     /* extern */
f32 func_001F6FCC(s32, s32, f32);                   /* extern */
f32 func_001F7094(s32, s32, f32);                   /* extern */
s32 func_001F7224(s32, f32, f32, f32);              /* extern */
M2C_UNK func_001F792C(void *);                      /* extern */
M2C_UNK func_001F7964(void *);                      /* extern */
s32 func_001F796C();                                /* extern */
M2C_UNK func_001F7A90(void *, s32, s32, s32);       /* extern */
s32 func_001F7B28(void *);                          /* extern */
s32 func_001F7C88(s32, s32);                        /* extern */
s32 func_002029AC();                                /* extern */
M2C_UNK func_002029C0(void *, void *);              /* extern */
s8 func_00202B78(void *);                           /* extern */
s32 func_00203E54();                                /* extern */
s8 *func_00207AB4(s32, M2C_UNK);                    /* extern */
s8 *func_00207CF4(s32, s32);                        /* extern */
s32 func_00207F78();                                /* extern */
M2C_UNK func_00208734();                            /* extern */
M2C_UNK func_00208CBC(M2C_UNK *);                   /* extern */
s32 func_0020BA78();                                /* extern */
s32 func_0020BA94();                                /* extern */
s32 func_0020BAAC(s32);                             /* extern */
M2C_UNK *func_0020BB7C(s32);                        /* extern */
M2C_UNK func_0021AA74(s32);                         /* extern */
M2C_UNK func_002465D0(void *);                      /* extern */
M2C_UNK func_0024B820(M2C_UNK *, s32);              /* extern */
M2C_UNK func_0024B828(M2C_UNK *);                   /* extern */
M2C_UNK func_0024DA28(M2C_UNK *);                   /* extern */
M2C_UNK func_0024DAC0(M2C_UNK *, s32);              /* extern */
s32 func_0024DBAC(M2C_UNK *);                       /* extern */
u8 *func_0024DBD0(M2C_UNK *);                       /* extern */
s32 func_0024DBEC(M2C_UNK *);                       /* extern */
M2C_UNK func_0024DC54(M2C_UNK *);                   /* extern */
s32 *func_0024DC68(M2C_UNK *);                      /* extern */
u8 *func_0024DC84(M2C_UNK *, void *);               /* extern */
s32 func_0024DC9C(M2C_UNK *, void *);               /* extern */
M2C_UNK func_00252BC4(u8 *, M2C_UNK *, M2C_UNK *, M2C_UNK *); /* extern */
u8 *func_00252E1C(s128, s128);                      /* extern */
s128 func_002540C0(s32);                            /* extern */
M2C_UNK *func_002559A0();                           /* extern */
M2C_UNK func_00256CD0(void *);                      /* extern */
M2C_UNK func_00256D2C(void *);                      /* extern */
M2C_UNK func_00257C78(void *);                      /* extern */
M2C_UNK func_00257D1C(M2C_UNK (***)(M2C_UNK));      /* extern */
M2C_UNK func_002580AC(M2C_UNK (***)(M2C_UNK));      /* extern */
M2C_UNK func_0025AD04(M2C_UNK **);                  /* extern */
M2C_UNK func_0025B1BC(M2C_UNK **, M2C_UNK *);       /* extern */
M2C_UNK func_0025B550();                            /* extern */
M2C_UNK func_0025B5F0(void *);                      /* extern */
M2C_UNK func_0025B9F4(void *, M2C_UNK **, M2C_UNK); /* extern */
s128 *func_0025C2FC(s32, s32, s32, s32 *);          /* extern */
M2C_UNK func_002801EC(s32, s32);                    /* extern */
M2C_UNK func_00288530(M2C_UNK);                     /* extern */
s32 func_00288684(s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32); /* extern */
void *func_002886C0(s32);                           /* extern */
M2C_UNK func_002889A8(void *, f32, f32, f32, f32);  /* extern */
M2C_UNK func_00288AB0(void *, s32, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00288BD4(void *, s32, M2C_UNK);        /* extern */
s32 func_0028A31C();                                /* extern */
s32 func_0028A508(s32, M2C_UNK *);                  /* extern */
M2C_UNK func_0028E6A4(s32);                         /* extern */
M2C_UNK func_0028E700(void *);                      /* extern */
M2C_UNK func_0028EA44(void *);                      /* extern */
s32 func_00290EC4(s32);                             /* extern */
void *func_00290F68(s32);                           /* extern */
M2C_UNK func_003583F0(M2C_UNK **, M2C_UNK **);      /* extern */
M2C_UNK func_00359024(M2C_UNK **);                  /* extern */
M2C_UNK func_003590A8();                            /* extern */
void *func_00359E74(s128 *, M2C_UNK);               /* extern */
void *func_00359F44(s128 *, s128);                  /* extern */
M2C_UNK func_0035AB88(s128 *, s128 *);              /* extern */
s32 func_0035E404(s32 *);                           /* extern */
M2C_UNK func_0035E474(s32);                         /* extern */
M2C_UNK func_0035E4AC(s32);                         /* extern */
M2C_UNK func_0035E638(s32, M2C_UNK);                /* extern */
M2C_UNK func_0035E678(s32, s32 *);                  /* extern */
M2C_UNK **func_00362B2C(void *, M2C_UNK);           /* extern */
M2C_UNK func_00362C1C(M2C_UNK **);                  /* extern */
M2C_UNK func_00362C94(M2C_UNK **);                  /* extern */
M2C_UNK func_00362CD4(s32);                         /* extern */
M2C_UNK func_00362D14(M2C_UNK **, M2C_UNK);         /* extern */
M2C_UNK func_00362D64(s32);                         /* extern */
M2C_UNK func_00362DA4(s32, f32);                    /* extern */
s32 func_00363924();                                /* extern */
M2C_UNK func_003679A4(s32, f32);                    /* extern */
M2C_UNK func_003695E4(s32);                         /* extern */
M2C_UNK func_0036CD2C(s32 *);                       /* extern */
M2C_UNK func_0036CD6C(u8 *);                        /* extern */
M2C_UNK func_0036CD84(s32 *, s32 *, u8 *, s32);     /* extern */
M2C_UNK func_0036CE20(u8 *, M2C_UNK *, s64 *);      /* extern */
M2C_UNK func_0036CEEC(void *, u8 *, M2C_UNK *);     /* extern */
f32 func_0036DA14(f32);                             /* extern */
f32 func_0036DBF4(f32);                             /* extern */
f32 func_0036F548(M2C_UNK *, M2C_UNK32, f32);       /* extern */
M2C_UNK **func_003704E8(M2C_UNK **, M2C_UNK **);    /* extern */
s32 func_0037052C(M2C_UNK **);                      /* extern */
M2C_UNK func_00370560(M2C_UNK **, M2C_UNK *);       /* extern */
M2C_UNK **func_003705AC();                          /* extern */
M2C_UNK func_0037C3B0();                            /* extern */
M2C_UNK func_003AFC08(M2C_UNK *, s32);              /* extern */
s64 func_003B11D0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32); /* extern */
M2C_UNK func_003B76D0(M2C_UNK *, s32);              /* extern */
s32 func_003B7A00(M2C_UNK *, M2C_UNK *);            /* extern */
M2C_UNK func_00415988(M2C_UNK *);                   /* extern */
M2C_UNK func_004159F8(M2C_UNK *);                   /* extern */
M2C_UNK func_0041A3B0(M2C_UNK *);                   /* extern */
M2C_UNK func_0041A3D8(void *);                      /* extern */
M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
s32 func_00423B08(f32);                             /* extern */
s32 func_00423E88(s32, s64);                        /* extern */
s32 func_0042A468(s8);                              /* extern */
M2C_UNK func_0042BDA0(void *, M2C_UNK, M2C_UNK *, s32); /* extern */
M2C_UNK func_0042EE98(s8);                          /* extern */
M2C_UNK func_00441F40(s128 *, s128, s128);          /* extern */
M2C_UNK func_00441F70(s128 *, s128 *, s128 *);      /* extern */
s128 func_0044BD3C(f32, M2C_UNK, f32, M2C_UNK);     /* extern */
s32 func_0044BDD8(s128, s128);                      /* extern */
M2C_UNK func_0044C3C8(M2C_UNK, f32);                /* extern */
M2C_UNK *func_0044E420(M2C_UNK);                    /* extern */
M2C_UNK func_0049BF08(M2C_UNK **, M2C_UNK **, M2C_UNK **); /* extern */
M2C_UNK func_0049C0A4(s128 **, s128 *, void *, s128 *); /* extern */
M2C_UNK func_0049C148(M2C_UNK **);                  /* extern */
M2C_UNK func_0049C150(void *);                      /* extern */
M2C_UNK func_004C59CC(u32, s32, M2C_UNK);           /* extern */
M2C_UNK func_004C5AFC(u32, s32);                    /* extern */
M2C_UNK func_004C9E10(void **, s32 *, void *);      /* extern */
M2C_UNK func_004C9E54(void **, s32 *, s32 **, u16 *); /* extern */
M2C_UNK func_004C9FAC(s32 *, s32 *, void *);        /* extern */
M2C_UNK func_004CB9B4(void *);                      /* extern */
M2C_UNK func_004CBEAC(s32 **, void **);             /* extern */
M2C_UNK func_004CC008(s32);                         /* extern */
M2C_UNK func_004CC8D4(M2C_UNK *, s32);              /* extern */
M2C_UNK func_004CCAA8(void *, void *, u32 *);       /* extern */
M2C_UNK func_004CCB14(void **, void *, u32 *);      /* extern */
M2C_UNK func_004CCB58(void **, void *, M2C_UNK *, u32 *); /* extern */
M2C_UNK func_004CD1D4(s32 *, s32);                  /* extern */
M2C_UNK func_004CD1DC(M2C_UNK *, void **);          /* extern */
M2C_UNK func_004CE020(s32, void *);                 /* extern */
M2C_UNK func_004CE0FC(M2C_UNK *);                   /* extern */
M2C_UNK func_004CE128(M2C_UNK *);                   /* extern */
M2C_UNK func_004CE618(s32 *, s32 *, void *, s16);   /* extern */
M2C_UNK ***func_004CEBD4(s32 *, void *);            /* extern */
M2C_UNK func_004CEC90(s32 *, s32);                  /* extern */
M2C_UNK func_004CF00C(void *, s32 **, M2C_UNK, s32); /* extern */
M2C_UNK func_004CF474(M2C_UNK *);                   /* extern */
M2C_UNK func_004CF5C8(M2C_UNK *);                   /* extern */
M2C_UNK func_004CF654(M2C_UNK *);                   /* extern */
M2C_UNK *func_004CF67C(M2C_UNK **, M2C_UNK ***);    /* extern */
M2C_UNK func_004CFA74(s64);                         /* extern */
M2C_UNK func_004CFB9C(s32, s32);                    /* extern */
M2C_UNK func_004CFCC8(void *, M2C_UNK ***);         /* extern */
M2C_UNK func_004D1180(void *, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_004D2AEC(void *, void *, M2C_UNK, s32); /* extern */
void *func_004D2D98(void *, s128, s128);            /* extern */
M2C_UNK func_004D6118(M2C_UNK *);                   /* extern */
M2C_UNK func_00626C68(M2C_UNK **);                  /* extern */
M2C_UNK func_00626C70(M2C_UNK **);                  /* extern */
M2C_UNK func_00626C88(void **);                     /* extern */
M2C_UNK func_00626D48(M2C_UNK *, M2C_UNK **);       /* extern */
M2C_UNK func_00626F40(M2C_UNK **);                  /* extern */
M2C_UNK func_00626FB0(M2C_UNK **, M2C_UNK **);      /* extern */
M2C_UNK func_00627128(M2C_UNK **, M2C_UNK **, M2C_UNK **, s128, s128); /* extern */
M2C_UNK func_00627248(M2C_UNK **, s128 *, u32);     /* extern */
M2C_UNK func_00627550(M2C_UNK **, M2C_UNK **);      /* extern */
M2C_UNK func_00627600(M2C_UNK **, u32, u32);        /* extern */
M2C_UNK func_00627718(u32, M2C_UNK **);             /* extern */
M2C_UNK func_00627A78(void **, void *, void *, M2C_UNK); /* extern */
s32 func_00627C68(M2C_UNK **, s128 *, M2C_UNK, u32); /* extern */
M2C_UNK func_00627FC0(void *, M2C_UNK **);          /* extern */
s32 litodp(s32);                                    /* extern */
M2C_UNK memcpy(s128 *, s128 *, u32);                /* extern */
M2C_UNK memmove(s128 *, s128 *, u32);               /* extern */
M2C_UNK sprintf(M2C_UNK *, M2C_UNK *, s32);         /* extern */
M2C_UNK strcat(M2C_UNK *, M2C_UNK *);               /* extern */
M2C_UNK strcpy(M2C_UNK *, s32);                     /* extern */
u32 strlen(s128 *, M2C_UNK, M2C_UNK);               /* extern */
M2C_UNK strncpy(s32, M2C_UNK *, s32);               /* extern */
M2C_UNK func_001E74CC(M2C_UNK **, M2C_UNK);         /* static */
void func_001EDFFC(void *arg0, s128 *arg1);         /* static */
void func_001EF33C(void *arg0);                     /* static */
M2C_UNK **func_001EF4CC(M2C_UNK **arg0, M2C_UNK **arg1); /* static */
M2C_UNK **func_001EF82C(M2C_UNK **arg0, M2C_UNK **); /* static */
s32 func_001F1258(u16 arg0);                        /* static */
extern s32 D_00635268;
extern s32 D_00635480;
extern f32 D_00635488;
extern s32 D_006354CC;
extern u8 D_006354D0;
extern u8 D_006354FB;
extern s32 D_0063F91C;
extern s32 D_0063F938;
extern M2C_UNK D_0063F968;
extern M2C_UNK *D_0063F96C;
extern s32 *D_0063F974;
extern M2C_UNK D_0063F980;
extern s32 D_0063F984;
extern M2C_UNK D_0063F990;
extern s32 D_0063F9B8;
extern M2C_UNK D_00646540;
extern s32 D_00646544;
extern M2C_UNK D_00646A08;
extern M2C_UNK D_00647540;
extern M2C_UNK D_00647570;
extern s32 *D_006477E8;
extern M2C_UNK D_00647810;
extern void *D_006478D0;
extern M2C_UNK **D_006478E0;
extern s8 D_006478F0;
extern s8 D_00647910;
extern s32 D_00647920;
extern s32 D_00647928;
extern s32 D_0064792C;
extern s32 D_00647934;
extern M2C_UNK D_0064793C;
extern s8 D_0064793D;
extern M2C_UNK D_00647940;
extern void *D_00649434;
extern s32 D_0064943C;
extern s32 D_0064968C;
extern M2C_UNK D_006496F8;
extern s32 D_00649710;
extern M2C_UNK D_00649910;
extern s32 D_006981A8;
extern s32 D_006981D0;
extern M2C_UNK D_00698E48;
extern M2C_UNK D_006A3638;
extern M2C_UNK D_006A3878;
extern M2C_UNK D_006A5B18;
extern M2C_UNK D_006A5B48;
extern M2C_UNK D_006A5B78;
extern M2C_UNK D_006A5C10;
extern M2C_UNK D_006AD5A8;
extern M2C_UNK D_006AD668;
extern M2C_UNK *D_006AD6A8;
extern M2C_UNK D_006AD6C0;
extern M2C_UNK D_006AD730;
extern M2C_UNK D_006AD748;
extern M2C_UNK D_006AD780;
extern M2C_UNK D_006AD7B8;
extern M2C_UNK D_006AD828;
extern M2C_UNK D_006AD8A8;
extern M2C_UNK D_006AD8B8;
extern M2C_UNK D_006AD8C8;
extern M2C_UNK D_006AD8D8;
extern M2C_UNK D_006AD958;
extern M2C_UNK D_006ADB30;
extern M2C_UNK D_006DB830;
extern f32 D_006DBA44;
extern M2C_UNK *D_006DBA60;
extern M2C_UNK *D_006DBA80;
extern M2C_UNK *D_006DBAC0;
extern M2C_UNK D_006DBAD8;
extern M2C_UNK D_006DBC00;
extern M2C_UNK D_006DBC10;
extern s128 D_006DBC20;
extern M2C_UNK D_006DBCE0;
extern s128 D_006DBD20;
extern M2C_UNK D_006DBD30;
extern s128 D_006DBD48;
extern s128 D_006DBD50;
extern s128 D_006DBD60;
extern s128 D_006DBD70;
extern f32 D_006DBF58;
extern M2C_UNK D_006DBF60;
extern M2C_UNK *D_006DBF68;
extern M2C_UNK D_006DBF70;
extern f32 D_006DC180;
extern f32 D_006DC184;
extern f32 D_006DC188;
extern s128 D_006DC360;
extern s128 D_006DC370;
extern M2C_UNK D_006DC378;
extern M2C_UNK *D_006DC3D0;
extern M2C_UNK D_006DC3D8;
extern M2C_UNK *D_006DC3E0;
extern M2C_UNK D_006DC3F8;
extern M2C_UNK D_006DC430;
extern s128 D_006DC448;
extern s128 D_006DC458;
extern M2C_UNK *D_006DC460;
extern s128 D_006DC468;
extern s128 D_006DC478;
extern f32 D_006DC4C8;
extern M2C_UNK D_006DC4E0;
extern f32 D_006DC524;
extern f32 D_006DC528;
extern M2C_UNK *D_006DC618;
extern M2C_UNK D_006DC820;
extern f32 D_006DCFE4;
extern s64 D_006DD040;
extern s64 D_006DD048;
extern f32 D_006DD050;
extern f32 D_006DD05C;
extern f32 D_006DD060;
extern f32 D_006DD4B4;
extern f32 D_006DD4B8;
extern f32 D_006DD4BC;
extern f32 D_006DD4C0;
extern M2C_UNK D_006DD648;
extern M2C_UNK D_006DDAA0;
extern M2C_UNK D_006DDAA8;
extern M2C_UNK D_006DDC80;
extern M2C_UNK D_006DDC88;
extern M2C_UNK D_006DDC98;
extern M2C_UNK D_006DDCA8;
extern M2C_UNK D_006DDCB0;
extern s128 D_006DDCC0;
extern M2C_UNK D_006DDCC8;
extern f32 D_006DDE08;
extern f32 D_006DDE0C;
extern f32 D_006DDE10;
extern f32 D_006DDE14;
extern f32 D_006DDE18;
extern M2C_UNK D_006DE010;
extern M2C_UNK D_006DE030;
extern f32 D_006DE084;
extern f32 D_006DE088;
extern M2C_UNK D_006DE0A0;
extern f32 D_006DE0C0;
extern f32 D_006DE0D8;
extern f32 D_006DE0DC;
extern M2C_UNK D_006DE130;
extern M2C_UNK D_006DE150;
extern M2C_UNK D_006DE158;
extern M2C_UNK D_006DE170;
extern M2C_UNK D_006DE180;
extern M2C_UNK D_006DE858;
extern f32 D_006DE8B8;
extern M2C_UNK32 D_006DE8BC;
extern M2C_UNK D_006DEDD0;
extern M2C_UNK D_006DEE10;
extern M2C_UNK D_006DEEF0;
extern s128 D_006DEF50;
extern s128 D_006DEF70;
extern M2C_UNK D_006DFAA0;
extern M2C_UNK D_006DFC70;
extern M2C_UNK D_006DFC98;
extern M2C_UNK D_006DFCB8;
extern M2C_UNK D_006DFCD0;
extern M2C_UNK D_006DFCF0;
extern M2C_UNK D_006DFD08;
extern M2C_UNK D_006DFD20;
extern M2C_UNK D_006DFD38;
extern M2C_UNK D_006DFD50;
extern f32 D_006DFDAC;
extern f32 D_006DFDB0;
extern f32 D_006DFDB4;
extern f32 D_006DFDB8;
extern f32 D_006DFDBC;
extern f32 D_006DFDC0;
extern u32 D_0072BFB0;
extern u8 D_0072BFB4;
extern s8 D_0072D3C8;
extern s8 D_0072D3D0;
extern s8 D_0072D3D8;
extern M2C_UNK D_0073A0A8;
extern s128 D_0073A0D0;
extern M2C_UNK D_0073A0E0;
extern s32 D_0073A1A8;
extern M2C_UNK *D_0073A1D8;
extern M2C_UNK D_0073A1E0;
extern s32 D_0073B1F0;
extern M2C_UNK *D_0073B3C8;
extern M2C_UNK D_00772030;
extern M2C_UNK D_00772100;
extern M2C_UNK D_00772110;
extern M2C_UNK D_00772900;
/*
Decompilation failure in function func_001E74CC:
Found jr instruction at _chunk_177801.s line 162, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_001F2784:
Found jr instruction at _chunk_177801.s line 4081, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_001F36F4:
Found jr instruction at _chunk_177801.s line 4455, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_001F8334:
Found jr instruction at _chunk_177801.s line 5314, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/


void func_001F0F18(void *arg0)
{
  void **new_var2;
  u8 sp[0x10];
  M2C_UNK **var_s1;
  void *var_s0;
  M2C_UNK **new_var;
  void **new_var3;
  var_s0 = arg0;
  *((M2C_UNK **) (((s8 *) var_s0) + 0)) = &D_006AD6C0;
 new_var3 = &arg0; do { var_s1 = var_s0 + 0x14; func_0041A3B0(*(new_var2 = &(*((M2C_UNK **) (((s8 *) (*new_var3)) + 0x28))))); } while (0);
  new_var2 = &var_s0;
  *(new_var = (M2C_UNK **) (((s8 *) (*new_var2)) + 0)) = &D_006AD780;
  func_00626D48((*((s32 *) (((s8 *) var_s0) + 0x14))) - 0xC, sp);
  func_00626C70(sp);
  func_0049C148(var_s1);
  func_001EF33C(var_s0);
}
