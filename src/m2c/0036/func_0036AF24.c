#include "common.h"
#include "m2c_macros.h"

s32 DIntr();                                        /* extern */
M2C_UNK LoadExecPS2(s32, M2C_UNK, void *);          /* extern */
s32 XML_ParserCreate(M2C_UNK);                      /* extern */
M2C_UNK XML_SetCharacterDataHandler(s32, M2C_UNK *); /* extern */
M2C_UNK XML_SetCommentHandler(s32, M2C_UNK *);      /* extern */
M2C_UNK XML_SetElementHandler(s32, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK XML_SetUserData(s32, void *);               /* extern */
void *func_0015BA58(s32, M2C_UNK);                    /* extern */
s32 func_0015BDE0();                                /* extern */
M2C_UNK func_0015BE30(s32, M2C_UNK *, u32, u32);    /* extern */
M2C_UNK func_0015BE88(s32, M2C_UNK, M2C_UNK);       /* extern */
s32 func_0015DA88();                                /* extern */
M2C_UNK func_0015DAD0(s32, s64);                    /* extern */
M2C_UNK func_0015DAD8(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK func_0015DAE0(s32, M2C_UNK);                /* extern */
M2C_UNK func_0015DAE8(s32, M2C_UNK *, M2C_UNK *);   /* extern */
M2C_UNK func_001E0D74(s32, M2C_UNK *, s128 *);      /* extern */
s32 func_001E11E8(M2C_UNK *);                       /* extern */
s32 func_001EEE34();                                /* extern */
M2C_UNK func_001EF084(void *, s32);                 /* extern */
s32 func_001EFA28(s32, M2C_UNK *);                  /* extern */
M2C_UNK func_001F23F0(s32, M2C_UNK);                /* extern */
M2C_UNK func_001F24D4(s32);                         /* extern */
s32 func_001F273C(s32);                             /* extern */
M2C_UNK func_0020AE70(M2C_UNK **, M2C_UNK *, void *, s32); /* extern */
void **func_00221644();                             /* extern */
s32 func_002216C0(s32);                             /* extern */
M2C_UNK func_002478EC(M2C_UNK *);                   /* extern */
M2C_UNK func_00247A9C(M2C_UNK *, s128, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00247C1C(M2C_UNK *, s128 *, M2C_UNK, M2C_UNK); /* extern */
s32 func_002716BC();                                /* extern */
M2C_UNK func_002721C4(s128 *, void *);              /* extern */
void *func_0027240C(s32, s128 *, s128, s128);       /* extern */
void *func_0027F8CC(s32, s128 *, s128 *, M2C_UNK);  /* extern */
s32 func_00281870();                                /* extern */
s32 func_00281994(s32);                             /* extern */
M2C_UNK func_0035AB88(s128 *, u8 *);                /* extern */
M2C_UNK func_0035B0A8(s32, void *, s128, s128);     /* extern */
M2C_UNK func_0035B9D4(s32, M2C_UNK *);              /* extern */
M2C_UNK func_0035FE34(M2C_UNK **);                  /* extern */
M2C_UNK func_00360040(M2C_UNK **, s32, s32, M2C_UNK); /* extern */
s32 func_00360108(M2C_UNK **, s32, void *, M2C_UNK); /* extern */
M2C_UNK func_00361AD4(M2C_UNK **);                  /* extern */
M2C_UNK func_003622A8(s32, M2C_UNK);                /* extern */
s32 func_00362A4C(M2C_UNK *, M2C_UNK);              /* extern */
M2C_UNK *func_00362B08();                           /* extern */
s32 func_00363278();                                /* extern */
M2C_UNK func_003634D8();                            /* extern */
f32 func_0036721C(s32, M2C_UNK *);                  /* extern */
M2C_UNK func_003672B4();                            /* extern */
M2C_UNK func_003675C0(u8 **);                       /* extern */
M2C_UNK func_003676F8(u8 **);                       /* extern */
M2C_UNK func_0036825C(M2C_UNK);                     /* extern */
s32 func_00368C30(s32);                             /* extern */
M2C_UNK func_00368C3C(s32, s32, s32);               /* extern */
s32 func_00369918(s32);                             /* extern */
M2C_UNK func_0036A098(s32, M2C_UNK *, s32, M2C_UNK *); /* extern */
M2C_UNK func_0036C178(s32, s32, s32, M2C_UNK);      /* extern */
M2C_UNK func_0036CCC0(s32, s32, M2C_UNK);           /* extern */
s32 func_0036CFD0(M2C_UNK);                         /* extern */
s32 func_0036D20C(M2C_UNK *, M2C_UNK);              /* extern */
M2C_UNK func_0036D610(s32, void *, s32 *);          /* extern */
s32 *func_0036D6F4(s32, void *);                    /* extern */
M2C_UNK func_0036E22C(u32);                         /* extern */
s32 func_0036EC30();                                /* extern */
M2C_UNK func_0036EDE8(s32);                         /* extern */
M2C_UNK func_0036F12C(void *);                      /* extern */
s32 *func_0036F1EC(s32);                            /* extern */
M2C_UNK func_0036F2DC();                            /* extern */
f32 func_0036F4D4();                                /* extern */
M2C_UNK func_0036F5F4(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_0036F8C8(void *);                      /* extern */
s32 func_003704E8(s32);                             /* extern */
M2C_UNK func_00370560(s32, M2C_UNK *);              /* extern */
s32 func_003705AC();                                /* extern */
s32 func_003709D4();                                /* extern */
s32 func_00370A08(s8 *, s32);                       /* extern */
s32 func_00370C24(s8 *);                            /* extern */
s8 *func_00370EE4(s8 *, void *, s32 *);             /* extern */
s8 *func_00370F24(s8 *, void *, s128 *);            /* extern */
s32 func_003713F8(s32, s128 *);                     /* extern */
M2C_UNK func_003746DC(s32);                         /* extern */
M2C_UNK func_00374BDC(void *);                      /* extern */
M2C_UNK func_00374C30();                            /* extern */
M2C_UNK func_00375344(void *);                      /* extern */
M2C_UNK func_003755E0(s128, s128);                  /* extern */
M2C_UNK func_00375B04(M2C_UNK *, s128, s128);       /* extern */
M2C_UNK func_00376530(s32, s128 *);                 /* extern */
s32 func_00376A50(void *);                          /* extern */
M2C_UNK func_00378304(M2C_UNK **);                  /* extern */
M2C_UNK func_00379864(M2C_UNK **);                  /* extern */
M2C_UNK func_00379B9C(void *, s128 *, M2C_UNK);     /* extern */
void *func_0037A1CC(void *);                        /* extern */
M2C_UNK func_0037A6DC(M2C_UNK **, M2C_UNK);         /* extern */
s32 func_0037A7AC();                                /* extern */
M2C_UNK func_0038D2DC(M2C_UNK **, s32);             /* extern */
M2C_UNK func_0038D610(M2C_UNK **, M2C_UNK);         /* extern */
s64 func_003B11D0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32); /* extern */
s32 func_003D15C8(void *, M2C_UNK, M2C_UNK *, M2C_UNK, s32, s32, u32, s32, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_003D2F78(void *);                      /* extern */
M2C_UNK func_003D6DE8(s32, M2C_UNK *);              /* extern */
s32 func_003D6ED8(s32, s32, s32, s32);              /* extern */
s32 func_003F6440(s32, s32, s32);                   /* extern */
int func_003F64B8(s32);                             /* extern */
M2C_UNK func_00400530(M2C_UNK, M2C_UNK *);          /* extern */
s32 func_00402E38(s32);                             /* extern */
M2C_UNK func_00402F18(s32, s32);                    /* extern */
M2C_UNK func_004159F8(M2C_UNK *);                   /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */
M2C_UNK func_0041A3D8(s32);                         /* extern */
M2C_UNK **func_0041B800(M2C_UNK, s128, s128);       /* extern */
s32 *func_0041B8B0(s32);                            /* extern */
M2C_UNK func_0042BDA0(M2C_UNK, M2C_UNK *, s32);     /* extern */
M2C_UNK func_00435D60(M2C_UNK);                     /* extern */
M2C_UNK func_0043DF80(s32);                         /* extern */
M2C_UNK func_0043FBF0(s32);                         /* extern */
M2C_UNK func_00441F40(s128 *, s128, s128);          /* extern */
M2C_UNK func_00441F70(s128 *, s128 *, s128 *);      /* extern */
M2C_UNK func_0044BD3C(f32, f32, f32, M2C_UNK);      /* extern */
M2C_UNK func_004621CC(s32, s32, M2C_UNK);           /* extern */
s32 func_00462200(s32, s32, s32, M2C_UNK);          /* extern */
M2C_UNK func_00462E90(void *, void *, s128, s128);  /* extern */
M2C_UNK func_00462F48(M2C_UNK *, void *, s128 *);   /* extern */
M2C_UNK func_004C6E58(void *, s32);                 /* extern */
M2C_UNK func_004C742C(s32);                         /* extern */
M2C_UNK func_004C8C08(M2C_UNK *, M2C_UNK *, s32, s32, s32, s32); /* extern */
M2C_UNK func_004C8C80(M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
s32 *func_00542124(M2C_UNK *, void **);             /* extern */
M2C_UNK func_005B6C00(void *, s32 *, void **);      /* extern */
M2C_UNK ***func_005B71DC(s32 *, void **);           /* extern */
s32 func_005B749C(s32, s32, s128 *, M2C_UNK);       /* extern */
M2C_UNK func_005B7EFC(M2C_UNK *, void *);           /* extern */
M2C_UNK func_005B7FB4(M2C_UNK *, s32 *);            /* extern */
M2C_UNK func_005B82FC(s32);                         /* extern */
M2C_UNK func_005B9A50(s32, s32, M2C_UNK);           /* extern */
s32 func_005B9C10(s32, s32, void *, M2C_UNK, void *); /* extern */
M2C_UNK func_005B9CDC(s32, void *, s128, s128);     /* extern */
M2C_UNK func_005B9E88(void *);                      /* extern */
M2C_UNK func_005B9EFC(M2C_UNK *, s32);              /* extern */
M2C_UNK func_005CDEBC(M2C_UNK **, s32, s32, s32, s32); /* extern */
M2C_UNK func_005D14EC(s32);                         /* extern */
M2C_UNK func_005D3228(s32, s32);                    /* extern */
M2C_UNK func_005D77EC(void *);                      /* extern */
M2C_UNK func_005D79DC(void *);                      /* extern */
M2C_UNK func_005D7FA4(M2C_UNK **, void *);          /* extern */
M2C_UNK func_005D8040(M2C_UNK *, M2C_UNK *);        /* extern */
M2C_UNK func_005D80A4(M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_005D812C(void *);                      /* extern */
M2C_UNK func_005D8524(void *, void *, void *);      /* extern */
M2C_UNK func_005D8B84(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_005D8BF4(s32 *, void *, void **);      /* extern */
M2C_UNK func_005D8CAC(void **, void *, void **);    /* extern */
M2C_UNK func_005D8D2C(void **, void *, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_005D8E94(void *, M2C_UNK ***, M2C_UNK ***); /* extern */
M2C_UNK func_005D8FF0(void *, s32 *, s32 *);        /* extern */
M2C_UNK func_005D9428(M2C_UNK *);                   /* extern */
M2C_UNK func_005D9468(s32 *, s32);                  /* extern */
void **func_005D94A0(void *, void **);              /* extern */
M2C_UNK func_005D956C(M2C_UNK *, void **);          /* extern */
M2C_UNK func_005D95CC(void *);                      /* extern */
M2C_UNK func_005D9660(s32);                         /* extern */
M2C_UNK func_005D9780(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_005D99A4(void *);                      /* extern */
M2C_UNK func_005E46DC(void *, void **, void *);     /* extern */
M2C_UNK func_005E4838(void *);                      /* extern */
M2C_UNK func_005E48E4(void *, void **, void *);     /* extern */
M2C_UNK func_005E4F94(s32, s32);                    /* extern */
M2C_UNK func_005E4FB4(M2C_UNK **, void *);          /* extern */
M2C_UNK func_005E5020(void **, M2C_UNK);            /* extern */
M2C_UNK func_005E5040(M2C_UNK **, M2C_UNK *);       /* extern */
M2C_UNK func_005E5050(M2C_UNK *);                   /* extern */
s32 func_005E50B8(s32, s32, s32, M2C_UNK);          /* extern */
M2C_UNK func_005E50E8(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_00626C68(void **);                     /* extern */
M2C_UNK func_00626C70(M2C_UNK *);                   /* extern */
M2C_UNK func_00626D48(void *, M2C_UNK *);           /* extern */
M2C_UNK func_00626D78(void **, M2C_UNK, s32, M2C_UNK); /* extern */
M2C_UNK func_00626FB0(M2C_UNK *, void **);          /* extern */
M2C_UNK func_00627128(void **, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_006271F8(s32);                         /* extern */
M2C_UNK func_00627718(M2C_UNK **, void **);         /* extern */
u32 inflate(void *, M2C_UNK);                       /* extern */
M2C_UNK lua_gettable(s32, M2C_UNK);                 /* extern */
M2C_UNK lua_newtable(s32);                          /* extern */
M2C_UNK lua_pushstring(s32, s32);                   /* extern */
M2C_UNK lua_settable(s32, M2C_UNK);                 /* extern */
s32 memcmp(void *, void *, u32);                    /* extern */
M2C_UNK memmove(void *, void *, s32);               /* extern */
M2C_UNK sceGsSyncPath(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK sceGsSyncV(M2C_UNK);                        /* extern */
s32 sceSifAllocIopHeap(M2C_UNK);                    /* extern */
s32 strcmp(u8 *, M2C_UNK *);                        /* extern */
M2C_UNK strcpy(s32, M2C_UNK *);                     /* extern */
s32 strlen(void *);                                 /* extern */
s32 func_0037052C(s32);                             /* static */
extern s32 D_0063526C;
extern u8 D_006354D0;
extern s32 D_006496F8;
extern M2C_UNK D_00649910;
extern M2C_UNK *D_0064991C;
extern s32 D_00649D60;
extern s32 D_00697D4C;
extern s32 D_00697F10;
extern s32 D_00697F3C;
extern s32 D_00697F4C;
extern M2C_UNK D_00698030;
extern s32 D_006980F4;
extern M2C_UNK D_00698100;
extern M2C_UNK D_00698110;
extern M2C_UNK D_00698120;
extern M2C_UNK D_00698178;
extern M2C_UNK D_00698198;
extern s32 D_0069819C;
extern s32 D_006981A8;
extern void *D_006981AC;
extern M2C_UNK D_006981B8;
extern s32 D_006981D0;
extern M2C_UNK *D_006981E0;
extern u8 D_006981F8;
extern u8 D_006981F9;
extern M2C_UNK *D_00698218;
extern M2C_UNK D_00698220;
extern M2C_UNK D_00698238;
extern s32 D_00698E3C;
extern s32 D_00699818;
extern s32 D_00699820;
extern M2C_UNK D_00699830;
extern M2C_UNK D_006999A8;
extern s32 D_006999B8;
extern s64 D_006A2F28;
extern M2C_UNK **D_006B3EB0;
extern M2C_UNK D_006B3F58;
extern M2C_UNK D_006B3FE8;
extern M2C_UNK D_006B40C8;
extern M2C_UNK D_006B41A0;
extern M2C_UNK D_006B4A18;
extern M2C_UNK D_006B4A48;
extern M2C_UNK D_006B4A60;
extern M2C_UNK D_006B4AC0;
extern M2C_UNK D_006B4B68;
extern M2C_UNK D_006B4B98;
extern M2C_UNK D_006B4BC8;
extern M2C_UNK D_006B4ED8;
extern M2C_UNK D_006B4F20;
extern M2C_UNK D_006B5098;
extern M2C_UNK D_006B50D0;
extern M2C_UNK D_006B5648;
extern M2C_UNK D_007149D0;
extern M2C_UNK D_007149D8;
extern M2C_UNK D_00714A70;
extern M2C_UNK D_00714BC0;
extern s128 D_00714CC0;
extern u8 D_00714DA0;
extern M2C_UNK D_00714DD0;
extern u8 D_00714E00;
extern M2C_UNK D_00714E28;
extern M2C_UNK D_00714E70;
extern M2C_UNK D_00714F58;
extern M2C_UNK D_00714F60;
extern M2C_UNK D_00714F68;
extern M2C_UNK D_00714F70;
extern M2C_UNK D_00714FC8;
extern M2C_UNK D_00714FD0;
extern M2C_UNK D_00714FE8;
extern M2C_UNK D_00714FF0;
extern M2C_UNK D_00715008;
extern M2C_UNK D_007151B8;
extern M2C_UNK D_007151D0;
extern M2C_UNK D_007151E0;
extern M2C_UNK D_00715248;
extern M2C_UNK D_00715258;
extern M2C_UNK D_00715260;
extern M2C_UNK D_007152F8;
extern M2C_UNK D_00715300;
extern M2C_UNK D_00715370;
extern f32 D_00715394;
extern f32 D_007153AC;
extern f32 D_007153B0;
extern M2C_UNK D_00715418;
extern M2C_UNK D_00715538;
extern M2C_UNK D_00715560;
extern M2C_UNK D_00715568;
extern M2C_UNK D_00715580;
extern f32 D_0071564C;
extern f32 D_00715650;
extern f32 D_00715654;
extern f32 D_007156A8;
extern f32 D_007156BC;
extern f32 D_007157B0;
extern f32 D_007157B4;
extern f32 D_007157B8;
extern f32 D_007157BC;
extern M2C_UNK D_00715820;
extern M2C_UNK D_00715828;
extern M2C_UNK D_00715870;
extern f32 D_00718200;
extern f32 D_00718204;
extern s128 D_00718280;
extern M2C_UNK D_00718290;
extern s128 D_00718400;
extern M2C_UNK D_007185C8;
extern M2C_UNK *D_00718668;
extern u8 D_00718678;
extern u8 D_00718688;
extern u8 D_00718698;
extern u8 D_007186A8;
extern u8 D_007186B8;
extern u8 D_007186C8;
extern u8 D_007186D8;
extern M2C_UNK D_00718700;
extern M2C_UNK D_00719200;
extern u8 D_00719220;
extern u8 D_0072BFB4;
extern s8 D_0072C6C8;
extern M2C_UNK D_0072C6E0;
extern s32 D_00744D18;
extern s32 D_00744D38;
extern void *D_00744D48;
extern void *D_00744D60;
extern s32 D_00744DB0;
extern u32 D_00744DB4;
extern u32 D_00744DB8;
extern M2C_UNK D_00744DD0;
extern M2C_UNK D_00745044;
extern M2C_UNK D_00745098;
extern M2C_UNK D_007450B0;
extern s128 D_00745140;
extern M2C_UNK D_00772900;
extern M2C_UNK InitTLB;
extern M2C_UNK func_0036C44C;
extern M2C_UNK func_0036C470;
extern M2C_UNK func_0036C494;
extern M2C_UNK func_0036C4B8;
extern M2C_UNK func_0036C4DC;
extern M2C_UNK func_0036C778;
extern M2C_UNK func_0036C7C8;
/*
Decompilation failure in function func_00369078:
Found jr instruction at _chunk_477.s line 1217, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_0036988C:
Found jr instruction at _chunk_477.s line 1417, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/


void func_0036AF24(void *arg0)
{
  s8 *new_var2;
  u8 sp[0x10];
  void *new_var;
  s32 temp_s3;
  void *temp_s2;
  temp_s3 = arg0 + 0x18;
  func_001EF084(new_var = arg0, func_003705AC());
  new_var2 = &D_00772900;
  temp_s2 = new_var2 + 0xC;
  *((M2C_UNK **) (((s8 *) new_var) + 0)) = &D_006B3FE8;
  func_001F24D4(temp_s3);
  *((void **) (((s8 *) new_var) + 0x1C)) = temp_s2;
  *((s32 *) (((s8 *) new_var2) + 8)) = (s32) ((*((s32 *) (((s8 *) new_var2) + 8))) + 1);
  func_00626C70(sp);
  *((s32 *) (((s8 *) new_var) + 0x20)) = 0;
  new_var2 = (s8 *) new_var2;
  *((void **) (((s8 *) new_var) + 0x24)) = temp_s2;
  *((s32 *) (new_var2 + 8)) = (s32) ((*((s32 *) (new_var2 + 8))) + 1);
  func_00626C70(sp);
  *((s32 *) (((s8 *) new_var) + 0x14)) = 0;
  func_001F23F0(func_001F273C(temp_s3), 3);
  *((s32 *) (((s8 *) new_var) + 0x28)) = 0;
}
