#include "common.h"
#include "m2c_macros.h"

s32 DIntr();                                        /* extern */
s32 XML_ParserCreate(M2C_UNK);                      /* extern */
M2C_UNK XML_ParserFree(s32);                        /* extern */
M2C_UNK XML_SetCharacterDataHandler(s32, void (*)(void **)); /* extern */
M2C_UNK XML_SetCommentHandler(s32, void (*)(void **)); /* extern */
M2C_UNK XML_SetElementHandler(s32, void (*)(void **), void (*)(void **)); /* extern */
M2C_UNK XML_SetUserData(s32, void *);               /* extern */
u32 deflate(void *, M2C_UNK);                       /* extern */
M2C_UNK deflateEnd(void *);                         /* extern */
s32 deflateInit2_(void *, s32, M2C_UNK, M2C_UNK, s32, M2C_UNK *, M2C_UNK *, M2C_UNK *); /* extern */
s32 fptodp(f32);                                    /* extern */
s32 func_0015DA88();                                /* extern */
M2C_UNK func_0015DAD0();                    /* extern */
M2C_UNK func_0015DAD8();       /* extern */
M2C_UNK func_0015DAE0();                /* extern */
M2C_UNK func_0015DAE8();   /* extern */
s32 func_001DD6B0();                                /* extern */
M2C_UNK func_001DD930(); /* extern */
M2C_UNK func_001DDB60();                   /* extern */
s32 func_001E155C();   /* extern */
s32 func_001EEE34();                                /* extern */
M2C_UNK func_001EF084();                 /* extern */
M2C_UNK func_001EF33C();                      /* extern */
s32 func_001EFA28();                  /* extern */
M2C_UNK func_001F23F0();                /* extern */
M2C_UNK func_001F24D4();                         /* extern */
s32 func_001F273C();                             /* extern */
void *func_00221644();                              /* extern */
void *func_003391EC();                              /* extern */
M2C_UNK func_0035AB88(); /* extern */
M2C_UNK func_0035B0A8();                 /* extern */
s32 func_0035E404();                       /* extern */
M2C_UNK func_0035E474();                         /* extern */
M2C_UNK func_0035E4AC();                         /* extern */
M2C_UNK func_0035E5FC();                /* extern */
M2C_UNK func_0035FE34();                   /* extern */
M2C_UNK func_00360040(); /* extern */
s32 func_00360108();   /* extern */
M2C_UNK func_00361AD4();                   /* extern */
M2C_UNK func_0036252C(); /* extern */
M2C_UNK **func_00362B08();                          /* extern */
M2C_UNK func_00362CD4();                         /* extern */
M2C_UNK func_00362D14();                /* extern */
M2C_UNK func_00362D64();                         /* extern */
M2C_UNK func_003634D8();                            /* extern */
s32 func_00363924();                                /* extern */
u8 *func_00363CDC();                                /* extern */
s32 func_00363CE8();                                /* extern */
f32 func_00363D38();                    /* extern */
s32 func_00363DC8();                    /* extern */
s32 func_0036484C(const void *, u128, s32, f32); /* extern */
s32 func_00368C30();                             /* extern */
M2C_UNK func_00368C3C();               /* extern */
s32 func_00369918();                             /* extern */
s32 func_0036B250();                                /* extern */
s32 func_0036B264();                                /* extern */
M2C_UNK func_0036C178();      /* extern */
M2C_UNK func_0036CB84();                 /* extern */
M2C_UNK func_0036E294();                    /* extern */
s32 func_0036EC30();                                /* extern */
M2C_UNK *func_0036EDAC(); /* extern */
M2C_UNK func_0036EDE8();                   /* extern */
s32 func_0036F10C();                       /* extern */
M2C_UNK func_0036F12C();                      /* extern */
M2C_UNK func_0036F150(); /* extern */
s32 func_003704E8();                             /* extern */
s32 func_0037052C();                             /* extern */
M2C_UNK func_00370560();              /* extern */
s32 func_003705AC();                                /* extern */
M2C_UNK func_00379128();                            /* extern */
M2C_UNK func_0037913C();                            /* extern */
M2C_UNK func_003794F8();          /* extern */
M2C_UNK func_0037A598(); /* extern */
s64 func_003B11D0(); /* extern */
s32 func_003D15C8(); /* extern */
M2C_UNK func_003D2F78();                      /* extern */
M2C_UNK func_003D6DE8(s32, void (*)(void **));      /* extern */
s32 func_003D6ED8();              /* extern */
M2C_UNK func_003E5730();                /* extern */
M2C_UNK *func_003E5C70();               /* extern */
s32 func_003F6440();      /* extern */
int func_003F64B8();                       /* extern */
M2C_UNK func_00400530();          /* extern */
M2C_UNK *func_00402E38();                  /* extern */
M2C_UNK func_00402F18();              /* extern */
M2C_UNK func_00415988();                   /* extern */
M2C_UNK func_0041A3B0();                   /* extern */
M2C_UNK func_0041A3D8();                   /* extern */
M2C_UNK *func_0041B800();                    /* extern */
M2C_UNK *func_0041B8B0();                        /* extern */
M2C_UNK func_0043DF80();                       /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
M2C_UNK func_0049C0A4(); /* extern */
M2C_UNK func_005B8E28(); /* extern */
M2C_UNK func_005B8F18();          /* extern */
M2C_UNK func_005B8FBC();                   /* extern */
M2C_UNK func_005B9010();          /* extern */
M2C_UNK func_005B936C();                   /* extern */
M2C_UNK func_005B9474();        /* extern */
M2C_UNK func_005B94D8();                   /* extern */
M2C_UNK func_005B94EC();                      /* extern */
M2C_UNK func_005B952C();  /* extern */
M2C_UNK func_005B9968(); /* extern */
M2C_UNK func_005B9A50();           /* extern */
M2C_UNK func_005B9A94(); /* extern */
M2C_UNK func_005B9AB4(); /* extern */
M2C_UNK *func_005B9C10(); /* extern */
M2C_UNK func_005B9CDC();     /* extern */
M2C_UNK func_005B9E88();                   /* extern */
M2C_UNK func_005B9EA4();       /* extern */
M2C_UNK func_005B9EFC();        /* extern */
M2C_UNK func_005B9F58();                    /* extern */
M2C_UNK func_00626C68();                       /* extern */
M2C_UNK func_00626C70();                  /* extern */
M2C_UNK func_00626D48();          /* extern */
M2C_UNK func_00626FB0();                /* extern */
M2C_UNK func_00627128(); /* extern */
M2C_UNK func_00627600();       /* extern */
M2C_UNK func_00627718();            /* extern */
u32 inflate(void *, M2C_UNK);                       /* extern */
M2C_UNK lua_gettable(s32, M2C_UNK);                 /* extern */
M2C_UNK lua_load(s32, M2C_UNK *, void *, M2C_UNK *); /* extern */
M2C_UNK lua_newtable(s32);                          /* extern */
s32 lua_pcall(M2C_UNK);                             /* extern */
M2C_UNK lua_pushstring(s32, s32);                   /* extern */
M2C_UNK lua_settable(s32, M2C_UNK);                 /* extern */
s32 lua_type(s32, M2C_UNK);                         /* extern */
s32 memcmp(void *, void *, u32);                    /* extern */
M2C_UNK memcpy(M2C_UNK *, u32, M2C_UNK **);         /* extern */
M2C_UNK memmove(M2C_UNK *, u32, M2C_UNK **);        /* extern */
M2C_UNK sceGsSyncV(M2C_UNK);                        /* extern */
s32 *sceSifAllocIopHeap(M2C_UNK);                   /* extern */
u32 strlen(u32);                                    /* extern */
void func_0036C44C();                    /* static */
void func_0036C470();                    /* static */
void func_0036C494();                    /* static */
void func_0036C4B8();                    /* static */
void func_0036C4DC();                    /* static */
f32 func_0036DF78();                      /* static */
void func_0036F0C4();                  /* static */
void func_0036F18C();                     /* static */
void *func_0036F1EC();                    /* static */
void func_0036F3C0();           /* static */
extern s32 D_006496F8;
extern s32 D_006496FC;
extern s32 D_00697D4C;
extern s32 D_00697F10;
extern s32 D_00697F3C;
extern s32 D_00697F90;
extern M2C_UNK D_00697F94;
extern s128 D_00697FA0;
extern s32 D_006981D0;
extern void **D_006981D8;
extern M2C_UNK *D_006981E0;
extern M2C_UNK D_006981E4;
extern s32 D_006981E8;
extern u8 D_006981EC;
extern s32 D_006981F0;
extern f32 D_006981F4;
extern u8 D_006981F8;
extern u8 D_006981F9;
extern u8 D_006981FA;
extern s32 D_006981FC;
extern u8 D_00698200;
extern M2C_UNK D_00698204;
extern s32 D_00698208;
extern M2C_UNK *D_00698218;
extern M2C_UNK D_00698220;
extern s32 D_00698230;
extern s32 D_00698234;
extern M2C_UNK D_00698238;
extern M2C_UNK D_00698248;
extern s32 D_00698E3C;
extern M2C_UNK *D_006B3EB0;
extern M2C_UNK D_006B3F58;
extern M2C_UNK D_006B3FE8;
extern M2C_UNK D_006B4020;
extern M2C_UNK D_006B40C8;
extern M2C_UNK D_007151A0;
extern M2C_UNK D_007151B8;
extern M2C_UNK *D_007151D0;
extern M2C_UNK D_007151E0;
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
extern M2C_UNK D_00715398;
extern M2C_UNK D_007153A0;
extern f32 D_007153AC;
extern f32 D_007153B0;
extern M2C_UNK *D_007153B8;
extern M2C_UNK D_007153C8;
extern M2C_UNK D_007153E0;
extern M2C_UNK *D_00715418;
extern M2C_UNK D_00715480;
extern M2C_UNK D_00715490;
extern M2C_UNK D_00715538;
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
extern M2C_UNK D_007156E8;
extern M2C_UNK D_007156F0;
extern M2C_UNK *D_00715728;
extern M2C_UNK D_00715748;
extern M2C_UNK D_007157A0;
extern u32 D_0072BFB0;
extern u8 D_0072BFB4;
extern void *D_00744D78;
extern s8 D_00744D80;
extern s32 D_00744D88;
extern s8 D_00744D90;
extern s128 D_00744DA0;
extern s32 D_00744DB0;
extern u32 D_00744DB4;
extern u32 D_00744DB8;
extern M2C_UNK D_00772900;
extern M2C_UNK D_10000;
extern M2C_UNK D_1FA0000;
extern M2C_UNK D_77390F;
extern M2C_UNK func_0036C500;
extern M2C_UNK func_0036C528;
extern M2C_UNK func_0036C778;
extern M2C_UNK func_0036C7C8;
extern M2C_UNK func_005B9950;
/*
Decompilation failure in function func_0036988C:
Found jr instruction at _chunk.s line 108, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/

void func_0036A620(void *arg0) {
    u8 scratch[16];
    M2C_UNK *temp_v0;
    M2C_UNK *var_s0;
    void *var_s1;

    var_s1 = arg0;
    temp_v0 = func_0041B800(0x34);
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = NULL;
    var_s0 = temp_v0;
    M2C_FIELD(temp_v0, s32 *, 4) = 0;
    func_005B94D8((u8 *)temp_v0 + 8);
    func_005B94D8((u8 *)var_s0 + 0x18);
    func_005B9010(var_s0, 0);
    M2C_FIELD(var_s0, s32 *, 0x28) = 0;
    M2C_FIELD(var_s0, s32 *, 0x2C) = 0;
    M2C_FIELD(var_s0, s32 *, 0x30) = 0;
    M2C_FIELD(var_s1, M2C_UNK **, 0) = var_s0;
    M2C_FIELD(var_s1, s32 *, 0x14) = 0;
    M2C_FIELD(var_s1, s32 *, 0x10) = 0;
    M2C_FIELD(var_s1, s32 *, 0xC) = 0;
    M2C_FIELD(var_s1, s32 *, 8) = 0;
    M2C_FIELD(var_s1, s32 *, 4) = 0;
    return;
}
