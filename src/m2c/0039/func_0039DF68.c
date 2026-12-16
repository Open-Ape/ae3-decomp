#include "common.h"
#include "m2c_macros.h"

/* Warning: missing "jr $ra" in last block of func_00415E94 (.L00415EB8). */
/* Warning: missing "jr $ra" in last block of func_0041625C (.L00416280). */
/* Warning: missing "jr $ra" in last block of func_00417838 (initial). */
/* Warning: missing "jr $ra" in last block of func_004178D4 (initial). */
/* Warning: missing "jr $ra" in last block of func_0041B8CC (.L0041B8E0). */
/* Warning: missing "jr $ra" in last block of func_0041B8E8 (initial). */
f32 __floatdisf(s32);                               /* extern */
s64 dpdiv(s64, s64);                                /* extern */
s32 fptodp(f32, s128 *, s32);                       /* extern */
M2C_UNK func_00103CE8(void *);                      /* extern */
M2C_UNK func_00103F8C(void *, void *);              /* extern */
M2C_UNK func_001043E8(void *, M2C_UNK, M2C_UNK);    /* extern */
M2C_UNK func_00104470(void *, M2C_UNK);             /* extern */
f32 func_001044B8(void *, M2C_UNK);                 /* extern */
M2C_UNK func_00105378(void *);                      /* extern */
M2C_UNK func_00105388(void *, s128 *);              /* extern */
M2C_UNK func_00105710(s128 *, s32, M2C_UNK *);      /* extern */
s32 func_001057F4();                                /* extern */
M2C_UNK func_0010611C(s128 *, M2C_UNK);             /* extern */
M2C_UNK func_0010647C(s128 *, s128, s128, s128, s128); /* extern */
f32 func_00107000(M2C_UNK, M2C_UNK);                /* extern */
M2C_UNK func_00107FC0(void *, M2C_UNK);             /* extern */
M2C_UNK func_00108710(M2C_UNK, s128 *);             /* extern */
s128 func_00108830(s128);                           /* extern */
M2C_UNK func_00108990(M2C_UNK *, M2C_UNK);          /* extern */
s32 func_00108AB8();                                /* extern */
M2C_UNK func_0010A590(void *, f32);                 /* extern */
M2C_UNK func_0010A86C(void *);                      /* extern */
M2C_UNK func_0010A9E8(void *, f32);                 /* extern */
M2C_UNK func_0010B2AC(void *, s32);                 /* extern */
s32 func_0010BC3C();                                /* extern */
M2C_UNK func_0010C940(void *, M2C_UNK);             /* extern */
M2C_UNK func_0010CD14(void *);                      /* extern */
M2C_UNK func_0010CD64(void *, f32);                 /* extern */
M2C_UNK func_0010CD9C(void *);                      /* extern */
M2C_UNK func_0010CE28(void *);                      /* extern */
M2C_UNK func_0010D608(void *);                      /* extern */
M2C_UNK func_0010E4CC(void *, void *, s128 *, M2C_UNK *); /* extern */
M2C_UNK func_0010E794(void *);                      /* extern */
M2C_UNK func_0010E974(void *);                      /* extern */
M2C_UNK func_0010EFE0(void *, M2C_UNK *);           /* extern */
f32 func_0010F78C(s32, s32);                        /* extern */
M2C_UNK func_0010F7A8(void *, M2C_UNK, f32);        /* extern */
f32 func_0010F7FC(s32, s32);                        /* extern */
s32 func_0010F818(s32, s32);                        /* extern */
M2C_UNK *func_0010F834(s32, s32);                   /* extern */
f32 func_0010F86C(s32, s32);                        /* extern */
s32 func_0010F894(void *, s32);                     /* extern */
s32 func_00112264(s32);                             /* extern */
M2C_UNK func_0015C098(s32, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_0015C0B4(s32, M2C_UNK *);              /* extern */
s32 func_0015C1E8();                                /* extern */
M2C_UNK func_0015DB9C(M2C_UNK *);                   /* extern */
M2C_UNK func_0015DC24(M2C_UNK *);                   /* extern */
M2C_UNK func_0015DC68(M2C_UNK *, M2C_UNK **, M2C_UNK *, s128 *); /* extern */
M2C_UNK func_0015DF6C(s32, s128 *);                 /* extern */
M2C_UNK func_0015E104(s128 *, s128, s128);          /* extern */
s32 func_001651E4(void *);                          /* extern */
M2C_UNK func_0016525C(void *, M2C_UNK);             /* extern */
s32 func_001652A8(void *, void *);                  /* extern */
M2C_UNK func_00165494(s32 *, s128 *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00165578(M2C_UNK *, s128 *, s128);     /* extern */
M2C_UNK func_0016563C(M2C_UNK *, void *, s128 *);   /* extern */
M2C_UNK func_00168838(f32, f32);                    /* extern */
M2C_UNK func_00207F90(void *);                      /* extern */
M2C_UNK func_0020AF68(void *);                      /* extern */
void **func_0020B130(s128 *);                       /* extern */
s32 func_0020B470(void *);                          /* extern */
M2C_UNK func_0020BD78(void *, M2C_UNK, f32, s128, s128); /* extern */
M2C_UNK func_0020C0F8(f32, f32, f32, f32);          /* extern */
M2C_UNK func_0020D244(s128, M2C_UNK, f32, f32);     /* extern */
void **func_00221644();                             /* extern */
s32 func_00221668(s32);                             /* extern */
s32 *func_00238BF8(s128);                           /* extern */
M2C_UNK func_00238F04(s32, s32, s128, s128);        /* extern */
M2C_UNK func_00239630(void *);                      /* extern */
M2C_UNK func_0023964C(void *);                      /* extern */
M2C_UNK func_002460A0(s32, void *);                 /* extern */
M2C_UNK func_00246604(void *);                      /* extern */
M2C_UNK func_00254040(s32, f32, f32, f32);          /* extern */
M2C_UNK func_00256490(s32, s32, s128 *);            /* extern */
M2C_UNK func_002564AC(s32, s128 *, s128 *);         /* extern */
M2C_UNK func_00267F8C(void *, s128 *, s128, s128, s128, s128); /* extern */
s32 func_002689F8(void *);                          /* extern */
s32 func_00268A50(void *);                          /* extern */
s32 func_00268AA4(void *);                          /* extern */
M2C_UNK func_0026AEEC(void *, M2C_UNK, f32);        /* extern */
M2C_UNK func_0026AF80(void *, u8);                  /* extern */
M2C_UNK func_0026B1E0(void *, s128 *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_0026B310(void *, s128, f32);           /* extern */
M2C_UNK func_0026B3A4(void *, M2C_UNK);             /* extern */
M2C_UNK func_0026B524(void *, M2C_UNK);             /* extern */
M2C_UNK func_0026B594(void *);                      /* extern */
s32 func_0026CC60();                                /* extern */
M2C_UNK func_0026CD6C(f32);                         /* extern */
s32 func_002716BC();                                /* extern */
s32 func_00271764();                                /* extern */
M2C_UNK func_00275BC4(M2C_UNK **);                  /* extern */
M2C_UNK func_00275F78(s32, s128 *);                 /* extern */
M2C_UNK func_00276234(void *, void *);              /* extern */
M2C_UNK func_00276240(void *, M2C_UNK, f32);        /* extern */
M2C_UNK func_00276258(void *);                      /* extern */
M2C_UNK func_002762A0(void *);                      /* extern */
M2C_UNK func_002762BC(void *, M2C_UNK);             /* extern */
M2C_UNK func_00276308(void *);                      /* extern */
M2C_UNK func_0027651C(void *, M2C_UNK);             /* extern */
M2C_UNK func_00276538(void *, s128);                /* extern */
f32 func_002773D4(void *, M2C_UNK, M2C_UNK);        /* extern */
M2C_UNK func_002782E0(void *);                      /* extern */
void func_0028552C(void *, s128, void *, u8, f32); /* extern */
void func_002855C4(void *, s128, s128, void *, u8);  /* extern */
M2C_UNK func_0028572C(M2C_UNK, s128, s128 *, M2C_UNK, s128, s128, s128, s128); /* extern */
M2C_UNK func_00285C44(s32, void *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00285E60(void *, f32, f32, s128, s128, s128); /* extern */
M2C_UNK func_0028FA34(M2C_UNK, s128 *, f32, f32);   /* extern */
M2C_UNK func_0028FFB0(s128 *, M2C_UNK, M2C_UNK, s32, f32); /* extern */
M2C_UNK func_0029023C(M2C_UNK *, s128, s128, void *); /* extern */
M2C_UNK func_0029045C(void *, s128, void *, M2C_UNK, f32); /* extern */
M2C_UNK func_00359E74(s128 *, M2C_UNK);             /* extern */
M2C_UNK func_0035AB88(s128 *, M2C_UNK *);           /* extern */
M2C_UNK func_00362178(s128 *);                      /* extern */
M2C_UNK func_0036252C(s128 *, s128, M2C_UNK, M2C_UNK, f32); /* extern */
M2C_UNK func_00362730(s32, M2C_UNK);                /* extern */
f32 func_0036DA14(f32);                             /* extern */
f32 func_0036DBF4(f32);                             /* extern */
s32 func_003713F8(s32, s128 *);                     /* extern */
M2C_UNK func_00371424(s32, s128 *, s32);            /* extern */
M2C_UNK func_0039B130(void *, s128);                /* extern */
M2C_UNK func_0039CD40(void *, M2C_UNK);             /* extern */
M2C_UNK func_0039D168(void *);                      /* extern */
M2C_UNK func_0039E1A4(void *, f32);                 /* extern */
M2C_UNK func_0039E818(void *, f32);                 /* extern */
M2C_UNK func_0039F964(void *);                      /* extern */
M2C_UNK func_0039F9CC(M2C_UNK *);                   /* extern */
M2C_UNK func_003A0028(void *);                      /* extern */
M2C_UNK func_003A02D8(void *, s128 *);              /* extern */
M2C_UNK func_003A0328(void *, f32);                 /* extern */
M2C_UNK func_003A05D0(void *, f32);                 /* extern */
M2C_UNK func_003A0670(void *, M2C_UNK, s128);       /* extern */
M2C_UNK func_003A06F8(void *, M2C_UNK, s128);       /* extern */
M2C_UNK func_003A07C8(void *);                      /* extern */
M2C_UNK func_003A1ED4(void *);                      /* extern */
M2C_UNK func_003A4604(M2C_UNK *);                   /* extern */
M2C_UNK func_003A58E4(M2C_UNK *, void *);           /* extern */
s32 func_003A5AB8();                                /* extern */
s32 func_003A5AC4();                                /* extern */
f32 func_003A5E1C(void *);                          /* extern */
f32 func_003A5F8C(f32);                             /* extern */
M2C_UNK func_003A60C8(void *);                      /* extern */
M2C_UNK func_003A6224(s32, f32);                    /* extern */
s32 func_003A62AC(void *);                          /* extern */
s32 func_003A62B8(void *, s128 *, f32 *);           /* extern */
M2C_UNK func_003A63F0(s32, s128, M2C_UNK);          /* extern */
M2C_UNK func_003A640C(s32, f32);                    /* extern */
s32 func_003A668C(s32);                             /* extern */
f32 func_003A6694(s32);                             /* extern */
M2C_UNK func_003A6700(s32, f32);                    /* extern */
f32 func_003A69F4(s32);                             /* extern */
s32 func_003A6A90(s32);                             /* extern */
M2C_UNK func_003A6AF0();                            /* extern */
s32 func_003A6B24(void *);                          /* extern */
s32 func_003A8408(u32);                             /* extern */
M2C_UNK func_003AC690(M2C_UNK *, M2C_UNK *, M2C_UNK *, f32); /* extern */
s32 func_003F63C0();                                /* extern */
M2C_UNK func_003F6540(M2C_UNK, s8);                 /* extern */
M2C_UNK func_003F65A8(M2C_UNK, s8);                 /* extern */
M2C_UNK func_003F6698(M2C_UNK, s8);                 /* extern */
M2C_UNK func_003F6700(M2C_UNK, s8);                 /* extern */
M2C_UNK func_003F6768(M2C_UNK);                     /* extern */
M2C_UNK func_003F81C8(s32);                         /* extern */
M2C_UNK func_003F82A0(s32);                         /* extern */
M2C_UNK func_003F9118(s32);                         /* extern */
M2C_UNK func_003F9158(s32, M2C_UNK, s8, M2C_UNK);   /* extern */
M2C_UNK func_003FAB98(s32);                         /* extern */
s32 func_003FD318(s32);                             /* extern */
s32 func_003FE108(void *, s32, s32);                /* extern */
M2C_UNK func_003FEC18(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK func_003FF530(s32, s32, u8);                /* extern */
M2C_UNK func_003FFA08(s32, s32);                    /* extern */
s32 func_00400890(s32);                             /* extern */
void *func_00403410(s32);                           /* extern */
M2C_UNK func_004037C0(s32);                         /* extern */
s32 func_00403808(s32);                             /* extern */
M2C_UNK func_00417228(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3D8(s32);                         /* extern */
M2C_UNK func_0041A690(M2C_UNK);                     /* extern */
M2C_UNK func_0041B4E8(s32);                         /* extern */
M2C_UNK func_0041B5E8();                            /* extern */
void *func_0041B800(M2C_UNK);                       /* extern */
M2C_UNK func_0041D268(void *);                      /* extern */
f32 func_0041D628(M2C_UNK, M2C_UNK, f32);           /* extern */
s64 func_00423DC8(s64, s64);                        /* extern */
s64 func_00423E88(s64, s64);                        /* extern */
M2C_UNK func_00426670(s32);                         /* extern */
M2C_UNK func_00429390(M2C_UNK *, s32);              /* extern */
M2C_UNK func_00441F40(s128 *, s128, s128, s128);    /* extern */
M2C_UNK func_00441F70(s128 *, s128 *, s128 *);      /* extern */
s128 func_0044BD3C(f32, f32, f32, f32);             /* extern */
s128 func_0044BD80(s128, s32, f32, s128 *, s32, s128 *, s32); /* extern */
s32 func_0044BE58(void *, void *);                  /* extern */
M2C_UNK func_0044BE94(s32 **);                      /* extern */
M2C_UNK func_0044C3C8(M2C_UNK, f32);                /* extern */
s128 *func_0044E280(M2C_UNK);                       /* extern */
M2C_UNK func_0044E654(M2C_UNK **);                  /* extern */
M2C_UNK func_0044F1C8(M2C_UNK **);                  /* extern */
M2C_UNK func_0044F434(M2C_UNK **);                  /* extern */
M2C_UNK func_0044F610(M2C_UNK **);                  /* extern */
M2C_UNK func_0044F72C(M2C_UNK **);                  /* extern */
s32 func_00450C48();                                /* extern */
s32 func_00450C98();                                /* extern */
void *func_00451C14(void *);                        /* extern */
M2C_UNK func_00458580(M2C_UNK *, M2C_UNK);          /* extern */
void *func_004585E0(s128 *, M2C_UNK);               /* extern */
M2C_UNK func_00458610(void *);                      /* extern */
M2C_UNK func_004587C0(void *, s32);                 /* extern */
s32 func_00462238(s128 *, s128 *, s128 *, M2C_UNK); /* extern */
M2C_UNK func_00462EF0(s128 **, s128 *);             /* extern */
M2C_UNK func_004630C8(s128 **, s128 *, s128 *);     /* extern */
M2C_UNK func_0046327C(s128 *, s128 *, M2C_UNK);     /* extern */
M2C_UNK func_004632AC(s128 *, s32);                 /* extern */
f32 func_004748AC(M2C_UNK, M2C_UNK);                /* extern */
M2C_UNK func_004FE6DC(M2C_UNK, M2C_UNK, s128 *, M2C_UNK); /* extern */
M2C_UNK func_004FEA78(s128 **, M2C_UNK);            /* extern */
M2C_UNK func_00619614(s32, s128 *, M2C_UNK);        /* extern */
M2C_UNK func_00619648(s128 **, s32 *);              /* extern */
M2C_UNK func_00619918(void *);                      /* extern */
s64 litodp(s32);                                    /* extern */
s128 *malloc(M2C_UNK);                              /* extern */
f32 sinf(f32);                                      /* extern */
M2C_UNK sprintf(M2C_UNK *, M2C_UNK *, s32, s32);    /* extern */
s32 strcmp(s32, M2C_UNK *);                         /* extern */
M2C_UNK strcpy(M2C_UNK *, M2C_UNK *);               /* extern */
M2C_UNK func_00444B3C(s32);                         /* static */
extern M2C_UNK *D_006304AC;
extern M2C_UNK *D_006304B0;
extern M2C_UNK D_006304B8;
extern M2C_UNK D_00630518;
extern f32 D_00635488;
extern u8 D_00635548;
extern s32 D_0064943C;
extern M2C_UNK D_006496F8;
extern M2C_UNK D_0069A310;
extern void *D_006A1300;
extern M2C_UNK D_006A2E98;
extern s64 D_006A2F28;
extern M2C_UNK D_006A3608;
extern M2C_UNK D_006A3638;
extern M2C_UNK D_006A3788;
extern M2C_UNK D_006A37B8;
extern M2C_UNK D_006A37E8;
extern M2C_UNK D_006A3878;
extern M2C_UNK D_006A3A58;
extern M2C_UNK D_006A3FB8;
extern M2C_UNK D_006A4108;
extern M2C_UNK D_006B7640;
extern M2C_UNK D_006B7970;
extern s128 D_006B90E0;
extern s128 D_006B90F0;
extern f32 D_006B9100;
extern f32 D_006B9104;
extern f32 D_006B9108;
extern f32 D_006B910C;
extern f32 D_006B91B4;
extern f32 D_006B91B8;
extern M2C_UNK D_006B9220;
extern f32 D_006B9640;
extern f32 D_006B9644;
extern M2C_UNK D_006BA018;
extern M2C_UNK D_006BA168;
extern M2C_UNK D_006BA170;
extern M2C_UNK D_006BA240;
extern M2C_UNK D_006BA260;
extern M2C_UNK D_006BA268;
extern M2C_UNK D_006BA278;
extern M2C_UNK D_006BA288;
extern M2C_UNK D_006BA2D0;
extern M2C_UNK D_006BA2F0;
extern M2C_UNK D_006BA2F8;
extern M2C_UNK D_006BA308;
extern M2C_UNK D_006BA310;
extern M2C_UNK D_006BA388;
extern M2C_UNK D_006BA390;
extern M2C_UNK D_006BA3A8;
extern M2C_UNK D_006BA3B0;
extern M2C_UNK D_006BA3B8;
extern M2C_UNK D_006BA3C8;
extern M2C_UNK D_006BA930;
extern M2C_UNK D_006BA938;
extern M2C_UNK D_006BAF78;
extern M2C_UNK D_006BAFA0;
extern f32 D_006BB0B0;
extern f32 D_006BB0B8;
extern f32 D_006BB0BC;
extern M2C_UNK D_006BB698;
extern M2C_UNK D_006BB7A0;
extern M2C_UNK D_006BB8D0;
extern M2C_UNK D_006BB8E0;
extern M2C_UNK D_006BB988;
extern f32 D_006BB9C4;
extern f32 D_006BB9C8;
extern f32 D_006BB9CC;
extern f32 D_006BB9D0;
extern f32 D_006BB9D4;
extern f32 D_006BB9D8;
extern f32 D_006BB9DC;
extern f32 D_006BB9E0;
extern M2C_UNK D_006BC0C0;
extern M2C_UNK D_006BC868;
extern M2C_UNK D_006BC870;
extern M2C_UNK D_006BC880;
extern f32 D_006BC88C;
extern f32 D_006BC890;
extern f32 D_006BC894;
extern f32 D_006BC898;
extern f32 D_006BC89C;
extern f32 D_006BC8A0;
extern f32 D_006BC8A4;
extern f32 D_006BC8A8;
extern f32 D_006BC8AC;
extern f32 D_006BC8B0;
extern f32 D_006BC8B4;
extern f32 D_006BC9A0;
extern f32 D_0071F24C;
extern f32 D_0071F250;
extern M2C_UNK D_0071F260;
extern s128 D_0071F280;
extern f32 D_0071F290;
extern f32 D_0071F294;
extern f32 D_0071F298;
extern f32 D_0071F29C;
extern f32 D_0071F2A0;
extern f32 D_0071F2A4;
extern f32 D_0071F2A8;
extern f32 D_0071F2AC;
extern f32 D_0071F2B0;
extern s128 D_0071F2C0;
extern M2C_UNK D_0071FB28;
extern f32 D_0071FB3C;
extern f32 D_0071FB40;
extern f32 D_0071FB44;
extern f32 D_0071FB48;
extern f32 D_0071FB4C;
extern f32 D_0071FB50;
extern f32 D_0071FB54;
extern f32 D_0071FB58;
extern f32 D_0071FB5C;
extern M2C_UNK D_0071FB70;
extern M2C_UNK D_0071FB90;
extern M2C_UNK D_0071FBB0;
extern M2C_UNK D_0071FBD0;
extern M2C_UNK D_0071FBF0;
extern M2C_UNK D_0071FC10;
extern M2C_UNK D_0071FC30;
extern M2C_UNK D_0071FC48;
extern f32 D_0071FC5C;
extern f32 D_0071FC60;
extern f32 D_0071FC64;
extern f32 D_0071FC68;
extern f32 D_0071FC6C;
extern f32 D_0071FC70;
extern f32 D_0071FC74;
extern f32 D_0071FC78;
extern M2C_UNK D_0071FC80;
extern M2C_UNK D_0071FC98;
extern f32 D_0071FCB0;
extern s128 D_0071FCC0;
extern f32 D_0071FCD0;
extern f32 D_0071FCD4;
extern f32 D_0071FCD8;
extern f32 D_007202A0;
extern f32 D_007202A4;
extern f32 D_007202A8;
extern f32 D_007202AC;
extern M2C_UNK D_007291A8;
extern u8 D_0072BFB4;
extern s64 D_0072C598;
extern s32 D_0072C614;
extern u8 *D_0072C618;
extern s32 D_0072C61C;
extern s32 D_0072C638;
extern s32 D_0072C63C;
extern u8 D_0072C688;
extern s32 D_0072C68C;
extern M2C_UNK (*D_0072C690)(u8, s32, u8);
extern s32 D_0072C694;
extern s32 D_0072C698;
extern s128 D_0072DD10;
extern f32 D_0072DDA0;
extern M2C_UNK D_0074B500;
extern M2C_UNK D_0074E440;
extern M2C_UNK D_0074E840;
extern M2C_UNK D_6FFFFFF8;
/*
Decompilation failure in function func_00444B3C:
Found jr instruction at _chunk_60464.s line 6147, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_0044A3E4:
Found jr instruction at _chunk_60464.s line 6688, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_00454DB8:
Found jr instruction at _chunk_60464.s line 8453, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/

void func_0039DF68(void *arg0, s32 arg1) {
    void **temp_v0;
    void **temp_v0_2;

    if (M2C_FIELD(arg0, u8 *, 0x8D4) == 0) {
        temp_v0 = func_00221644();
        if (temp_v0 == arg1) {
            temp_v0_2 = M2C_FIELD(*temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_0071F2C0);
            M2C_FIELD(*temp_v0_2, M2C_UNK (**)(void **, M2C_UNK, void *), 0xC)(temp_v0_2, 1, arg0 + 0x920);
        }
    }
}
