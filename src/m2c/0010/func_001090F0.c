#include "common.h"
#include "m2c_macros.h"

s32 DIntr();                                        /* extern */
M2C_UNK _ZN10FileSystem9cacheFileEv(void *);        /* extern */
u32 func_001014A8(s64);                             /* extern */
M2C_UNK func_00101574();                            /* extern */
void *func_00102018(s32);                           /* extern */
M2C_UNK func_001024CC(void *);                      /* extern */
M2C_UNK func_00102608(void *);                      /* extern */
M2C_UNK func_00109344(void *);                      /* extern */
M2C_UNK func_0010CD14(s32);                         /* extern */
M2C_UNK func_0010CD9C(s32);                         /* extern */
M2C_UNK func_0010E734(void *);                      /* extern */
M2C_UNK func_0012FA8C(void *);                      /* extern */
M2C_UNK func_0015C07C(s32, M2C_UNK **);             /* extern */
M2C_UNK func_0015C098(s32, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_0015C0B4(s32, M2C_UNK *);              /* extern */
s32 func_0015C1E8();                                /* extern */
M2C_UNK func_0015DB9C(M2C_UNK *);                   /* extern */
M2C_UNK func_0015DC24(M2C_UNK *);                   /* extern */
M2C_UNK func_0015DC68(M2C_UNK *, M2C_UNK **, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_0015F580(void **, M2C_UNK);            /* extern */
void *func_0015FAF4(s32, void *, s32, M2C_UNK);     /* extern */
s32 func_0015FE7C(s32);                             /* extern */
M2C_UNK func_001664B8();                            /* extern */
f32 func_00168DAC();                                /* extern */
M2C_UNK func_00168DF0();                            /* extern */
M2C_UNK func_0016F0CC(s32);                         /* extern */
M2C_UNK *func_0016F0D8(s32);                        /* extern */
M2C_UNK func_0017E988(void *, f32, f32, f32);       /* extern */
M2C_UNK func_0017F138(void *, f32);                 /* extern */
M2C_UNK func_0017FCBC(void *, M2C_UNK *, M2C_UNK *, f32, f32, f32, f32, M2C_UNK, M2C_UNK); /* extern */
void **func_00181598(void **);                      /* extern */
s128 func_00183398(void *, s128);                   /* extern */
M2C_UNK func_00184910(void *);                      /* extern */
M2C_UNK func_0018498C(void *, M2C_UNK);             /* extern */
M2C_UNK func_00184A34(void *);                      /* extern */
M2C_UNK func_00184B8C(void *, void *);              /* extern */
s32 func_00184BFC(void *, void *, M2C_UNK, M2C_UNK); /* extern */
s32 func_001866C0(s32, void *, s32, M2C_UNK *);     /* extern */
M2C_UNK func_001892C4(void *, M2C_UNK);             /* extern */
M2C_UNK func_00189A2C(s32, M2C_UNK);                /* extern */
void *func_0018A09C(void *, M2C_UNK);               /* extern */
M2C_UNK func_0018B5E8(void *, M2C_UNK, M2C_UNK *);  /* extern */
M2C_UNK func_0018C12C(s32, void *, s128 *, f32, s128, s128); /* extern */
s128 func_00195E50(void *, s128);                   /* extern */
s32 func_001B6DE4(void *, f32);                     /* extern */
s32 func_001D9DE8(s32);                             /* extern */
M2C_UNK func_001D9EBC(void *, s32);                 /* extern */
void **func_001DA1D4(void *);                       /* extern */
s32 func_001DAC20();                                /* extern */
s32 func_001DB240(M2C_UNK *, void *, s32, s32);     /* extern */
void *func_001DB9A4(s32, M2C_UNK);                  /* extern */
s32 func_001DD6B0();                                /* extern */
M2C_UNK func_001DD930(void **, void *, s32, M2C_UNK); /* extern */
M2C_UNK func_001DDB60(void **);                     /* extern */
M2C_UNK func_001E1CD8(void *);                      /* extern */
M2C_UNK func_001E1D84(void *);                      /* extern */
M2C_UNK func_001E1E6C(void *);                      /* extern */
s32 func_001E39C4(s32);                             /* extern */
M2C_UNK func_001E39CC(s32);                         /* extern */
s128 func_001E3F80(s32);                            /* extern */
M2C_UNK func_001E74AC(s32, f32);                    /* extern */
M2C_UNK func_001E7614(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK func_001E8884(M2C_UNK *, void *);           /* extern */
M2C_UNK func_001E9320();                            /* extern */
M2C_UNK func_001EF084(void *, s32);                 /* extern */
M2C_UNK func_001F28C4(s32 *, void **, M2C_UNK);     /* extern */
M2C_UNK func_001F7A90(s32, s32, s32, s32);          /* extern */
M2C_UNK func_001F7B18(s32, s32, s32, s32);          /* extern */
M2C_UNK func_0020AE70(M2C_UNK *, M2C_UNK, s32);     /* extern */
M2C_UNK func_0020C0F8(f32, f32, f32, M2C_UNK);      /* extern */
M2C_UNK func_0021AF94(s32);                         /* extern */
s32 func_0021B788(s32, s128, M2C_UNK);              /* extern */
M2C_UNK func_0021BEA8(s32, s128, s128, void *);     /* extern */
s32 func_0022827C(s32);                             /* extern */
M2C_UNK func_00228BA0(s32 *, s32, s32);             /* extern */
M2C_UNK func_0022EFB0(void *, f32);                 /* extern */
M2C_UNK func_0022EFC4(void *, f32);                 /* extern */
s32 func_0022EFE8(void *);                          /* extern */
M2C_UNK func_0022EFF0(void *);                      /* extern */
f32 func_00239590(f32, f32, f32);                   /* extern */
M2C_UNK func_0023DD94(void *, s32, s32);            /* extern */
M2C_UNK func_00248674(s32, void *);                 /* extern */
M2C_UNK func_0024DA28(M2C_UNK *);                   /* extern */
M2C_UNK func_0024DAC0(M2C_UNK *);                   /* extern */
s32 func_0024DBAC(M2C_UNK *);                       /* extern */
M2C_UNK func_0024DC54(M2C_UNK *);                   /* extern */
s32 func_0024DC68(M2C_UNK *);                       /* extern */
s32 func_0024F5F8(M2C_UNK);                         /* extern */
M2C_UNK func_00252B70(s32, s32, s32, M2C_UNK);      /* extern */
M2C_UNK func_00252BC4(s32, M2C_UNK *, s32, M2C_UNK *); /* extern */
s32 func_00252C18(s32);                             /* extern */
void *func_00252CD8(s32, s32, s32);                   /* extern */
s32 func_00252CF0(s32, M2C_UNK);                    /* extern */
void *func_00252D10(s32, s32);                      /* extern */
M2C_UNK func_00252D28(s32, s32, s32, M2C_UNK);      /* extern */
s32 func_00252E1C();                                /* extern */
void *func_00256F00(void *);                        /* extern */
s32 func_00257614(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 func_0025B1E0(void **);                         /* extern */
M2C_UNK func_0025B2AC(void **);                     /* extern */
M2C_UNK func_0025D074(void *);                      /* extern */
s32 func_0025D3CC(void *, M2C_UNK);                 /* extern */
s32 *func_0025F0CC();                               /* extern */
M2C_UNK func_0025F3DC(s32 *, s32, M2C_UNK **, f32, f32); /* extern */
M2C_UNK func_0025F5DC(void ***, s32);               /* extern */
M2C_UNK func_0026DD4C(void *, s32);                 /* extern */
M2C_UNK func_0026DDC8(void *);                      /* extern */
M2C_UNK func_0026DF50(void *);                      /* extern */
M2C_UNK func_0026E704(void *, s32);                 /* extern */
M2C_UNK func_0026E7D8(void *);                      /* extern */
M2C_UNK func_0026EA64(void *);                      /* extern */
M2C_UNK func_00275344(void *, s32, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00276234(void *, s128 *);              /* extern */
M2C_UNK func_00276538(void *, M2C_UNK);             /* extern */
M2C_UNK func_00276D7C(s32, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00276F68(s32, s128 *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00277138(s32, s128 *, s128 *);         /* extern */
s32 func_00277D0C(s32, void *, s128 *);             /* extern */
M2C_UNK func_0028552C(s32 *, s128, s32, M2C_UNK, f32); /* extern */
M2C_UNK func_002885D8(M2C_UNK, M2C_UNK *);          /* extern */
s32 func_00288684(M2C_UNK, M2C_UNK *, s32, s32, s32); /* extern */
void *func_002886C0(M2C_UNK);                       /* extern */
M2C_UNK func_002889A8(void *, M2C_UNK, M2C_UNK, f32, f32); /* extern */
M2C_UNK func_00288AB0(void *, s32, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00288BD4(void *, M2C_UNK, M2C_UNK);    /* extern */
M2C_UNK func_0028EBAC(void *, M2C_UNK, M2C_UNK, f32); /* extern */
M2C_UNK func_0029023C(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_0035AB88(s128 *, M2C_UNK *, s128, s128); /* extern */
M2C_UNK func_0035E638(s32, M2C_UNK);                /* extern */
M2C_UNK func_0035E678(s32, f32);                    /* extern */
M2C_UNK func_00362178(s128 *);                      /* extern */
M2C_UNK func_0036252C(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_003679A4(s32, f32);                    /* extern */
f32 func_0036DA14(f32);                             /* extern */
f32 func_0036DBF4(f32);                             /* extern */
s32 func_0036EDAC(s32, M2C_UNK *, M2C_UNK *);       /* extern */
M2C_UNK func_0036EDE8(s32);                         /* extern */
s32 func_003704E8(s32);                             /* extern */
s32 func_0037052C(s32);                             /* extern */
s32 func_003705AC();                                /* extern */
s32 func_0038AA78(M2C_UNK *, M2C_UNK);              /* extern */
M2C_UNK func_0038D2DC(void **, s32);                /* extern */
M2C_UNK func_0038D4FC(void **);                     /* extern */
M2C_UNK func_0038D610(void **, M2C_UNK);            /* extern */
M2C_UNK func_0038D9CC(void **, M2C_UNK);            /* extern */
M2C_UNK func_0038EBB8(void **, f32, f32);           /* extern */
M2C_UNK func_0038F10C(void **, f32);                /* extern */
M2C_UNK func_0038F3CC(void **, f32);                /* extern */
M2C_UNK func_0038F560(void **, f32);                /* extern */
M2C_UNK func_0038F858(void **, f32, f32, f32);      /* extern */
s32 func_0038FCC4(void **, M2C_UNK *, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_003C0A28();                            /* extern */
M2C_UNK func_00415988(M2C_UNK *);                   /* extern */
M2C_UNK func_004159F8(M2C_UNK *, void *);           /* extern */
M2C_UNK func_0041A3B0(void **);                     /* extern */
void **func_0041B800(M2C_UNK);                      /* extern */
s32 func_0041B8B0(M2C_UNK);                         /* extern */
M2C_UNK func_00432630(M2C_UNK *, M2C_UNK, s32, s64 *); /* extern */
M2C_UNK func_00435D60(M2C_UNK);                     /* extern */
M2C_UNK func_004363D8(void *, void *);              /* extern */
M2C_UNK func_0043FBF0(void *);                      /* extern */
M2C_UNK func_00441F40(s128 *, s32);                 /* extern */
M2C_UNK func_0044BD3C(f32, f32, f32, f32);          /* extern */
M2C_UNK func_0044BE94(s32 *);                       /* extern */
s128 func_0044C3C8(M2C_UNK, f32);                   /* extern */
M2C_UNK func_0048C0C0(void *, s32 *);               /* extern */
M2C_UNK func_0049A688(M2C_UNK *);                   /* extern */
M2C_UNK func_0049C0A4(void **, void *, void *, void *); /* extern */
M2C_UNK func_0049CFA0(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_0049E710(void *, M2C_UNK, M2C_UNK, void *); /* extern */
f32 func_0049E974(M2C_UNK);                         /* extern */
M2C_UNK func_0049FEAC(void **, void **, void **);   /* extern */
M2C_UNK func_004A009C(M2C_UNK *, void **);          /* extern */
M2C_UNK func_004C594C(void *);                      /* extern */
M2C_UNK func_004C59CC(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_004C5A28(void **, void **);            /* extern */
M2C_UNK func_004C5AFC(s32, s32);                    /* extern */
M2C_UNK func_004CDAAC(void **, void *, void *, void *); /* extern */
M2C_UNK func_004EC388(void *, s32, void *);         /* extern */
M2C_UNK func_004ECEBC(s32, void *);                 /* extern */
M2C_UNK func_004ED0B4(s32 *);                       /* extern */
M2C_UNK func_004ED104(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_004FDDFC(void *, void *, s128, s128, s128, s128, s128, s128, s128, s128, s32, s32); /* extern */
M2C_UNK func_00626C68(void **);                     /* extern */
M2C_UNK func_00626C70(M2C_UNK *);                   /* extern */
M2C_UNK func_00626D48(void *, M2C_UNK *);           /* extern */
M2C_UNK func_00626D78(void **, M2C_UNK, s32, M2C_UNK); /* extern */
M2C_UNK func_00626FB0(void **, void **, void **);   /* extern */
M2C_UNK func_00627128(void **, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_00627600(void **, M2C_UNK *, u32);     /* extern */
M2C_UNK func_00627718(void **, s32);                /* extern */
M2C_UNK func_00627A78(void **, void *, void *, M2C_UNK); /* extern */
u32 func_00627C68(void **, M2C_UNK *, s32, u32);    /* extern */
s32 func_00627E60(void **, void **);                /* extern */
M2C_UNK func_00627FC0(void *, M2C_UNK *);           /* extern */
s32 memcmp(void *, void *, u32);                    /* extern */
M2C_UNK memmove(s32 *, void *, s32);                /* extern */
M2C_UNK memset(s32, M2C_UNK, M2C_UNK);              /* extern */
M2C_UNK sceScfGetDateNotation();                    /* extern */
M2C_UNK strcat(M2C_UNK *, M2C_UNK *);               /* extern */
s32 strcmp(s32, s32);                               /* extern */
M2C_UNK strcpy(M2C_UNK *, s32);                     /* extern */
u32 strlen(M2C_UNK *);                              /* extern */
s32 strncmp(M2C_UNK *, M2C_UNK *, M2C_UNK);         /* extern */
extern M2C_UNK D_00631A70;
extern f32 D_00635488;
extern s32 D_006354CC;
extern u8 D_006354D0;
extern u8 D_006354E0;
extern u8 D_006354EA;
extern void *D_0063D568;
extern s32 D_0063D56C;
extern M2C_UNK D_0063D840;
extern u8 D_006465A1;
extern s32 D_006465C4;
extern void **D_006465C8;
extern f32 D_006465CC;
extern s8 D_00647990;
extern s32 D_00647C38;
extern void *D_00649394;
extern s32 D_00649910;
extern s32 D_00649DC4;
extern s32 D_006981A8;
extern M2C_UNK D_00699D38;
extern s64 D_006A2F28;
extern void **D_006A3320;
extern M2C_UNK D_006A3638;
extern M2C_UNK D_006A3B50;
extern M2C_UNK D_006A5C10;
extern M2C_UNK D_006A6048;
extern M2C_UNK D_006A66F8;
extern M2C_UNK D_006A6BC8;
extern M2C_UNK D_006AC8C0;
extern M2C_UNK D_006AD538;
extern M2C_UNK D_006ADD00;
extern M2C_UNK D_006ADD18;
extern M2C_UNK D_006ADD48;
extern M2C_UNK D_006AE5F0;
extern M2C_UNK D_006AE628;
extern M2C_UNK D_006AE640;
extern M2C_UNK D_006AEB08;
extern M2C_UNK D_006AF0B0;
extern M2C_UNK D_006AF370;
extern M2C_UNK D_006AF4B0;
extern M2C_UNK D_006B9B00;
extern M2C_UNK D_006B9B20;
extern M2C_UNK D_006B9B60;
extern M2C_UNK D_006BA3E0;
extern M2C_UNK D_006C4048;
extern M2C_UNK D_006C4068;
extern M2C_UNK D_006C62B0;
extern f32 D_006C62BC;
extern f32 D_006C62C0;
extern f32 D_006C62C4;
extern f32 D_006C62C8;
extern f32 D_006C62CC;
extern f32 D_006C62D0;
extern f32 D_006C62D4;
extern f32 D_006CDA34;
extern f32 D_006CDA38;
extern M2C_UNK D_006CDC10;
extern M2C_UNK D_006CDDC8;
extern f32 D_006CE8B8;
extern f32 D_006CF010;
extern f32 D_006CF014;
extern f32 D_006CF018;
extern f32 D_006CF01C;
extern f32 D_006CF020;
extern f32 D_006CF024;
extern f32 D_006CF028;
extern f32 D_006CF02C;
extern s128 D_006CFDE0;
extern M2C_UNK D_006D1D68;
extern M2C_UNK D_006D1D78;
extern M2C_UNK D_006D1D88;
extern M2C_UNK D_006D1D98;
extern M2C_UNK D_006D2290;
extern M2C_UNK D_006D22A0;
extern M2C_UNK D_006D22B0;
extern s128 D_006D3270;
extern s128 D_006D3280;
extern s128 D_006D3290;
extern f32 D_006D47C4;
extern f32 D_006D47C8;
extern M2C_UNK D_006D5250;
extern f32 D_006D5270;
extern s128 D_006D6390;
extern s128 D_006D63A0;
extern f32 D_006D63B0;
extern f32 D_006D63B4;
extern M2C_UNK D_006DB430;
extern M2C_UNK D_006DB440;
extern M2C_UNK D_006DB448;
extern M2C_UNK D_006DB450;
extern M2C_UNK D_006DB458;
extern M2C_UNK D_006DB828;
extern M2C_UNK D_006DC5D8;
extern M2C_UNK D_006DC5E0;
extern M2C_UNK D_006DC5E8;
extern M2C_UNK D_006DC5F8;
extern f32 D_006DC604;
extern f32 D_006DC608;
extern M2C_UNK D_006DC838;
extern M2C_UNK D_006DC850;
extern M2C_UNK D_006DD658;
extern M2C_UNK D_006DD668;
extern f32 D_006DD670;
extern f32 D_006DD674;
extern f32 D_006DD678;
extern M2C_UNK D_006DDE90;
extern M2C_UNK D_006DDE98;
extern f32 D_006DDFB8;
extern f32 D_006DDFBC;
extern f32 D_006DDFC0;
extern M2C_UNK D_006E0008;
extern M2C_UNK D_006E0020;
extern M2C_UNK D_006E0030;
extern M2C_UNK D_006E6D38;
extern M2C_UNK D_006E6D48;
extern M2C_UNK D_006E6D50;
extern M2C_UNK D_006E6D58;
extern M2C_UNK D_006E6D60;
extern M2C_UNK D_006E8480;
extern M2C_UNK D_006E8490;
extern M2C_UNK D_006E8630;
extern f32 D_006E866C;
extern f32 D_006E8670;
extern f32 D_006E8674;
extern f32 D_006E8678;
extern f32 D_006E867C;
extern f32 D_006E9F28;
extern f32 D_006E9F2C;
extern f32 D_006E9F30;
extern f32 D_006E9F34;
extern f32 D_006E9F38;
extern f32 D_006E9F3C;
extern f32 D_006E9F40;
extern f32 D_006E9F44;
extern f32 D_006E9F48;
extern f32 D_006E9F4C;
extern f32 D_006E9F50;
extern f32 D_006E9F54;
extern f32 D_006E9F58;
extern f32 D_006EAE20;
extern M2C_UNK D_006EB780;
extern M2C_UNK D_006EB788;
extern M2C_UNK D_006EB958;
extern M2C_UNK D_006EB968;
extern M2C_UNK D_006EB970;
extern M2C_UNK D_006EB988;
extern M2C_UNK D_006EB998;
extern M2C_UNK D_006EB9A8;
extern M2C_UNK D_006EB9B0;
extern M2C_UNK D_006EB9C0;
extern M2C_UNK D_006EB9D0;
extern M2C_UNK D_006EB9E8;
extern M2C_UNK D_006EB9F8;
extern M2C_UNK D_006EBA08;
extern M2C_UNK D_006EBA18;
extern M2C_UNK D_006EBA30;
extern M2C_UNK D_006EBA48;
extern M2C_UNK D_006EBA58;
extern M2C_UNK D_006EBA60;
extern s32 D_0072BFB0;
extern u8 D_0072BFB4;
extern s8 D_0072C7A0;
extern s128 D_00732080;
extern s8 D_00732148;
extern M2C_UNK *D_007321E0;
extern s128 D_00732B10;
extern s8 D_00732FA0;
extern s8 D_00732FA8;
extern s8 D_00732FB0;
extern s8 D_00732FB8;
extern s128 D_00732FC0;
extern s128 D_00732FE0;
extern s128 D_00733000;
extern s128 D_00733020;
extern s8 D_007331C0;
extern s8 D_007331C8;
extern s8 D_007331D0;
extern s128 D_007331E0;
extern s128 D_00733200;
extern s128 D_00733220;
extern s8 D_00733B98;
extern M2C_UNK D_00733BB0;
extern M2C_UNK D_00734520;
extern M2C_UNK D_007346E0;
extern s8 D_00734988;
extern M2C_UNK *D_007349E8;
extern s8 D_00735B10;
extern M2C_UNK D_00735B30;
extern s8 D_00735B70;
extern s128 D_00735B80;
extern s8 D_0073F4E8;
extern s128 D_0073F4F0;
extern M2C_UNK D_00771798;
extern M2C_UNK D_00772900;
/*
Decompilation failure in function func_001F0328:
Found jr instruction at _chunk_648.s line 3682, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/


void func_001090F0(s32 *arg0)
{
  s32 var_s1;
  s32 var_t6;
  void *var_s0;
  var_t6 = 0;
  if (D_006354EA != 0)
  {
    var_t6 = D_006354E0 == 0;
  }
  if (var_t6 & 0xFF)
  {
    var_s1 = 0;
    if ((*arg0) > 0)
    {
      var_s0 = arg0;
      var_s0 = var_s0 + 0x10;
      do
      {
        var_s1 += 1;
        func_00109344(var_s0);
        var_s0 += 0x80;
      }
      while (var_s1 < (*arg0));
    }
  }
}
