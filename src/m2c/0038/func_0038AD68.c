#include "common.h"
#include "m2c_macros.h"

M2C_UNK DIntr();                                    /* extern */
s32 dptoli(s64);                                    /* extern */
f32 func_00115884(void *, M2C_UNK);                 /* extern */
M2C_UNK func_001158B8(void *, M2C_UNK);             /* extern */
M2C_UNK func_001158EC(void *, f32);                 /* extern */
M2C_UNK func_0015BDC8(s32);                         /* extern */
M2C_UNK func_0015BF64(s32);                         /* extern */
u8 *func_0015DA88();                                /* extern */
M2C_UNK func_0015DAD0(u8 *, M2C_UNK);               /* extern */
M2C_UNK func_0015DAD8(u8 *, M2C_UNK, M2C_UNK);      /* extern */
M2C_UNK func_0015DAE0(u8 *, M2C_UNK);               /* extern */
void *func_0016533C(s32);                           /* extern */
M2C_UNK func_00165578(void *, s128 *, s128);        /* extern */
s32 func_0017C9FC(s32, s32);                        /* extern */
M2C_UNK func_00185DBC(void *, f32);                 /* extern */
s128 func_00187F68(s128 *, void *, f32);            /* extern */
s32 func_0018B2C4(s32, s128 *);                     /* extern */
M2C_UNK func_0018B5E8(void *, M2C_UNK);             /* extern */
M2C_UNK func_0018BFA4(void *, s32);                 /* extern */
M2C_UNK func_001A8C78(void *);                      /* extern */
M2C_UNK func_001AA1E8(void *);                      /* extern */
M2C_UNK func_001ACCD8(void *);                      /* extern */
s32 func_001D9B70(s32, s32, s32, s32);              /* extern */
M2C_UNK func_001E45B8(s32, M2C_UNK);                /* extern */
M2C_UNK func_001E48FC(s32, s128 *);                 /* extern */
s32 func_001E497C(s32);                             /* extern */
M2C_UNK func_001E611C(s32);                         /* extern */
M2C_UNK func_001E7614(s32, s128, M2C_UNK);          /* extern */
s32 func_001E8BE8(void *, void *, s128 *);          /* extern */
M2C_UNK func_001F0268(s32);                         /* extern */
s32 func_001F6F14(void *, s32);                     /* extern */
f32 func_001F7074(void *, M2C_UNK, f32);            /* extern */
f32 func_001F713C(void *, M2C_UNK, f32);            /* extern */
f32 func_001F7204(void *, M2C_UNK, f32);            /* extern */
f32 func_001F72A0(void *, M2C_UNK *, M2C_UNK, s32); /* extern */
void *func_00221644();                              /* extern */
s32 func_00235BA0();                                /* extern */
M2C_UNK func_0023C9CC(void *, s32);                 /* extern */
s32 func_0023CAA4(void *, M2C_UNK);                 /* extern */
M2C_UNK func_0023CAE8(void *, M2C_UNK);             /* extern */
s32 func_0023CE90(s32);                             /* extern */
s32 func_0023CEF8(void *, s32);                     /* extern */
M2C_UNK func_0023DEC0(s32, s32 *);                  /* extern */
M2C_UNK func_002478EC(M2C_UNK *);                   /* extern */
M2C_UNK func_00248070(M2C_UNK *, s128 *, M2C_UNK, f32); /* extern */
M2C_UNK func_00248AF4(M2C_UNK *, s32);              /* extern */
M2C_UNK func_00248B10(M2C_UNK *, s32);              /* extern */
M2C_UNK func_0024DA28(M2C_UNK *);                   /* extern */
M2C_UNK func_0024DAC0(M2C_UNK *);                   /* extern */
s32 func_0024DC84(M2C_UNK *, M2C_UNK *);            /* extern */
s32 func_0024EFCC();                                /* extern */
M2C_UNK func_00252BC4(s32, M2C_UNK *, M2C_UNK *, M2C_UNK *); /* extern */
s32 func_00252E1C();                                /* extern */
s32 func_00256444();                                /* extern */
s32 func_00256490(s32, s32, s32);                   /* extern */
M2C_UNK func_0025FF10(s32, s32, M2C_UNK, f32);      /* extern */
M2C_UNK func_00269800(s32, s32, s32);               /* extern */
s32 func_0026A854(void *, f32);                     /* extern */
s32 func_0026AC6C(s32);                             /* extern */
M2C_UNK func_0026AE00(s32, s32, s32);               /* extern */
M2C_UNK func_0026AE18(s32, s32);                    /* extern */
M2C_UNK func_0026AE9C(s32, void *, s32);            /* extern */
s32 func_0026B474(void *);                          /* extern */
M2C_UNK func_0026B5B4(M2C_UNK *, void *, s32);      /* extern */
M2C_UNK func_0026D030(M2C_UNK *);                   /* extern */
M2C_UNK func_0026D0D0(M2C_UNK *);                   /* extern */
s32 func_0026D120(M2C_UNK *);                       /* extern */
M2C_UNK **func_0026D214(M2C_UNK *, s32);            /* extern */
M2C_UNK func_0026DD4C(void *, s32);                 /* extern */
M2C_UNK func_0026DDC8(void *);                      /* extern */
M2C_UNK func_0026DF38(void *, M2C_UNK *, M2C_UNK *); /* extern */
s128 *func_00275D5C(void *, M2C_UNK);               /* extern */
M2C_UNK func_00275F78(void *, s128 *);              /* extern */
s32 func_00275FF8(void *);                          /* extern */
M2C_UNK func_00276234(void *, s128 *);              /* extern */
M2C_UNK func_00276274(s32, s128, s32, s128, f32);   /* extern */
M2C_UNK func_002762A0(s32);                         /* extern */
M2C_UNK func_00276538(void *, s128, f32);           /* extern */
M2C_UNK func_0027655C(void *, s128);                /* extern */
M2C_UNK func_00276598(void *, f32);                 /* extern */
M2C_UNK func_00276B68(void *, void *, M2C_UNK, M2C_UNK, M2C_UNK, s128, s128); /* extern */
M2C_UNK func_00276F68(void *, M2C_UNK *, M2C_UNK, M2C_UNK, f32); /* extern */
M2C_UNK func_00277170(s32, s32, s32);               /* extern */
M2C_UNK func_002773D4(void *, M2C_UNK, M2C_UNK);    /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
M2C_UNK func_0029023C(void *, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK func_002A8C18(void *);                      /* extern */
M2C_UNK func_002A8D84(void *);                      /* extern */
M2C_UNK func_002A9174(void *);                      /* extern */
M2C_UNK func_00314D88(s128, M2C_UNK);               /* extern */
s32 func_00316174(void *, s32);                     /* extern */
M2C_UNK func_00319B50(s32);                         /* extern */
f32 func_00359E48(M2C_UNK);                         /* extern */
void *func_00359E74(s128 *, M2C_UNK);               /* extern */
void *func_00359F44(s128 *, s128 *);                /* extern */
M2C_UNK func_0035A1CC(s128 *, s128 *, void *);      /* extern */
M2C_UNK func_0035AB88(s128 *, M2C_UNK *);           /* extern */
void *func_0035AC84(void *, M2C_UNK *);             /* extern */
M2C_UNK func_0035AEDC(void *);                      /* extern */
s32 func_0035B79C();                                /* extern */
M2C_UNK func_0036252C(s128 *, s128, M2C_UNK, M2C_UNK, f32); /* extern */
M2C_UNK func_00367960(s32);                         /* extern */
f32 func_0036DA14(f32);                             /* extern */
f32 func_0036DBF4(f32);                             /* extern */
f32 func_0036DEC8(f32);                             /* extern */
f32 func_0036F548(M2C_UNK *, f32, f32);             /* extern */
s32 func_003704E8(s32);                             /* extern */
M2C_UNK func_0038D9CC(s32, M2C_UNK);                /* extern */
M2C_UNK func_0038DAC8(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_0038DBF8(s32, M2C_UNK, f32);           /* extern */
M2C_UNK func_0038EBB8(s32, f32, f32);               /* extern */
M2C_UNK func_0038EFC8(s32, f32);                    /* extern */
M2C_UNK func_0038F028(s32, s32, f32, f32);          /* extern */
M2C_UNK func_0038F5D4(s32, s32, f32);               /* extern */
M2C_UNK func_003AFC08(void *);                      /* extern */
s32 func_003AFE58(s32, M2C_UNK, M2C_UNK);           /* extern */
s32 func_003B0A48(s32, s32, s32, M2C_UNK);          /* extern */
s32 func_003B1248(M2C_UNK, s32, M2C_UNK);           /* extern */
M2C_UNK func_003B18B8(s32);                         /* extern */
M2C_UNK func_003B1C18(void *, s32, s64);            /* extern */
u32 func_003B3C60(s32);                             /* extern */
M2C_UNK func_003B45E8(s32, s32, s32, M2C_UNK *);    /* extern */
M2C_UNK func_003B76D0(s32, s32);                    /* extern */
s32 func_003B7738(s32, s128 *, s32);                /* extern */
s32 func_003B7740(s32, M2C_UNK);                    /* extern */
M2C_UNK func_003B7798(s32, s32);                    /* extern */
s32 func_003B7A00(s32, void *);                     /* extern */
s32 func_003BAAC0(s32, M2C_UNK *, M2C_UNK, f32);    /* extern */
M2C_UNK func_003BDC50(void *, s32);                 /* extern */
M2C_UNK func_003E5730(s32, M2C_UNK);                /* extern */
void *func_003E5C70(s32, M2C_UNK);                  /* extern */
s32 func_003E69A0(s32, s32);                        /* extern */
M2C_UNK func_003F9158(s32, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */
void *func_0041B800(M2C_UNK);                       /* extern */
s32 func_00428B40(f32);                             /* extern */
s32 func_0043ECE0(void *, s32, s32);                /* extern */
M2C_UNK func_00441F40(s128 *);                      /* extern */
M2C_UNK func_00441F70(s128 *, s128 *, s128 *);      /* extern */
M2C_UNK func_00443378(void *);                      /* extern */
s128 func_0044BD3C(f32, f32, f32, f32);          /* extern */
f32 func_0044BD5C(s128, s32);                       /* extern */
s128 func_0044BD80(s128, s32, f32);                 /* extern */
M2C_UNK func_0044C3C8(M2C_UNK, f32);                /* extern */
M2C_UNK func_004526F8(s128 *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s128 *func_004A06CC();                              /* extern */
s32 func_004C5DF4(s32, u16 *, void *, M2C_UNK);     /* extern */
M2C_UNK func_004C5EC0(void *, u16 *, void *);       /* extern */
M2C_UNK func_004EF428(s32, void *, void *);         /* extern */
s32 func_005212E0(s64, s32, s32);                   /* extern */
M2C_UNK func_005CADF0(void *, s32 *, void *);       /* extern */
M2C_UNK func_005E75E0(void *, void **, void *);     /* extern */
void *func_005E9A20(s32, void *, s128, s128);       /* extern */
M2C_UNK func_005E9ABC(s32, void *);                 /* extern */
M2C_UNK func_00626C68(void *);                      /* extern */
M2C_UNK func_00626C70(M2C_UNK *);                   /* extern */
M2C_UNK func_00626D48(s32, M2C_UNK *);              /* extern */
M2C_UNK func_00627128(void *, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK iWakeupThread(s32);                         /* extern */
M2C_UNK luaU_dump(s32, s32, s32);                   /* extern */
s32 lua_gettop(s32);                                /* extern */
M2C_UNK lua_pushnil(s32);                           /* extern */
s32 lua_toboolean(s32, M2C_UNK);                    /* extern */
s32 lua_type(s32, M2C_UNK);                         /* extern */
M2C_UNK memmove(void **, void **, s32);             /* extern */
s32 strchr(M2C_UNK);                                /* extern */
s32 strcmp(void *, M2C_UNK *);                      /* extern */
extern f32 D_00635484;
extern f32 D_00635488;
extern u8 D_006354E0;
extern u8 D_006354E1;
extern u8 D_006354EF;
extern u8 D_006354F0;
extern u8 D_006354F2;
extern u8 D_006354F5;
extern M2C_UNK *D_0063D5A8;
extern s32 D_0063D5AC;
extern s32 D_0063F6F4;
extern M2C_UNK D_0063F6F8;
extern void *D_0063F8E0;
extern M2C_UNK D_00646938;
extern M2C_UNK D_006469A0;
extern M2C_UNK D_00646A70;
extern u8 D_00647C90;
extern s32 D_0064942C;
extern u8 D_006496F0;
extern s32 D_00649910;
extern s32 D_00649DC4;
extern s32 D_00649DE0;
extern s32 D_00649DE4;
extern void *D_0064ADF0;
extern M2C_UNK D_00691FC0;
extern s32 D_006981A8;
extern M2C_UNK D_00698E48;
extern M2C_UNK D_0069A080;
extern void *D_006A59F8;
extern M2C_UNK D_006A6AA8;
extern M2C_UNK D_006A7730;
extern M2C_UNK D_006A7740;
extern M2C_UNK D_006A7798;
extern M2C_UNK D_006A7848;
extern M2C_UNK D_006AC460;
extern M2C_UNK D_006AC548;
extern M2C_UNK D_006AC558;
extern M2C_UNK D_006AF400;
extern M2C_UNK D_006AF798;
extern M2C_UNK D_006AF970;
extern f32 D_006C3FFC;
extern f32 D_006C88C4;
extern f32 D_006C88CC;
extern f32 D_006CF1F4;
extern f32 D_006CF1F8;
extern f32 D_006CF1FC;
extern f32 D_006CF200;
extern f32 D_006D39F4;
extern M2C_UNK D_006D4170;
extern f32 D_006D4190;
extern f32 D_006D4194;
extern f32 D_006D4198;
extern f32 D_006D419C;
extern M2C_UNK D_006D5A80;
extern M2C_UNK D_006D5AA0;
extern M2C_UNK D_006D5AC0;
extern M2C_UNK D_006D5AE0;
extern f32 D_006DD064;
extern f32 D_006DD068;
extern f32 D_006DD06C;
extern f32 D_006DD070;
extern f32 D_006DD074;
extern f32 D_006DD078;
extern M2C_UNK D_006E6D38;
extern f32 D_006EB938;
extern M2C_UNK D_006ED9F0;
extern M2C_UNK D_006EDA00;
extern M2C_UNK D_00704A90;
extern M2C_UNK D_00704AB0;
extern M2C_UNK D_00704AD0;
extern f32 D_00704AD8;
extern s128 D_00707B10;
extern s128 D_00707B30;
extern s128 D_00707B50;
extern s128 D_00707B70;
extern f32 D_0070FB70;
extern f32 D_0070FB74;
extern M2C_UNK D_0071D280;
extern M2C_UNK D_0071DF88;
extern M2C_UNK D_0071DF90;
extern M2C_UNK D_0071DF98;
extern M2C_UNK D_0071DFA8;
extern f32 D_0071FEE8;
extern f32 D_0071FEEC;
extern f32 D_0071FEF0;
extern f32 D_0071FEF4;
extern M2C_UNK D_007207D0;
extern M2C_UNK D_00720A70;
extern s32 D_0072C69C;
extern s8 D_0072C6C8;
extern M2C_UNK D_0072C6E0;
extern s8 D_0072C828;
extern s8 D_0072C868;
extern s8 D_0072C878;
extern M2C_UNK *D_0072C980;
extern M2C_UNK *D_0072CB18;
extern M2C_UNK *D_0072CBE0;
extern s8 D_00732230;
extern M2C_UNK D_00732240;
extern M2C_UNK D_00734110;
extern s8 D_00734940;
extern s8 D_00734948;
extern M2C_UNK *D_00734950;
extern M2C_UNK *D_00734958;
extern s8 D_007359D0;
extern M2C_UNK D_007359E0;
extern s8 D_0073B8E0;
extern s8 D_0073B8E8;
extern s8 D_0073B8F0;
extern s128 D_0073B900;
extern s128 D_0073B910;
extern s128 D_0073B920;
extern M2C_UNK D_0074E440;
extern M2C_UNK D_0074F040;
/*
Decompilation failure in function func_002598DC:
Found jr instruction at _chunk_133143.s line 3206, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_002ED174:
Found jr instruction at _chunk_133143.s line 4991, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/

void func_0038AD68(s8 *arg0) {
    s32 var_t5;
    s32 var_t7;
    s8 *var_a0;
    s8 *var_t6;

    var_a0 = arg0;
    var_t5 = 0x7F;
    var_t6 = var_a0;
    do {
        M2C_FIELD(var_t6, s32 *, 0xC) = 0;
        var_t5 -= 1;
        var_t6 += 0x20;
    } while (var_t5 != -1);
    var_t7 = 0x7F;
    do {
        *var_a0 = 0;
        var_t7 -= 1;
        var_a0 += 0x20;
    } while (var_t7 >= 0);
}
