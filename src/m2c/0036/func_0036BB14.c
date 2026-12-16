#include "common.h"
#include "m2c_macros.h"

s32 DIntr();                                        /* extern */
M2C_UNK LoadExecPS2(s32, M2C_UNK, void *);          /* extern */
s32 XML_ParserCreate(M2C_UNK);                      /* extern */
M2C_UNK XML_ParserFree(s32);                        /* extern */
M2C_UNK XML_SetCharacterDataHandler(s32, M2C_UNK *); /* extern */
M2C_UNK XML_SetCommentHandler(s32, M2C_UNK *);      /* extern */
M2C_UNK XML_SetElementHandler(s32, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK XML_SetUserData(s32, void *);               /* extern */
u32 deflate(void *, M2C_UNK);                       /* extern */
M2C_UNK deflateEnd(void *);                         /* extern */
s32 deflateInit2_(void *, s32, M2C_UNK, M2C_UNK, s32, s32, s32 *, s32); /* extern */
s32 func_0015DA88();                                /* extern */
M2C_UNK func_0015DAD0(s32, s64);                    /* extern */
M2C_UNK func_0015DAD8(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK func_0015DAE0(s32, M2C_UNK);                /* extern */
M2C_UNK func_0015DAE8(s32, M2C_UNK *, M2C_UNK *);   /* extern */
M2C_UNK func_001DA880(M2C_UNK *, s32, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_001DAC20(M2C_UNK *, void *, M2C_UNK *, s32 *); /* extern */
s32 func_001DD6B0();                                /* extern */
M2C_UNK func_001DD930(M2C_UNK **, void *, s32, M2C_UNK); /* extern */
M2C_UNK func_001DDB60(M2C_UNK **);                  /* extern */
M2C_UNK *func_001EEE34();                           /* extern */
M2C_UNK func_001EF084(void *, s32);                 /* extern */
M2C_UNK *func_001EFA28(s32, M2C_UNK *);             /* extern */
M2C_UNK func_001F23F0(s32, M2C_UNK);                /* extern */
M2C_UNK func_001F24D4(s32);                         /* extern */
s32 func_001F273C(s32);                             /* extern */
M2C_UNK func_0020AE70(M2C_UNK **, M2C_UNK *, void *, void *); /* extern */
s32 func_0020B130(void *, s128, s128, s128, s128, s128, s128, s128, s128); /* extern */
void **func_0020B150(void *);                       /* extern */
void **func_00221644();                             /* extern */
s32 func_002216C0(s32);                             /* extern */
M2C_UNK func_00234FEC(M2C_UNK, void *, void *);     /* extern */
M2C_UNK func_0024DA28(M2C_UNK *);                   /* extern */
M2C_UNK func_0024DAC0(M2C_UNK *);                   /* extern */
s32 func_0024DC84(M2C_UNK *, s32);                  /* extern */
M2C_UNK func_00252BC4(s32, M2C_UNK *, s32, M2C_UNK *); /* extern */
s32 func_00252E1C();                                /* extern */
s32 func_002559A0();                                /* extern */
M2C_UNK func_00267F8C(s32, s128 *);                 /* extern */
M2C_UNK func_0026D030(M2C_UNK *);                   /* extern */
M2C_UNK func_0026D0D0(M2C_UNK *, s32);              /* extern */
s32 func_0026D120(M2C_UNK *);                       /* extern */
M2C_UNK **func_0026D214(M2C_UNK *, s32);            /* extern */
M2C_UNK func_0026DD4C(void *, s32);                 /* extern */
M2C_UNK func_0026DDC8(void *);                      /* extern */
M2C_UNK func_0026DF38(void *, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_002721C4(s128 *, void *);              /* extern */
void *func_0027240C(s32, s128 *, s128, s128);       /* extern */
void *func_0027F8CC(s32, s128 *, s128 *, M2C_UNK);  /* extern */
s32 func_00281870();                                /* extern */
s32 func_00281994(s32);                             /* extern */
M2C_UNK func_0028572C(M2C_UNK, s128, s128 *, s128); /* extern */
M2C_UNK func_00288498(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
M2C_UNK func_00288530(M2C_UNK);                     /* extern */
void *func_00359E74(s128 *, M2C_UNK);               /* extern */
M2C_UNK func_0035AB88(s128 *, M2C_UNK *);           /* extern */
M2C_UNK func_0035B0A8(s32, s128 *);                 /* extern */
M2C_UNK func_0035FE34(M2C_UNK **);                  /* extern */
M2C_UNK func_00360040(M2C_UNK **, M2C_UNK *, s32, M2C_UNK); /* extern */
M2C_UNK *func_00360108(M2C_UNK **, u32, void *, s32); /* extern */
M2C_UNK func_00361AD4(M2C_UNK **);                  /* extern */
M2C_UNK func_003622A8(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_00362CD4(s32);                         /* extern */
M2C_UNK func_00362D14(s32, M2C_UNK);                /* extern */
M2C_UNK func_00362D64(s32);                         /* extern */
s32 func_00363924();                                /* extern */
s32 func_00369918(s32);                             /* extern */
M2C_UNK func_0036A098(s32, M2C_UNK *, s32, M2C_UNK *); /* extern */
s32 func_0036B250();                                /* extern */
s32 func_0036B264();                                /* extern */
M2C_UNK func_0036C178(s32, s32, s32, M2C_UNK);      /* extern */
M2C_UNK func_0036C8EC(s32);                         /* extern */
M2C_UNK func_0036CB04(void *, s32);                 /* extern */
M2C_UNK func_0036CB84(void *, s32);                 /* extern */
M2C_UNK func_0036CCC0(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_0036D07C(s32 *);                       /* extern */
M2C_UNK func_0036D134(s32 *);                       /* extern */
s32 *func_0036D6F4(s32 *, void *);                  /* extern */
M2C_UNK func_0036DA14(f32);                         /* extern */
f32 func_0036DF78(f32);                             /* extern */
M2C_UNK func_0036E294(s32, s32);                    /* extern */
s32 func_0036EC30();                                /* extern */
s32 *func_0036EDAC(s32, M2C_UNK *, M2C_UNK *);      /* extern */
M2C_UNK func_0036EDE8(s32 *);                       /* extern */
M2C_UNK func_0036EE38();                            /* extern */
s32 func_0036F10C(M2C_UNK **);                      /* extern */
M2C_UNK func_0036F380(M2C_UNK *, s32);              /* extern */
s32 func_0036F4AC();                                /* extern */
f32 func_0036F548(M2C_UNK *, M2C_UNK, f32);         /* extern */
M2C_UNK func_0036F5F4(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 func_0037052C(M2C_UNK *);                       /* extern */
M2C_UNK func_00370560(M2C_UNK *, M2C_UNK *);        /* extern */
s32 func_003705AC();                                /* extern */
s32 func_00370A08(s8 *, s32);                       /* extern */
s8 *func_00370EE4(s8 *, void *, s32 *);             /* extern */
s8 *func_00370F24(s8 *, void *, s128 *);            /* extern */
M2C_UNK func_0037446C(void *, void *, s32);         /* extern */
M2C_UNK func_003755E0(s128, s128);                  /* extern */
M2C_UNK func_0037629C();                            /* extern */
M2C_UNK func_0037662C(M2C_UNK **, M2C_UNK **);      /* extern */
M2C_UNK func_00379B9C(void *, s128 *, M2C_UNK);     /* extern */
s64 func_003B11D0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32); /* extern */
s32 func_003D15C8(void *, M2C_UNK *, M2C_UNK *, M2C_UNK, s32, s32, u32, s32, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_003D2F78(void *);                      /* extern */
M2C_UNK func_003D6DE8(s32, M2C_UNK *);              /* extern */
s32 func_003F6440(s32, s32, M2C_UNK);               /* extern */
int func_003F64B8(s32);                             /* extern */
M2C_UNK func_00400530(M2C_UNK, M2C_UNK *);          /* extern */
s32 func_00402E38(M2C_UNK *);                       /* extern */
M2C_UNK func_00402F18(s32, s32);                    /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK **func_0041B800(M2C_UNK, s128);             /* extern */
s32 *func_0041B8B0(s32);                            /* extern */
M2C_UNK func_00435D60(M2C_UNK);                     /* extern */
M2C_UNK func_0043DF80(s32);                         /* extern */
M2C_UNK func_0043FBF0(s32);                         /* extern */
M2C_UNK func_00441F40(s128 *);                      /* extern */
M2C_UNK func_00441F70(s128 *, s128 *, s128 *);      /* extern */
M2C_UNK func_0044C3C8(M2C_UNK, f32);                /* extern */
M2C_UNK func_00462F48(s32, void *, s128 *);         /* extern */
f32 func_004748AC(M2C_UNK, M2C_UNK);                /* extern */
M2C_UNK func_0049A688(M2C_UNK *);                   /* extern */
M2C_UNK func_0054139C(void **, s32);                /* extern */
M2C_UNK func_0054174C(void **, void **, void **);   /* extern */
M2C_UNK func_005417CC(void **, void **, M2C_UNK *, void **); /* extern */
M2C_UNK func_00541FFC(void **);                     /* extern */
M2C_UNK func_005421F0(M2C_UNK *, void **);          /* extern */
M2C_UNK func_005B8E28(M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_005B8FBC(M2C_UNK **);                  /* extern */
M2C_UNK func_005B9474(M2C_UNK *, M2C_UNK *);        /* extern */
s32 func_005B9C10(s32, s32, void *, M2C_UNK, M2C_UNK **); /* extern */
M2C_UNK func_005B9CDC(s32, void *, s128, s128);     /* extern */
M2C_UNK func_005B9E88(M2C_UNK **);                  /* extern */
M2C_UNK func_005B9F58(s32, s32);                    /* extern */
M2C_UNK func_005BA110(M2C_UNK **, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_005CDEBC(M2C_UNK **, s32, s32, s32, s32); /* extern */
M2C_UNK func_005D1090(M2C_UNK *, s32 *, void *);    /* extern */
M2C_UNK func_005D14EC(s32);                         /* extern */
M2C_UNK func_005D1D80(M2C_UNK **, s32, s32, s32);   /* extern */
M2C_UNK func_005D3228(s32, s32);                    /* extern */
M2C_UNK func_005D77EC(void *);                      /* extern */
M2C_UNK func_005D79DC(M2C_UNK **);                  /* extern */
M2C_UNK func_005D7AD0(M2C_UNK *);                   /* extern */
M2C_UNK func_005D7B18(M2C_UNK *);                   /* extern */
s32 **func_005D7B64(s32 **, u32);                   /* extern */
M2C_UNK func_005D8040(s32 *, s32 *);                /* extern */
M2C_UNK func_005D8064(s32 *);                       /* extern */
M2C_UNK func_005D80A4(s32 *, s32 *, M2C_UNK);       /* extern */
M2C_UNK func_005D8108(s32 **, s32 **);              /* extern */
M2C_UNK func_005D812C(s32 **);                      /* extern */
M2C_UNK func_005D816C(s32 **, s32);                 /* extern */
s32 **func_005D8184(s32 **);                        /* extern */
M2C_UNK func_005D8524(void *, void *, s128 *);      /* extern */
M2C_UNK func_005D8B84(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_005D8BF4(s32 *, s32 *, void **);       /* extern */
s32 func_005D9348(s32);                             /* extern */
s32 *func_005D94A0(s32 *, void **);                 /* extern */
M2C_UNK func_005D95CC(M2C_UNK **);                  /* extern */
M2C_UNK func_005D9660(s32);                         /* extern */
M2C_UNK func_005D9780(M2C_UNK *, s32, M2C_UNK);     /* extern */
M2C_UNK func_005D99A4(M2C_UNK **);                  /* extern */
M2C_UNK func_00626C68(void **);                     /* extern */
M2C_UNK func_00626C70(M2C_UNK *);                   /* extern */
M2C_UNK func_00626D48(void *, M2C_UNK *);           /* extern */
M2C_UNK func_00626FB0(void **, void **);            /* extern */
M2C_UNK func_00627128(void **, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_00627600(void **, void *, s32);        /* extern */
M2C_UNK func_00627FC0(void *, M2C_UNK *);           /* extern */
u32 inflate(void *, M2C_UNK);                       /* extern */
M2C_UNK lua_gettable(s32, M2C_UNK);                 /* extern */
M2C_UNK lua_newtable(s32);                          /* extern */
M2C_UNK lua_pushstring(s32, s32);                   /* extern */
M2C_UNK lua_settable(s32, M2C_UNK);                 /* extern */
s32 memcmp(void *, void *, u32);                    /* extern */
M2C_UNK memmove(s32, s32, s32);                     /* extern */
M2C_UNK sceGsSyncPath(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK sceGsSyncV(M2C_UNK);                        /* extern */
s32 sceSifAllocIopHeap(M2C_UNK);                    /* extern */
s32 strcmp(M2C_UNK *, M2C_UNK *);                   /* extern */
s32 strlen(void *);                                 /* extern */
void func_0036F0C4(M2C_UNK **arg0);                 /* static */
s32 *func_0036F1EC(s32 *arg0);                      /* static */
s32 func_003704E8(M2C_UNK *arg0);                   /* static */
s32 func_00370C24(s8 *);                            /* static */
void func_00374C30(s32 arg0);                       /* static */
extern s32 D_0063526C;
extern M2C_UNK D_006496F8;
extern M2C_UNK D_00649910;
extern M2C_UNK *D_0064991C;
extern s32 D_00649D60;
extern s32 D_00697D4C;
extern s32 D_00697F10;
extern s32 D_00697F3C;
extern s32 D_006981D8;
extern M2C_UNK *D_006981E0;
extern M2C_UNK D_006981E4;
extern s32 D_006981E8;
extern u8 D_006981F8;
extern u8 D_006981FA;
extern s32 D_006981FC;
extern M2C_UNK *D_00698218;
extern M2C_UNK D_00698220;
extern s32 D_00698230;
extern s32 D_00698234;
extern M2C_UNK D_00698238;
extern s32 D_00698E38;
extern M2C_UNK D_00698E48;
extern s32 D_00699818;
extern s32 D_00699820;
extern f32 D_00699828;
extern M2C_UNK D_00699830;
extern s32 D_00699998;
extern s32 D_0069999C;
extern f32 D_006999A4;
extern void *D_006999A8;
extern s64 D_006A2F28;
extern M2C_UNK **D_006B3EB0;
extern M2C_UNK D_006B3FE8;
extern M2C_UNK D_006B40C8;
extern M2C_UNK D_006B4150;
extern M2C_UNK D_006B4188;
extern M2C_UNK D_006B4A00;
extern M2C_UNK D_006B4A30;
extern M2C_UNK D_006B4A60;
extern M2C_UNK D_006B4AA8;
extern M2C_UNK D_006B4AC0;
extern M2C_UNK D_006B4B08;
extern M2C_UNK D_006B4B20;
extern M2C_UNK D_006B4B98;
extern M2C_UNK D_006B4BC8;
extern M2C_UNK D_006B4ED8;
extern M2C_UNK D_006B4F20;
extern M2C_UNK D_006B4F30;
extern M2C_UNK D_006B5098;
extern M2C_UNK D_006B50D0;
extern M2C_UNK D_00715248;
extern M2C_UNK D_00715258;
extern M2C_UNK D_00715260;
extern M2C_UNK D_007152F8;
extern M2C_UNK D_00715300;
extern M2C_UNK D_00715370;
extern f32 D_00715394;
extern M2C_UNK D_007153A0;
extern M2C_UNK D_007153B8;
extern M2C_UNK D_007153C8;
extern M2C_UNK D_00715418;
extern M2C_UNK D_00715480;
extern M2C_UNK D_00715490;
extern M2C_UNK D_00715538;
extern M2C_UNK D_00715560;
extern M2C_UNK D_00715568;
extern M2C_UNK D_00715580;
extern f32 D_0071564C;
extern f32 D_00715650;
extern f32 D_00715654;
extern f32 D_0071569C;
extern f32 D_007156A0;
extern f32 D_007156A4;
extern M2C_UNK D_00715748;
extern M2C_UNK D_007157A0;
extern f32 D_007157B0;
extern f32 D_007157C0;
extern f32 D_007157C4;
extern M2C_UNK D_00715808;
extern M2C_UNK D_00715850;
extern f32 D_00715ABC;
extern f32 D_00715AC0;
extern f32 D_00716E10;
extern f32 D_00716E14;
extern M2C_UNK D_00717BD0;
extern M2C_UNK D_00717BF0;
extern M2C_UNK D_00717BF8;
extern s128 D_00718190;
extern f32 D_007181F8;
extern f32 D_007181FC;
extern M2C_UNK D_00718250;
extern M2C_UNK D_00718260;
extern M2C_UNK D_007182C0;
extern s128 D_00718400;
extern M2C_UNK D_007185C8;
extern M2C_UNK *D_00718668;
extern M2C_UNK D_00718678;
extern M2C_UNK D_00718688;
extern M2C_UNK D_00718698;
extern M2C_UNK D_007186A8;
extern M2C_UNK D_007186B8;
extern M2C_UNK D_007186C8;
extern M2C_UNK D_007186D8;
extern M2C_UNK D_00718700;
extern M2C_UNK D_00718780;
extern M2C_UNK D_00718788;
extern f32 D_0071878C;
extern f32 D_00718C24;
extern f32 D_00718C28;
extern u8 D_0072BFB4;
extern s8 D_0072C7A0;
extern void *D_00744D78;
extern s8 D_00744D80;
extern s32 D_00744D88;
extern s32 D_00744DB0;
extern M2C_UNK *D_00744DB4;
extern M2C_UNK *D_00744DB8;
extern M2C_UNK D_00744DD0;
extern s32 D_00745040;
extern s32 D_00745044;
extern M2C_UNK D_00745098;
extern M2C_UNK D_007450B0;
extern s8 D_007450E8;
extern s128 D_007450F0;
extern s128 D_00745140;
extern M2C_UNK D_00771798;
extern M2C_UNK D_00772900;
extern M2C_UNK D_10000;
extern M2C_UNK D_1FA0000;
extern M2C_UNK D_77390F;
extern M2C_UNK InitTLB;
extern M2C_UNK func_0036C44C;
extern M2C_UNK func_0036C470;
extern M2C_UNK func_0036C494;
extern M2C_UNK func_0036C4B8;
extern M2C_UNK func_0036C4DC;
extern M2C_UNK func_0036C500;
extern M2C_UNK func_0036C528;
extern M2C_UNK func_0036C778;
extern M2C_UNK func_0036C7C8;
/*
Decompilation failure in function func_00370C24:
Cannot find branch target func_00370C24
*/


void func_0036BB14(s32 arg0, s32 arg1)
{
  u8 sp[0x10];
  s32 temp_s0;
  int new_var;
  M2C_UNK *new_var3;
  int new_var2;
  temp_s0 = arg1 ^ 0xFFFF;
  if ((temp_s0 | ((long) (arg0 ^ 1))) == 0)
  {
    new_var3 = &D_00772900;
    new_var2 = (*((s32 *) (((s8 *) new_var3) + 8))) + 1;
    D_00744D78 = new_var3;
    D_00744D78 = D_00744D78 + 0xC;
    new_var = new_var2;
    *((s32 *) (((s8 *) new_var3) + 8)) = (s32) new_var;
    func_00626C70(sp);
  }
  if ((temp_s0 | arg0) == (0xFFFF * 0))
  {
    func_00626D48(D_00744D78 - 0xC, sp);
    func_00626C70(sp);
    func_00626C68(&D_00744D78);
  }
}
