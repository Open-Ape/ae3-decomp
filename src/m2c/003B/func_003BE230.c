#include "common.h"
#include "m2c_macros.h"

s32 DIntr();                                        /* extern */
s32 IsT10K();                                       /* extern */
s8 XmlUtf8Encode(s32, void *);                      /* extern */
M2C_UNK ____SetVolCommon(void *, s64, s32);         /* extern */
M2C_UNK ____StatusWork(void *);                     /* extern */
s64 __umoddi3(s64, M2C_UNK);                        /* extern */
s32 copyEntityTable(void *, void *, void *);        /* extern */
s32 deflate(void *, M2C_UNK);                       /* extern */
s32 deflateEnd(void *);                             /* extern */
s32 deflateInit_(void *, M2C_UNK, M2C_UNK *, M2C_UNK); /* extern */
s32 errorProcessor(void *, void *, void *, void *); /* extern */
M2C_UNK func_003BD2E0(M2C_UNK *, s32);              /* extern */
M2C_UNK func_003BD338(M2C_UNK *, M2C_UNK *, f32);   /* extern */
M2C_UNK func_003BD398(M2C_UNK *, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_003BD3B0(M2C_UNK *, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_003BD450(M2C_UNK *, M2C_UNK *, M2C_UNK *); /* extern */
f32 func_003BD470(M2C_UNK *, M2C_UNK *);            /* extern */
M2C_UNK func_003BD498(M2C_UNK *, M2C_UNK *);        /* extern */
M2C_UNK func_003BDCF0(void *, void *, f32);         /* extern */
M2C_UNK func_003BDD08(void *);                      /* extern */
M2C_UNK func_003BE148(f32);                         /* extern */
M2C_UNK func_003BE160(s32, s32, f32);               /* extern */
M2C_UNK func_003BE178(s32, s32, f32);               /* extern */
s32 func_003BE658(void *);                          /* extern */
M2C_UNK func_003BFBF8(s32 (*)(void *));             /* extern */
f32 func_003C0A70(M2C_UNK);                         /* extern */
f32 func_003C0C00(M2C_UNK *, M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
f32 func_003C1470(s32, s32, void *, s32);           /* extern */
s32 func_003C1D18(void *arg2);                      /* extern */
s32 func_003C1F08();                                /* extern */
s32 func_003C2008(void *arg2);                      /* extern */
s32 func_003C2108(void *arg2);                      /* extern */
s32 func_003C2548(void *, s32, M2C_UNK *, s32);     /* extern */
s32 func_003C2B88(void *, s32, M2C_UNK *, M2C_UNK *, f32, f32); /* extern */
s32 func_003C3588();                                /* extern */
s32 func_003C3D80(M2C_UNK *, f32 *, void *, s32);   /* extern */
M2C_UNK func_003C3E40(void *, f32, f32, f32);       /* extern */
M2C_UNK func_003C4008(void *, f32, f32, f32);       /* extern */
s32 func_003C4608(s32, M2C_UNK, f32, f32);          /* extern */
M2C_UNK func_003C48A0();                            /* extern */
u8 func_003C4DB0(u8);                               /* extern */
s32 func_003D7180(s32);                             /* extern */
s32 func_003D7A68(void *, s32, s32, s32 *);         /* extern */
s32 func_003E4220(void *, s32, s32, void *);        /* extern */
s32 func_003E4780(s32);                             /* extern */
s32 func_003E4948();                                /* extern */
s32 func_003E5360(void *, s32, s32);                /* extern */
M2C_UNK func_003F6250(s32, s32);                    /* extern */
M2C_UNK func_003F7540(void *, M2C_UNK);             /* extern */
M2C_UNK func_003F7590(void *, s32);                 /* extern */
M2C_UNK func_003FFA78(s32, s32);                    /* extern */
M2C_UNK func_003FFAE8(s32, s32);                    /* extern */
M2C_UNK func_00402658(void *);                      /* extern */
M2C_UNK func_004026D8(s64);                         /* extern */
s32 func_00402838(s64);                             /* extern */
M2C_UNK func_004028A0(M2C_UNK);                     /* extern */
u64 func_00422D30(u64, u64);                    /* extern */
M2C_UNK func_00435B10(s32, M2C_UNK);                /* extern */
M2C_UNK func_00435B90(void *);                      /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
M2C_UNK hashTableIterInit(void *, s32);             /* extern */
s32 *hashTableIterNext(void *);                     /* extern */
s32 inflateReset(void *, void *);                   /* extern */
s32 isSpace(s8);                                    /* extern */
void *lookup(void *, s32, M2C_UNK);                 /* extern */
void *luaA_index();                                 /* extern */
void *luaA_indexAcceptable();                       /* extern */
M2C_UNK luaC_collectgarbage(void *);                /* extern */
M2C_UNK luaD_growstack(s32);                        /* extern */
s32 luaV_tostring(void *, void *);                  /* extern */
M2C_UNK memcpy(s32, s32, s32);                      /* extern */
s32 poolCopyString(void *, s32);                    /* extern */
s32 poolGrow(void *);                               /* extern */
M2C_UNK sceCdLayerSearchFile(M2C_UNK);              /* extern */
M2C_UNK subdate();                                  /* extern */
u8 unicode_byte_type(s8, s8);                       /* extern */
void *zcalloc(s32, M2C_UNK, M2C_UNK);               /* extern */
M2C_UNK zcfree(s32, void *);                        /* extern */
f32 func_003C17B0();                                /* static */
s32 func_003C1F58(void *arg2);                      /* static */
s32 func_003C3648(s32, s32, s32, s32);              /* static */
void *func_003E4C80(void *arg0, s32 *arg1, s32 arg2, s32 arg3); /* static */
extern M2C_UNK D_003E4BB0;
extern u8 D_0069A4CD;
extern s32 D_0069A514;
extern s32 D_0069A520;
extern s32 D_0069A528;
extern s32 D_0069A534;
extern s32 D_0069A560;
extern s32 D_0069A564;
extern f32 D_00721700;
extern f32 D_00721704;
extern f32 D_00721780;
extern f32 D_00721784;
extern f32 D_007217CC;
extern f32 D_007217EC;
extern f32 D_007217F0;
extern f32 D_007217F4;
extern f32 D_00721804;
extern f32 D_0072181C;
extern f32 D_00721820;
extern f32 D_00721828;
extern M2C_UNK D_007244A0;
extern M2C_UNK D_007249A0;
extern M2C_UNK D_00724AA0;
extern M2C_UNK D_00725CE8;
extern M2C_UNK D_00726508;
extern M2C_UNK D_00726518;
extern M2C_UNK D_0072C090;
extern M2C_UNK D_0072C178;
extern M2C_UNK D_0072C180;
extern M2C_UNK D_0072C188;
extern s32 D_0072C470;
extern s32 D_0072C604;
extern s32 D_0072C608;
extern s32 D_0072C60C;
extern s32 (*D_0072C610)(void *, s32, s32, s32);
extern s32 D_00745F80;
extern M2C_UNK (*D_00746E40)();
extern M2C_UNK D_00746EC0;
extern s32 D_00746EF0;
extern M2C_UNK func_003E49D0;
extern M2C_UNK func_003E4AB0;
extern M2C_UNK func_003F61B0;
/*
Decompilation failure in function func_003C17B0:
Found jr instruction at _chunk_456.s line 880, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/
/*
Decompilation failure in function func_003E0B88:
Found jr instruction at _chunk_456.s line 4426, but the corresponding jump table is not provided.
Please include it in the input .s file(s), or in an additional file.
*/

void func_003BE230(s32 arg0, s32 arg1, void *arg2) {
    func_003BE148(M2C_FIELD(arg2, f32 *, 0));
    func_003BE160(arg0, arg0, M2C_FIELD(arg2, f32 *, 4));
    func_003BE178(arg0, arg0, M2C_FIELD(arg2, f32 *, 8));
}
