#include "common.h"
#include "m2c_macros.h"

s32 DIntr();                                        /* extern */
s32 fptodp(f32);                                    /* extern */
s32 func_0015DA88();                                /* extern */
M2C_UNK func_0015DAD0();                    /* extern */
M2C_UNK func_0015DAD8();       /* extern */
M2C_UNK func_0015DAE0();                /* extern */
M2C_UNK func_0015DAE8();   /* extern */
s32 func_001BB508();                     /* extern */
void *func_001D2144();                   /* extern */
s32 func_001E155C();   /* extern */
M2C_UNK *func_001EEE34();                           /* extern */
M2C_UNK *func_001EFA28();             /* extern */
M2C_UNK func_001F28C4();      /* extern */
M2C_UNK func_0020AE70(); /* extern */
M2C_UNK func_0020B8F0();                      /* extern */
void **func_00221644();                             /* extern */
s32 func_00236878();                                /* extern */
s32 func_00236928();                                /* extern */
M2C_UNK func_002478EC();                   /* extern */
M2C_UNK func_00247A9C(); /* extern */
M2C_UNK func_00267F8C();                 /* extern */
s32 *func_002716BC();                               /* extern */
void *func_003391EC();                              /* extern */
void *func_00359E74();               /* extern */
M2C_UNK func_0035AB88(); /* extern */
s32 func_0035FAF8();                          /* extern */
M2C_UNK func_0035FE34();                      /* extern */
M2C_UNK func_00361AD4();                      /* extern */
M2C_UNK func_0036252C(); /* extern */
u8 *func_00363CDC();                                /* extern */
s32 func_00363CE8();                                /* extern */
f32 func_00363D38();                    /* extern */
s32 func_00363DC8();                    /* extern */
s32 func_0036484C(const void *, u128, s32, f32); /* extern */
s32 func_00367180();                             /* extern */
M2C_UNK func_0036C178();      /* extern */
M2C_UNK func_0036E1C4();                   /* extern */
M2C_UNK func_0036EE38();                            /* extern */
s32 *func_0036F1EC();                          /* extern */
s32 func_0036F4AC();                                /* extern */
M2C_UNK func_00370560();        /* extern */
s32 func_003709D4();                                /* extern */
s32 func_00370A08();                       /* extern */
s8 *func_00370DEC();                     /* extern */
s8 *func_00370EE4();             /* extern */
s32 func_003713F8();                   /* extern */
M2C_UNK func_00379128();                            /* extern */
M2C_UNK func_0037913C();                            /* extern */
M2C_UNK func_003794F8();          /* extern */
M2C_UNK func_00379864();                      /* extern */
M2C_UNK func_00379B9C();     /* extern */
M2C_UNK func_0037A598(); /* extern */
M2C_UNK func_0037A6DC();             /* extern */
s32 func_0037BBAC();                          /* extern */
M2C_UNK func_0037C0D8();       /* extern */
M2C_UNK func_0037D5C0();                      /* extern */
s64 func_003B11D0(); /* extern */
M2C_UNK func_003C6DA0();                     /* extern */
M2C_UNK func_003E5730();                /* extern */
u8 *func_003E5C70();                    /* extern */
M2C_UNK func_003F98D8();                     /* extern */
M2C_UNK func_00400530();          /* extern */
M2C_UNK func_004159F8();                   /* extern */
void *func_0041B800();                 /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
M2C_UNK func_00441F40(); /* extern */
M2C_UNK func_00441F70();      /* extern */
s128 func_0044BD3C(f32, f32, f32, f32);      /* extern */
f32 func_0044C39C();                         /* extern */
M2C_UNK func_0044C3C8();                /* extern */
M2C_UNK func_0044C3DC();            /* extern */
M2C_UNK func_00462E90();  /* extern */
f32 func_004748AC();                /* extern */
M2C_UNK func_004C59CC();         /* extern */
M2C_UNK func_004C5AFC();                  /* extern */
M2C_UNK func_005B78EC();    /* extern */
M2C_UNK func_005B7EFC();           /* extern */
M2C_UNK func_005B7FB4();            /* extern */
M2C_UNK func_005B81A0();       /* extern */
M2C_UNK func_005B8438();              /* extern */
M2C_UNK func_005B9CDC();     /* extern */
M2C_UNK func_005BA110(); /* extern */
M2C_UNK func_005BEADC();              /* extern */
M2C_UNK func_005CDEBC();  /* extern */
M2C_UNK func_005D14EC();                         /* extern */
M2C_UNK func_00626C68();                       /* extern */
M2C_UNK func_00626C70();                   /* extern */
M2C_UNK func_00626D48();     /* extern */
M2C_UNK func_00626FB0();                /* extern */
M2C_UNK func_00627128();    /* extern */
u8 **func_00627600();          /* extern */
s32 func_00627C68();     /* extern */
M2C_UNK lua_gettable(s32, M2C_UNK);                 /* extern */
M2C_UNK lua_pushstring(s32, s32);                   /* extern */
s32 lua_type(s32, M2C_UNK);                         /* extern */
s32 strlen(M2C_UNK *);                              /* extern */
f32 func_0036DF78();                      /* static */
s32 func_003704E8();                   /* static */
s32 func_0037052C();                       /* static */
s32 func_00370C24();                            /* static */
void *func_003714A0(); /* static */
extern f32 D_00635488;
extern s32 D_006496F8;
extern s32 D_006496FC;
extern s128 D_006497C0;
extern s32 D_00697F10;
extern s32 D_00697F90;
extern M2C_UNK D_00697F94;
extern M2C_UNK D_00697FA0;
extern s32 D_006980F4;
extern s32 D_006980F8;
extern s8 D_006980FC;
extern M2C_UNK D_00698120;
extern M2C_UNK D_00698178;
extern s32 D_0069817C;
extern M2C_UNK D_00698198;
extern s32 D_0069819C;
extern u8 D_006981A4;
extern u8 *D_006981A8;
extern M2C_UNK *D_006981E0;
extern u8 D_006981EC;
extern f32 D_006981F0;
extern f32 D_006981F4;
extern u8 D_006981F8;
extern u8 D_006981F9;
extern s32 D_00698E38;
extern void *D_006B3EB0;
extern M2C_UNK D_006B4150;
extern M2C_UNK D_006B4188;
extern M2C_UNK D_006B41A0;
extern M2C_UNK D_006B43A0;
extern M2C_UNK D_006B4B20;
extern M2C_UNK D_006B4B50;
extern M2C_UNK D_006B4B80;
extern M2C_UNK D_006B4B68;
extern M2C_UNK D_006B4B98;
extern M2C_UNK D_006B4BB0;
extern M2C_UNK D_006B4BC8;
extern M2C_UNK D_00714AB0;
extern M2C_UNK D_00714B20;
extern M2C_UNK D_00714B40;
extern M2C_UNK D_00714B60;
extern M2C_UNK D_00714B80;
extern M2C_UNK D_00714BA0;
extern M2C_UNK D_00714BC0;
extern M2C_UNK D_00714BF8;
extern M2C_UNK D_00714C08;
extern M2C_UNK D_00714C18;
extern M2C_UNK D_00714C28;
extern M2C_UNK D_00714C48;
extern M2C_UNK D_00714C68;
extern M2C_UNK D_00714C78;
extern M2C_UNK D_00714C98;
extern f32 D_00714CB4;
extern s128 D_00714CC0;
extern M2C_UNK D_00714CD0;
extern u8 D_00714CF0;
extern u8 D_00714CF8;
extern M2C_UNK D_00714D00;
extern M2C_UNK D_00714D20;
extern M2C_UNK D_00714D40;
extern M2C_UNK D_00714D60;
extern M2C_UNK D_00714D80;
extern u8 D_00714DA0;
extern f32 D_00714DAC;
extern f32 D_00714DB0;
extern M2C_UNK D_00714DB8;
extern M2C_UNK D_00714DD0;
extern M2C_UNK D_00714DE8;
extern u8 D_00714E00;
extern M2C_UNK D_00714E10;
extern M2C_UNK D_00714E28;
extern M2C_UNK D_00714E40;
extern M2C_UNK D_00714E58;
extern M2C_UNK D_00714E70;
extern M2C_UNK D_00714E88;
extern M2C_UNK D_00714F50;
extern M2C_UNK D_00715248;
extern M2C_UNK D_00715258;
extern M2C_UNK D_00715260;
extern M2C_UNK D_00715268;
extern M2C_UNK D_00715278;
extern M2C_UNK D_00715288;
extern M2C_UNK D_00715298;
extern M2C_UNK D_007152A0;
extern f32 D_007152AC;
extern M2C_UNK D_007152F8;
extern M2C_UNK D_00715300;
extern M2C_UNK D_00715350;
extern f32 D_00715360;
extern f32 D_00715364;
extern f32 D_00715368;
extern f32 D_0071536C;
extern M2C_UNK D_00715370;
extern f32 D_00715394;
extern u8 D_00715398;
extern f32 D_007153AC;
extern f32 D_007153B0;
extern f32 D_00715620;
extern f32 D_00715624;
extern f32 D_00715628;
extern f32 D_0071562C;
extern f32 D_00715630;
extern f32 D_0071564C;
extern f32 D_00715650;
extern f32 D_00715654;
extern f32 D_00715674;
extern f32 D_00715678;
extern f32 D_0071567C;
extern f32 D_00715680;
extern f32 D_00715684;
extern f32 D_00715688;
extern f32 D_0071568C;
extern f32 D_0071569C;
extern f32 D_007156A0;
extern f32 D_007156A4;
extern f32 D_007156A8;
extern f32 D_007156BC;
extern f32 D_007157A8;
extern f32 D_007157AC;
extern f32 D_007157B0;
extern f32 D_007157B4;
extern f32 D_007157B8;
extern f32 D_007157BC;
extern f32 D_007157C0;
extern f32 D_007157C4;
extern f32 D_007157C8;
extern f32 D_007157CC;
extern M2C_UNK D_00715808;
extern M2C_UNK D_00715850;
extern M2C_UNK D_00715870;
extern f32 D_00715ABC;
extern f32 D_00715AC0;
extern M2C_UNK D_00715ED0;
extern f32 D_00716E10;
extern f32 D_00716E14;
extern f32 D_00716FC0;
extern f32 D_00716FC4;
extern f32 D_00716FC8;
extern f32 D_00716FCC;
extern f32 D_0071705C;
extern f32 D_00717060;
extern f32 D_00717064;
extern f32 D_00717068;
extern f32 D_0071706C;
extern f32 D_00717070;
extern f32 D_00717074;
extern f32 D_00717290;
extern f32 D_00717294;
extern f32 D_00717298;
extern f32 D_0071729C;
extern u8 D_0072BFB4;
extern s8 D_0072C6C8;
extern M2C_UNK D_0072C6E0;
extern s8 D_00744D90;
extern s128 D_00744DA0;
extern M2C_UNK *D_00744DB4;
extern M2C_UNK *D_00744DB8;
extern M2C_UNK D_00744DD0;
extern s32 D_00745040;
extern s32 D_00745044;
/*
Decompilation failure in function func_00369078:
Found jr instruction at _chunk.s line 1921, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_00369310:
Found jr instruction at _chunk.s line 2110, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_0036988C:
Found jr instruction at _chunk.s line 2309, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_00369964:
Found jr instruction at _chunk.s line 2369, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_00370C24:
Cannot find branch target func_00370C24
*/

void *func_00373174(void *arg0, s32 arg1, void *arg2, f32 fparg0) {
    void *temp_v0;

    temp_v0 = func_0041B800(0xA0);
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006B4BC8;
    func_005D14EC(temp_v0 + 0x10);
    M2C_FIELD(temp_v0, f32 *, 0x94) = fparg0;
    M2C_FIELD(temp_v0, s128 *, 0x50) = (s128) M2C_FIELD(arg0, s128 *, 0);
    M2C_FIELD(temp_v0, s32 *, 0x40) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006B4B80;
    M2C_FIELD(temp_v0, s32 *, 0x90) = arg1;
    M2C_FIELD(temp_v0, s128 *, 0x60) = (s128) M2C_FIELD(arg0, s128 *, 0x10);
    M2C_FIELD(temp_v0, s128 *, 0x70) = (s128) M2C_FIELD(arg2, s128 *, 0);
    M2C_FIELD(temp_v0, s128 *, 0x80) = (s128) M2C_FIELD(arg2, s128 *, 0x10);
    return temp_v0;
}
