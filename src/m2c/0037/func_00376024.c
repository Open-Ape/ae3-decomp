#include "common.h"
#include "m2c_macros.h"

s32 DIntr();                                        /* extern */
s32 XML_ParserCreate(M2C_UNK);                      /* extern */
M2C_UNK XML_ParserFree(s32);                        /* extern */
M2C_UNK XML_SetCharacterDataHandler(s32, M2C_UNK *); /* extern */
M2C_UNK XML_SetCommentHandler(s32, M2C_UNK *);      /* extern */
M2C_UNK XML_SetElementHandler(s32, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK XML_SetUserData(s32, void *);               /* extern */
u32 deflate(void *, M2C_UNK);                       /* extern */
M2C_UNK deflateEnd(void *);                         /* extern */
s32 deflateInit2_(void *, s32, M2C_UNK, M2C_UNK, s32, s32, s32 *, s32); /* extern */
s32 fptodp(f32);                                    /* extern */
M2C_UNK func_0020AE70(M2C_UNK **, M2C_UNK *, void *, void *); /* extern */
M2C_UNK func_0020B8F0(M2C_UNK **);                  /* extern */
s32 func_002216C0(s32);                             /* extern */
s32 func_00236878();                                /* extern */
s32 func_00236928();                                /* extern */
M2C_UNK func_002478EC(M2C_UNK *);                   /* extern */
M2C_UNK func_00247A9C(M2C_UNK *, s128, M2C_UNK, s128); /* extern */
M2C_UNK func_0026B310(s32, M2C_UNK, f32);           /* extern */
M2C_UNK func_0026B3A4(s32, M2C_UNK);                /* extern */
s32 func_002716BC();                                /* extern */
s32 func_00271764(s128);                            /* extern */
M2C_UNK func_002721C4(s128 *, s32);                 /* extern */
s32 func_0027240C(s32, s128 *);                     /* extern */
void *func_0027F8CC(s32, s128 *, s128 *, M2C_UNK);  /* extern */
s32 func_00281870();                                /* extern */
s32 func_00281994(s32);                             /* extern */
void *func_00359E74(s128 *, M2C_UNK);               /* extern */
M2C_UNK func_0035A17C(void *);                      /* extern */
M2C_UNK func_0035AB88(s128 *, u8 *);                /* extern */
void *func_0035B010(s32, void *, s128, s128);       /* extern */
s32 func_0035E404(M2C_UNK *);                       /* extern */
M2C_UNK func_0035E474(s32);                         /* extern */
M2C_UNK func_0035E4AC(s32);                         /* extern */
M2C_UNK func_0035E5FC(s32, M2C_UNK);                /* extern */
M2C_UNK func_0035FE34(M2C_UNK **);                  /* extern */
M2C_UNK func_00360040(M2C_UNK **, s32, s32, M2C_UNK); /* extern */
s32 func_00360108(M2C_UNK **, s32, void *, M2C_UNK); /* extern */
M2C_UNK func_00361AD4(M2C_UNK **);                  /* extern */
s32 func_0036252C(void *, s128, M2C_UNK, M2C_UNK, f32); /* extern */
M2C_UNK func_00368C3C(s32, s32, s32);               /* extern */
s32 func_00369918(s32);                             /* extern */
M2C_UNK func_0036CCC0(s32, M2C_UNK, M2C_UNK);       /* extern */
s32 func_0036CFD0(s128);                            /* extern */
s32 func_0036D20C(M2C_UNK *, M2C_UNK);              /* extern */
f32 func_0036DBF4(f32);                             /* extern */
s32 *func_0036EDAC(s32, M2C_UNK *, M2C_UNK *);      /* extern */
M2C_UNK func_0036EDE8(s32 *);                       /* extern */
M2C_UNK func_0036F0C4(void *);                      /* extern */
M2C_UNK func_0036F12C(void *);                      /* extern */
M2C_UNK func_0036F150(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
void *func_0036F1EC(s32);                           /* extern */
M2C_UNK func_0036F2DC(void *);                      /* extern */
s32 func_0036F4AC();                                /* extern */
M2C_UNK func_0036F8C8(void *);                      /* extern */
s32 func_003704E8(s32);                             /* extern */
s32 func_003709D4();                                /* extern */
s8 *func_00370DEC(s8 *, s32 *);                     /* extern */
s32 func_003713F8(s32, void *);                     /* extern */
M2C_UNK func_003714F4(s32, s128 *, void *);         /* extern */
M2C_UNK func_0037437C();                            /* extern */
M2C_UNK func_003746DC(s32);                         /* extern */
M2C_UNK func_00374C30();                            /* extern */
M2C_UNK func_003753C0(s32);                         /* extern */
M2C_UNK func_00375B04(M2C_UNK *, s128, s128);       /* extern */
s32 func_00376A50(void *);                          /* extern */
M2C_UNK func_00378100(M2C_UNK **, s128 *);          /* extern */
M2C_UNK func_00379128();                            /* extern */
M2C_UNK func_0037913C();                            /* extern */
M2C_UNK func_003794F8(M2C_UNK, M2C_UNK, f32);       /* extern */
M2C_UNK func_00379864(s128 *);                      /* extern */
M2C_UNK func_00379B9C(M2C_UNK *, s128 *, M2C_UNK);  /* extern */
M2C_UNK func_0037A0B8(M2C_UNK *);                   /* extern */
void *func_0037A1CC(M2C_UNK *);                     /* extern */
M2C_UNK func_0037A598(M2C_UNK, M2C_UNK *, void *, void *); /* extern */
M2C_UNK func_0037A6DC(M2C_UNK **, M2C_UNK);         /* extern */
M2C_UNK func_0037D5C0(M2C_UNK **);                  /* extern */
M2C_UNK func_0038D2DC(M2C_UNK **, s32);             /* extern */
M2C_UNK func_0038D610(M2C_UNK **, M2C_UNK);         /* extern */
s32 func_003D15C8(void *, M2C_UNK, M2C_UNK *, M2C_UNK, s32 *, s32, M2C_UNK *, s32, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_003D2F78(void *);                      /* extern */
M2C_UNK func_003D6DE8(s32, M2C_UNK *);              /* extern */
s32 func_003D6ED8(s32, s32, s32, s32);              /* extern */
M2C_UNK func_003E5730(s32, M2C_UNK);                /* extern */
u8 *func_003E5C70(s32, M2C_UNK);                    /* extern */
s32 func_003F6440(s32, s32, s32);                   /* extern */
int func_003F64B8(s32);                             /* extern */
s32 func_00402E38(s32);                             /* extern */
M2C_UNK func_00402F18(s32, s32);                    /* extern */
M2C_UNK func_004159F8(M2C_UNK *);                   /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */
M2C_UNK func_0041A3D8(s32 *);                       /* extern */
M2C_UNK **func_0041B800(M2C_UNK, s128, s128);       /* extern */
s32 *func_0041B8B0(s32);                            /* extern */
M2C_UNK func_0042BDA0(M2C_UNK, M2C_UNK *, s32);     /* extern */
M2C_UNK func_0043DF80(s32);                         /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
M2C_UNK func_00441F40(s128 *, s128, s128, s128, s128); /* extern */
M2C_UNK func_00441F70(s128 *, void *, void *);      /* extern */
M2C_UNK func_0044BD3C(f32, f32, f32, M2C_UNK);      /* extern */
f32 func_0044C39C(M2C_UNK);                         /* extern */
M2C_UNK func_0044C3C8(M2C_UNK, f32);                /* extern */
M2C_UNK func_0044C3DC(M2C_UNK, M2C_UNK);            /* extern */
void *func_0044E420(M2C_UNK);                       /* extern */
M2C_UNK func_004C6E58(void *, s32);                 /* extern */
M2C_UNK func_004C742C(s32);                         /* extern */
M2C_UNK func_004C7480(void *, M2C_UNK);             /* extern */
M2C_UNK func_004C8C08(M2C_UNK *, M2C_UNK *, s32, s32, s32, s32); /* extern */
M2C_UNK func_004C8C6C(void *);                      /* extern */
M2C_UNK func_004C8C80(M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_00541F74(M2C_UNK *);                   /* extern */
s32 *func_00542124(M2C_UNK *, void **);             /* extern */
M2C_UNK func_005422F4(M2C_UNK *);                   /* extern */
M2C_UNK func_005B9A50(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_005B9A94(M2C_UNK **, void *, void *, s32); /* extern */
M2C_UNK func_005B9AB4(M2C_UNK *, M2C_UNK ***, M2C_UNK ***); /* extern */
s32 func_005B9C10(s32, s32, void *, M2C_UNK, void *); /* extern */
M2C_UNK func_005B9E88(void *);                      /* extern */
M2C_UNK func_005B9EFC(M2C_UNK *, s32);              /* extern */
M2C_UNK func_005BEADC(M2C_UNK **, s128 *);          /* extern */
M2C_UNK func_005C6920(M2C_UNK **, void *);          /* extern */
M2C_UNK func_005D14EC(s32);                         /* extern */
void *func_005D1F5C(M2C_UNK **, M2C_UNK **);        /* extern */
M2C_UNK func_005D6660(M2C_UNK **, void *, s128 *);  /* extern */
M2C_UNK func_005D78EC(void *, s32 *);               /* extern */
M2C_UNK func_005D7990(void *);                      /* extern */
M2C_UNK func_005D79DC(void *);                      /* extern */
M2C_UNK func_005D7A30(M2C_UNK *, void *);           /* extern */
M2C_UNK func_005D7FA4(M2C_UNK **, void *);          /* extern */
M2C_UNK func_005D8040(M2C_UNK *, M2C_UNK *);        /* extern */
M2C_UNK func_005D80A4(M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_005D812C(void *);                      /* extern */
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
M2C_UNK func_005D9578(M2C_UNK **, s8 *, void *);    /* extern */
M2C_UNK func_005D95C4(void *);                      /* extern */
M2C_UNK func_005D95CC(void *);                      /* extern */
M2C_UNK func_005D9648(M2C_UNK **, M2C_UNK *);       /* extern */
M2C_UNK func_005D9658(M2C_UNK *);                   /* extern */
M2C_UNK func_005D9660(s32);                         /* extern */
M2C_UNK func_005D9780(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_005D9808(void *, M2C_UNK ***, M2C_UNK ***); /* extern */
M2C_UNK func_005D9994(M2C_UNK **, void *);          /* extern */
M2C_UNK func_005D99A4(void *);                      /* extern */
M2C_UNK func_005D9B64(M2C_UNK **);                  /* extern */
M2C_UNK func_005E44FC(M2C_UNK **, M2C_UNK, M2C_UNK **); /* extern */
M2C_UNK func_005E46DC(void *, void **, void *);     /* extern */
M2C_UNK func_005E4838(void *);                      /* extern */
M2C_UNK func_005E4F94(s32, s32);                    /* extern */
M2C_UNK func_00626C68(void **);                     /* extern */
M2C_UNK func_00626C70(M2C_UNK *);                   /* extern */
M2C_UNK func_00626D48(void *, M2C_UNK *);           /* extern */
M2C_UNK func_00626FB0(M2C_UNK *, void **);          /* extern */
M2C_UNK func_00627128(void **, M2C_UNK *, M2C_UNK *); /* extern */
u32 inflate(void *, M2C_UNK);                       /* extern */
M2C_UNK lua_gettable(s32, M2C_UNK);                 /* extern */
M2C_UNK lua_load(s32, M2C_UNK *, void *, M2C_UNK *); /* extern */
M2C_UNK lua_pushstring(s32, s32);                   /* extern */
s32 lua_type(s32, M2C_UNK);                         /* extern */
s32 memcmp(void *, void *, u32);                    /* extern */
M2C_UNK memcpy(s32 *, M2C_UNK *, s32);              /* extern */
M2C_UNK memmove(void *, void *, s32);               /* extern */
M2C_UNK sceGsSyncV(M2C_UNK);                        /* extern */
s32 sceSifAllocIopHeap(M2C_UNK);                    /* extern */
s32 strcmp(u8 *, M2C_UNK *);                        /* extern */
M2C_UNK strcpy(s32, M2C_UNK *);                     /* extern */
s32 strlen(void *);                                 /* extern */
void func_0036F18C(void *arg0);                     /* static */
void func_00374BDC(void *arg0);                     /* static */
void func_00376530(void **arg0, s128 *arg1);        /* static */
extern f32 D_00635488;
extern u8 D_006354D0;
extern s32 D_006496F8;
extern s128 D_006497C0;
extern M2C_UNK D_00649910;
extern M2C_UNK *D_0064991C;
extern s32 D_00649D60;
extern s32 D_00697D4C;
extern s32 D_00697F10;
extern s32 D_006981D0;
extern u8 D_006981F9;
extern u8 D_00698200;
extern M2C_UNK D_00698204;
extern s32 D_00698208;
extern M2C_UNK *D_00698218;
extern M2C_UNK D_00698220;
extern M2C_UNK D_00698238;
extern s32 D_00698E3C;
extern M2C_UNK D_00698E48;
extern s32 D_00699820;
extern u8 D_00699824;
extern f32 D_00699828;
extern M2C_UNK D_00699830;
extern u8 D_006999A0;
extern f32 D_006999A4;
extern M2C_UNK D_006999A8;
extern s64 D_006A2F28;
extern M2C_UNK **D_006B3EB0;
extern M2C_UNK D_006B40C8;
extern M2C_UNK D_006B41A0;
extern M2C_UNK D_006B43A0;
extern M2C_UNK D_006B4540;
extern M2C_UNK D_006B49E8;
extern M2C_UNK D_006B4A18;
extern M2C_UNK D_006B4A48;
extern M2C_UNK D_006B4A78;
extern M2C_UNK D_006B4A90;
extern M2C_UNK D_006B4AD8;
extern M2C_UNK D_006B4B38;
extern M2C_UNK D_006B4B68;
extern M2C_UNK D_006B4B80;
extern M2C_UNK D_006B4BB0;
extern M2C_UNK D_006B4BC8;
extern M2C_UNK D_006B4ED8;
extern M2C_UNK D_006B4F20;
extern M2C_UNK D_006B4F68;
extern M2C_UNK D_006B5098;
extern M2C_UNK D_006B50D0;
extern M2C_UNK D_006B55D8;
extern M2C_UNK D_006B5648;
extern f32 D_007153AC;
extern f32 D_007153B0;
extern M2C_UNK D_007153E0;
extern M2C_UNK D_00715418;
extern M2C_UNK D_00715480;
extern M2C_UNK D_00715490;
extern M2C_UNK D_00715560;
extern M2C_UNK D_00715568;
extern M2C_UNK D_00715580;
extern M2C_UNK D_00715590;
extern M2C_UNK D_007155D8;
extern M2C_UNK D_00715618;
extern f32 D_00715620;
extern f32 D_00715624;
extern f32 D_00715628;
extern f32 D_0071562C;
extern f32 D_00715630;
extern f32 D_00715674;
extern f32 D_00715678;
extern f32 D_0071567C;
extern f32 D_00715680;
extern f32 D_00715684;
extern f32 D_00715688;
extern f32 D_0071568C;
extern f32 D_007156A8;
extern f32 D_007156BC;
extern M2C_UNK D_007156E8;
extern M2C_UNK D_00715748;
extern M2C_UNK D_007157A0;
extern f32 D_007157A8;
extern f32 D_007157AC;
extern f32 D_007157B4;
extern f32 D_007157B8;
extern f32 D_007157BC;
extern f32 D_007157C8;
extern f32 D_007157CC;
extern M2C_UNK D_00715820;
extern M2C_UNK D_00715828;
extern M2C_UNK D_00715830;
extern M2C_UNK D_00715870;
extern M2C_UNK D_00715ED0;
extern f32 D_0071705C;
extern f32 D_00717060;
extern f32 D_00717064;
extern f32 D_00717068;
extern f32 D_0071706C;
extern f32 D_00717070;
extern f32 D_00717074;
extern f32 D_00718184;
extern M2C_UNK D_007181B0;
extern f32 D_007181EC;
extern f32 D_007181F0;
extern f32 D_007181F4;
extern f32 D_00718200;
extern f32 D_00718204;
extern s128 D_00718280;
extern M2C_UNK D_00718290;
extern M2C_UNK D_007182A0;
extern M2C_UNK D_007182D0;
extern f32 D_007184A0;
extern f32 D_007184A4;
extern f32 D_007184A8;
extern M2C_UNK D_007185C8;
extern M2C_UNK *D_00718668;
extern u8 D_00718678;
extern u8 D_00718688;
extern u8 D_00718698;
extern u8 D_007186A8;
extern u8 D_007186B8;
extern u8 D_007186C8;
extern u8 D_007186D8;
extern f32 D_0071877C;
extern f32 D_00718AF0;
extern f32 D_00718AF4;
extern M2C_UNK D_00719150;
extern u8 D_007191E0;
extern u8 D_0072BFB4;
extern s8 D_0072C6C8;
extern M2C_UNK D_0072C6E0;
extern u32 D_00744DB4;
extern u32 D_00744DB8;
extern M2C_UNK D_00744DD0;
extern s32 D_00745040;
extern M2C_UNK D_00745044;
extern M2C_UNK D_00745098;
extern M2C_UNK D_007450B0;
extern M2C_UNK func_0036C44C;
extern M2C_UNK func_0036C470;
extern M2C_UNK func_0036C494;
extern M2C_UNK func_0036C4B8;
extern M2C_UNK func_0036C4DC;
extern M2C_UNK func_0036C500;
extern M2C_UNK func_0036C528;
extern M2C_UNK func_0036C778;
extern M2C_UNK func_0036C7C8;
extern M2C_UNK func_005B9950;





void func_00376024(void *arg0)
{
  void *new_var;
  s8 **new_var3;
  void *temp_s0;
  s8 *new_var2;
  *((M2C_UNK **) (((s8 *) arg0) + 0)) = &D_006B4F20;
  temp_s0 = *((void **) (((s8 *) arg0) + 4));
  if (temp_s0 != 0)
  {
    new_var = temp_s0;
    new_var2 = ((s8 *) temp_s0) + 0xC;
    new_var3 = &new_var2;
    func_005D8B84(*((s32 *) (*new_var3)), *((s32 *) (((s8 *) new_var) + 0x10)), 0);
    func_005D9660(temp_s0 + 0xC);
    func_005D95CC(temp_s0);
    func_0041A3B0(new_var);
  }
}
