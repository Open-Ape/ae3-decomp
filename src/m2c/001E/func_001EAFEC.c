#include "common.h"
#include "m2c_macros.h"

s32 DIntr();                                        /* extern */
M2C_UNK _ZN10FileSystem9cacheFileEv(void **);       /* extern */
M2C_UNK _ZN7SHandle4killEv(s32);                    /* extern */
M2C_UNK free(M2C_UNK **);                           /* extern */
M2C_UNK func_0015C040(u8 *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_0015C0B4(u8 *, M2C_UNK *);             /* extern */
M2C_UNK func_0015C0F0(u8 *);                        /* extern */
u8 *func_0015C1E8();                                /* extern */
s64 func_0015DA88();                                /* extern */
M2C_UNK func_0015DAD0(s64, s64);                    /* extern */
M2C_UNK func_0015DAD8(s64, s32, s32);               /* extern */
M2C_UNK func_0015DAE0(s64, M2C_UNK);                /* extern */
M2C_UNK func_0015DAE8(s64, M2C_UNK *, s32);         /* extern */
M2C_UNK func_0015DB9C(M2C_UNK *);                   /* extern */
M2C_UNK func_0015DC24(M2C_UNK *);                   /* extern */
M2C_UNK func_0015DC68(M2C_UNK *, M2C_UNK **, M2C_UNK *, M2C_UNK *, M2C_UNK *, s32, s32, s32); /* extern */
void *func_001CAC1C(s32, void *);                   /* extern */
s32 func_001CAC60();                                /* extern */
M2C_UNK func_001D8E18(M2C_UNK *);                   /* extern */
M2C_UNK func_001D908C(M2C_UNK *);                   /* extern */
M2C_UNK func_001D92F4(M2C_UNK *);                   /* extern */
s32 func_001D9DE8(s32);                             /* extern */
M2C_UNK func_001D9E30(void **, s32);                /* extern */
void *func_001D9EBC(void **, s32);                  /* extern */
void **func_001DA1D4(void **);                      /* extern */
s32 func_001DA880(void **, s32, M2C_UNK, M2C_UNK);  /* extern */
M2C_UNK func_001DB6A4(void **, s32, s32 *);         /* extern */
M2C_UNK func_001DB798(void **, s32);                /* extern */
void *func_001DB9A4(void *, s32);                   /* extern */
s32 func_001DBA64();                                /* extern */
s32 func_001DBB00(s32, s32, s32, s32);              /* extern */
s32 func_001DBF94(s32);                             /* extern */
s32 func_001DD6F8(s32);                             /* extern */
M2C_UNK func_001DE49C(M2C_UNK **);                  /* extern */
s32 func_001DE4FC();                                /* extern */
void **func_001DE508(s32, s32);                     /* extern */
void *func_001DE9D4();                              /* extern */
s32 func_001DEA4C(void *);                          /* extern */
M2C_UNK func_001DEA58(void *, s32, s32);            /* extern */
M2C_UNK func_001DEAE8(s32, s32, void *, s32);       /* extern */
s32 *func_001DEDB8(void *);                         /* extern */
M2C_UNK func_001DEEC0(s32, void *, s32 *, s32 *);   /* extern */
M2C_UNK func_001DF020(s32 *, void *);               /* extern */
M2C_UNK func_001DF3A0(s32, u32, s32);               /* extern */
M2C_UNK func_001DF8E8(M2C_UNK);                     /* extern */
M2C_UNK func_001DF98C(s32, void *, u16 *);          /* extern */
M2C_UNK func_001DFC3C(s32);                         /* extern */
s32 func_001E0410();                                /* extern */
M2C_UNK func_001E0444(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_001E0494(void *, s32, s32);            /* extern */
M2C_UNK func_001E04C4(void *, s32 *, s32 *);        /* extern */
M2C_UNK func_001E0700(void *);                      /* extern */
M2C_UNK func_001E0770(M2C_UNK **);                  /* extern */
M2C_UNK func_001E0BC0(M2C_UNK **, s32);             /* extern */
M2C_UNK func_001E0F08(M2C_UNK **);                  /* extern */
M2C_UNK func_001E1180();                            /* extern */
M2C_UNK **func_001E11E8(M2C_UNK *, M2C_UNK *);      /* extern */
M2C_UNK func_001E1314(M2C_UNK ***);                 /* extern */
M2C_UNK **func_001E1664(void *);                    /* extern */
M2C_UNK func_001E19E8(void **, s128 *);             /* extern */
u16 *func_001E1FA4(s32, M2C_UNK *);                 /* extern */
M2C_UNK func_001E2464(s32, M2C_UNK, f32);           /* extern */
M2C_UNK func_001E2560(M2C_UNK **);                  /* extern */
M2C_UNK func_001E2658(void *, s32, s32);            /* extern */
M2C_UNK func_001E26A4(void *, s32);                 /* extern */
M2C_UNK func_001E26AC(void *, s32, s32);            /* extern */
M2C_UNK func_001E26B8(void *, s32, s32);            /* extern */
M2C_UNK func_001E26CC(void *, s16);                 /* extern */
M2C_UNK func_001E3264();                            /* extern */
M2C_UNK func_001E39C4(M2C_UNK **);                  /* extern */
M2C_UNK func_001E3A4C(void *);                      /* extern */
M2C_UNK func_001E3B9C(M2C_UNK *, s128 *);           /* extern */
M2C_UNK func_001E438C(M2C_UNK **, M2C_UNK *, M2C_UNK **, M2C_UNK *); /* extern */
M2C_UNK func_001E4CF4(M2C_UNK **, s32);             /* extern */
M2C_UNK func_001E5CF0(s32);                         /* extern */
M2C_UNK func_001E612C(u16, M2C_UNK);                /* extern */
M2C_UNK func_001E6838(u16);                         /* extern */
void *func_001E7B80(void *, s32, M2C_UNK);          /* extern */
u32 func_001E7C40();                                /* extern */
M2C_UNK func_001E7D10(M2C_UNK **);                  /* extern */
M2C_UNK func_001E825C(s32, s32, void *, M2C_UNK);   /* extern */
M2C_UNK func_001E85B4(f32);                         /* extern */
f32 func_001E85C0();                                /* extern */
s32 func_001E9518();                                /* extern */
void *func_001E96BC(u16);                           /* extern */
s32 func_001E96DC(M2C_UNK *);                       /* extern */
M2C_UNK func_001E9C74(s128 *);                      /* extern */
M2C_UNK func_001EA82C(s32, s32 *, s32 *, s32 *);    /* extern */
M2C_UNK func_001EAB7C(M2C_UNK **);                  /* extern */
M2C_UNK func_001EABC8(void *);                      /* extern */
M2C_UNK func_001EB098(s32);                         /* extern */
M2C_UNK func_001ECCD8(s32);                         /* extern */
void *func_001ECD78(M2C_UNK **);                    /* extern */
M2C_UNK func_001ECDEC(M2C_UNK **, s32);             /* extern */
s32 func_001ECE88(s128 *);                          /* extern */
u32 func_001ED144(void *, u32);                     /* extern */
void *func_001ED15C(s32, s32, s32 *);               /* extern */
M2C_UNK func_001ED2B0();                            /* extern */
M2C_UNK func_001ED344(M2C_UNK *);                   /* extern */
s16 func_001ED458(s16, s16);                        /* extern */
M2C_UNK func_001ED660(M2C_UNK, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_001ED75C(u32);                         /* extern */
M2C_UNK func_001ED900(M2C_UNK, M2C_UNK *);          /* extern */
M2C_UNK *func_001ED9B8(s32);                        /* extern */
M2C_UNK func_001EDF50(M2C_UNK **);                  /* extern */
M2C_UNK func_001EE2D0(s32, void *);                 /* extern */
M2C_UNK func_001EE53C(M2C_UNK **);                  /* extern */
M2C_UNK **func_001EEE34();                          /* extern */
M2C_UNK func_001EEE68();                            /* extern */
M2C_UNK func_001EEFE4();                            /* extern */
M2C_UNK func_001EF33C(void *);                      /* extern */
M2C_UNK **func_001EF4CC(M2C_UNK **, M2C_UNK **);    /* extern */
M2C_UNK func_001EF5C8(s32, M2C_UNK **);             /* extern */
M2C_UNK func_001EF708(M2C_UNK **, M2C_UNK **);      /* extern */
M2C_UNK **func_001EF82C(M2C_UNK **, M2C_UNK *);     /* extern */
M2C_UNK **func_001EFA94(M2C_UNK **, M2C_UNK **);    /* extern */
M2C_UNK func_001EFCBC();                            /* extern */
M2C_UNK func_001F0244(void **);                     /* extern */
M2C_UNK func_001F0268(M2C_UNK **);                  /* extern */
M2C_UNK func_001F0430(M2C_UNK **, M2C_UNK);         /* extern */
M2C_UNK func_001F28C4(s32 *, M2C_UNK **, M2C_UNK);  /* extern */
s32 func_00246F88(M2C_UNK *, s32);                  /* extern */
M2C_UNK func_0024B820(M2C_UNK *, s32);              /* extern */
M2C_UNK func_0024B828(M2C_UNK *);                   /* extern */
M2C_UNK func_0024DA28(M2C_UNK *);                   /* extern */
M2C_UNK func_0024DAC0(M2C_UNK *);                   /* extern */
s32 func_0024DC84(M2C_UNK *, void *);               /* extern */
s32 func_0024DC9C(M2C_UNK *, void *);               /* extern */
M2C_UNK func_00252BC4(s32, M2C_UNK *, M2C_UNK *, M2C_UNK *); /* extern */
s32 func_00252E1C();                                /* extern */
s32 func_0028A31C();                                /* extern */
s32 func_0028A4B0(s32, s32);                        /* extern */
M2C_UNK func_003590A8();                            /* extern */
M2C_UNK func_0035AB88(s128 *, s128 *);              /* extern */
M2C_UNK func_0035F344(M2C_UNK **);                  /* extern */
M2C_UNK **func_003704E8(M2C_UNK **, s128 *);        /* extern */
s32 func_0037052C(M2C_UNK **);                      /* extern */
M2C_UNK func_00370560(M2C_UNK **, M2C_UNK *);       /* extern */
M2C_UNK **func_003705AC();                          /* extern */
s32 func_003AFB68(s32, M2C_UNK);                    /* extern */
M2C_UNK func_003AFC08(void **);                     /* extern */
void *func_003AFE00(s32, s32);                        /* extern */
s32 func_003AFE58(s32, M2C_UNK, s64);               /* extern */
s32 func_003B0AA8(s32, s32 *, s32 *, void **);      /* extern */
u32 func_003B11D0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32); /* extern */
void **func_003B1230(s32, s32);                     /* extern */
s32 *func_003B1248(s32 *, void **, s32);            /* extern */
M2C_UNK func_003B76D0(s32, s32);                    /* extern */
s32 func_003B7740(s32, M2C_UNK);                    /* extern */
M2C_UNK func_003B7798(s32, s32);                    /* extern */
s32 func_003B7A00(s32, void **);                    /* extern */
M2C_UNK func_00415988(M2C_UNK *);                   /* extern */
M2C_UNK func_004159F8(M2C_UNK *);                   /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */
M2C_UNK **func_0041B800(M2C_UNK, s16);              /* extern */
M2C_UNK func_00435D60(M2C_UNK);                     /* extern */
M2C_UNK func_004363D8(void *, void *);              /* extern */
M2C_UNK func_0043FBF0(void *);                      /* extern */
s128 func_0044BD3C(f32, f32, f32, f32);             /* extern */
M2C_UNK *func_0044E280(M2C_UNK);                    /* extern */
M2C_UNK *func_0044E420(M2C_UNK);                    /* extern */
M2C_UNK func_0049A688(void **);                     /* extern */
M2C_UNK func_0049BF08(M2C_UNK **, M2C_UNK **, M2C_UNK **); /* extern */
M2C_UNK func_0049C0A4(M2C_UNK **, void *, void *, M2C_UNK **); /* extern */
M2C_UNK func_0049C148(s32);                         /* extern */
M2C_UNK func_0049C150(void *);                      /* extern */
M2C_UNK func_0049FEAC(s64, M2C_UNK **, M2C_UNK **); /* extern */
M2C_UNK func_004C594C(void *);                      /* extern */
M2C_UNK func_004C59CC(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_004C5A28(s64, M2C_UNK **);             /* extern */
M2C_UNK func_004C5AFC(s32, s32);                    /* extern */
M2C_UNK func_004C5B1C(void *, M2C_UNK ***, M2C_UNK ***); /* extern */
M2C_UNK func_004C5C78(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_004C5CF4(s32, s32);                    /* extern */
M2C_UNK func_004C646C(s32);                         /* extern */
M2C_UNK func_004C64C0(M2C_UNK **, M2C_UNK);         /* extern */
M2C_UNK func_004C69F8(void *);                      /* extern */
M2C_UNK func_004C6A9C(M2C_UNK **);                  /* extern */
M2C_UNK func_004C6AB0(M2C_UNK *, M2C_UNK *);        /* extern */
M2C_UNK func_004C6AD4(void *);                      /* extern */
M2C_UNK func_004C6FA4(M2C_UNK *, M2C_UNK *, s32, M2C_UNK); /* extern */
M2C_UNK func_004C7214(M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_004C8C08(M2C_UNK *, s32 *);            /* extern */
M2C_UNK func_004C9964(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_004C99FC(void *, M2C_UNK ***, void *); /* extern */
M2C_UNK func_004C9B58(void *, u16 **, void *);      /* extern */
M2C_UNK func_004C9CB4(void *, M2C_UNK ***, M2C_UNK ***); /* extern */
M2C_UNK func_004C9E10(void **, s32, void *);        /* extern */
M2C_UNK func_004C9E54(void **, s32, M2C_UNK *, u16 *); /* extern */
M2C_UNK func_004CA9F8(void *);                      /* extern */
M2C_UNK func_004CAA28(M2C_UNK **, s32);             /* extern */
M2C_UNK func_004CB1A0(void *);                      /* extern */
M2C_UNK func_004CB8B8(void *, f32, f32, f32, f32);  /* extern */
M2C_UNK func_004CBD84(void *, M2C_UNK ***);         /* extern */
M2C_UNK func_004CBEAC(M2C_UNK *, void **);          /* extern */
M2C_UNK func_004CC008(s32);                         /* extern */
M2C_UNK func_004CC1A0(M2C_UNK **);                  /* extern */
M2C_UNK func_004CD3E8(void *, M2C_UNK ***, M2C_UNK ***); /* extern */
M2C_UNK func_004CDED4(M2C_UNK **, M2C_UNK);         /* extern */
M2C_UNK func_004CDF24(void *);                      /* extern */
M2C_UNK func_004CE030(s32);                         /* extern */
M2C_UNK func_004CE074(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_004CE128(M2C_UNK **);                  /* extern */
M2C_UNK func_004CEB08(M2C_UNK **);                  /* extern */
M2C_UNK ***func_004CEBD4(M2C_UNK **, void *);       /* extern */
M2C_UNK func_004CEFA8(s32);                         /* extern */
M2C_UNK func_004CF5C8(void *);                      /* extern */
M2C_UNK func_00626C68(M2C_UNK **);                  /* extern */
M2C_UNK func_00626C70(s128 *);                      /* extern */
M2C_UNK func_00626D48(void *, s128 *);              /* extern */
M2C_UNK func_00626F38(s32, void *, s128 *);         /* extern */
M2C_UNK func_00626F40(M2C_UNK **);                  /* extern */
M2C_UNK func_00626FB0(M2C_UNK **, M2C_UNK **);      /* extern */
M2C_UNK func_00627128(M2C_UNK **, s128 *, s128 *);  /* extern */
M2C_UNK func_00627248(s32, M2C_UNK **, u32);        /* extern */
M2C_UNK func_00627600(M2C_UNK **, M2C_UNK **, u32); /* extern */
M2C_UNK func_00627718(M2C_UNK **, s32);             /* extern */
s32 func_00627E60(M2C_UNK **, M2C_UNK **);          /* extern */
s32 func_00627EB0(M2C_UNK **, M2C_UNK *);           /* extern */
M2C_UNK func_00627FC0(void *, s128 *);              /* extern */
M2C_UNK *malloc(M2C_UNK);                           /* extern */
s32 memcmp(M2C_UNK *, M2C_UNK *, u32);              /* extern */
M2C_UNK memcpy(void *, M2C_UNK **, M2C_UNK **);     /* extern */
M2C_UNK memmove(void *, M2C_UNK **, M2C_UNK **);    /* extern */
M2C_UNK memset(M2C_UNK, s32);                       /* extern */
M2C_UNK sceClose(s32);                              /* extern */
M2C_UNK sceLseek(s32, s32, M2C_UNK);                /* extern */
s32 sceOpen(s32, M2C_UNK);                          /* extern */
s32 sceWrite(s32, s32, s32);                        /* extern */
M2C_UNK sprintf(M2C_UNK **, M2C_UNK *, s32);        /* extern */
M2C_UNK strcpy(void *, M2C_UNK **);                 /* extern */
u32 strlen(M2C_UNK **);                             /* extern */
M2C_UNK **func_001EA804();                          /* static */
void func_001EAC28(s32 arg0);                       /* static */
void func_001ED364();                               /* static */
s32 func_001EE6E4(void *arg0);                      /* static */
void func_001EF084(M2C_UNK **arg0, M2C_UNK **);     /* static */
void func_001EF430(M2C_UNK **arg0, void **arg1);    /* static */
M2C_UNK **func_001EF938(void *arg0, M2C_UNK **arg1); /* static */
void func_001EFCE0(M2C_UNK **arg0);                 /* static */
extern u8 D_006354F6;
extern s32 D_0063F7E8;
extern s32 D_0063F8DC;
extern void *D_0063F8E0;
extern M2C_UNK D_0063F8E8;
extern void *D_0063F8EC;
extern s32 D_0063F918;
extern u8 D_0063F93C;
extern M2C_UNK D_0063F940;
extern M2C_UNK ***D_0063F968;
extern M2C_UNK **D_0063F96C;
extern s32 D_0063F970;
extern M2C_UNK **D_0063F974;
extern M2C_UNK D_0063F980;
extern s32 D_0063F984;
extern M2C_UNK D_0063F990;
extern s32 D_0063F9B8;
extern s32 D_0063F9BC;
extern void *D_00649434;
extern M2C_UNK D_006496F8;
extern u32 D_00649DC4;
extern M2C_UNK D_006A3638;
extern M2C_UNK D_006A5B18;
extern M2C_UNK D_006A5B48;
extern M2C_UNK D_006AD4A0;
extern M2C_UNK D_006AD538;
extern M2C_UNK D_006AD570;
extern M2C_UNK D_006AD5A8;
extern M2C_UNK D_006AD5E0;
extern M2C_UNK D_006AD618;
extern M2C_UNK D_006AD688;
extern M2C_UNK D_006AD7B8;
extern M2C_UNK D_006AD7F0;
extern M2C_UNK D_006AD828;
extern s128 D_006DB430;
extern M2C_UNK D_006DB440;
extern s128 D_006DB448;
extern s128 D_006DB450;
extern s128 D_006DB458;
extern M2C_UNK D_006DB490;
extern s64 D_006DB4A8;
extern f32 D_006DB4B0;
extern f32 D_006DB4B4;
extern f32 D_006DB4B8;
extern f32 D_006DB4BC;
extern f32 D_006DB4C0;
extern f32 D_006DB4C4;
extern f32 D_006DB4C8;
extern f32 D_006DB4CC;
extern s128 D_006DB660;
extern M2C_UNK D_006DB668;
extern f32 D_006DB66C;
extern f32 D_006DB670;
extern M2C_UNK D_006DB680;
extern M2C_UNK D_006DB688;
extern M2C_UNK D_006DB690;
extern M2C_UNK D_006DB698;
extern M2C_UNK D_006DB6A8;
extern M2C_UNK D_006DB6B0;
extern f32 D_006DB710;
extern f32 D_006DB74C;
extern f32 D_006DB750;
extern f32 D_006DB754;
extern M2C_UNK *D_006DB780;
extern f32 D_006DB790;
extern f32 D_006DB794;
extern f32 D_006DB79C;
extern f32 D_006DB7A0;
extern f32 D_006DB7A4;
extern f32 D_006DB7A8;
extern M2C_UNK D_006DB7F0;
extern M2C_UNK D_006DB810;
extern M2C_UNK D_006DB828;
extern M2C_UNK D_006DB830;
extern M2C_UNK D_006DB8A0;
extern M2C_UNK D_006DB920;
extern M2C_UNK D_006DBA60;
extern s128 D_006DBA80;
extern s128 D_006DBAA0;
extern M2C_UNK D_006DBAC0;
extern M2C_UNK D_006DBAD0;
extern f32 D_006DBBEC;
extern M2C_UNK D_006DBC10;
extern s128 D_006DBC68;
extern s128 D_006DBC78;
extern s128 D_006DBC88;
extern s128 D_006DBC98;
extern s128 D_006DBCA8;
extern s128 D_006DBCB8;
extern s128 D_006DBCD0;
extern M2C_UNK D_006DBCF0;
extern s128 D_006DBD00;
extern s128 D_006DBD48;
extern M2C_UNK D_006DBE28;
extern M2C_UNK D_006DBE38;
extern M2C_UNK D_006DBE48;
extern M2C_UNK D_006DBE50;
extern M2C_UNK D_006DBE58;
extern M2C_UNK D_006DBE70;
extern f32 D_006DBF54;
extern M2C_UNK D_006DC310;
extern M2C_UNK D_006DC328;
extern M2C_UNK D_006DC340;
extern M2C_UNK *D_006DC354;
extern s128 D_006DC398;
extern M2C_UNK D_006DC3E8;
extern M2C_UNK D_006DC408;
extern M2C_UNK D_006DC418;
extern u32 D_0072BFB0;
extern u8 D_0072BFB4;
extern void *D_0072C7A0;
extern s8 D_0072C7D8;
extern s8 D_00735B70;
extern s128 D_00735B80;
extern void *D_0073A050;
extern s8 D_0073A068;
extern s8 D_0073A070;
extern s128 D_0073A080;
extern s128 D_0073A090;
extern M2C_UNK D_0073A0A8;
extern M2C_UNK D_0073A0E4;
extern M2C_UNK D_0073A1B8;
extern void *D_00771798;
extern M2C_UNK D_00771CC0;
extern M2C_UNK D_00772900;
/*
Decompilation failure in function func_001E53D8:
Found jr instruction at _chunk_177055.s line 4207, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_001E68B4:
Found jr instruction at _chunk_177055.s line 4735, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/

void func_001EAFEC(void *arg0) {
#ifdef VERSION_SCPS_15096
    const int nameOffset = 0x28;
#else
    const int nameOffset = 0x2C;
#endif
    u8 sp[0x10];
    M2C_UNK **var_s2;
    s32 var_s3;
    void *var_s0;
    void *var_s1;

    var_s1 = arg0;
    var_s2 = arg0 + nameOffset;
    var_s3 = arg0 + 0x10;
    var_s0 = M2C_FIELD(arg0, void **, 0);
    if (var_s0 != NULL) {
        func_004CDF24(var_s0);
        func_0041A3B0(var_s0);
    }
    func_00626D48(M2C_FIELD(var_s1, s32 *, nameOffset) - 0xC, sp);
    func_00626C70(sp);
    func_00626C68(var_s2);
    func_004CE074(M2C_FIELD(var_s1, s32 *, 0x10), M2C_FIELD(var_s1, s32 *, 0x14), 0);
    func_004CE030(var_s3);
}
