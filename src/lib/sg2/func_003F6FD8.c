#include "common.h"
#include "m2c_macros.h"

s32 DIntr();                                        /* extern */
M2C_UNK Sg2ExStAdpcmOpenFake(void *);               /* extern */
M2C_UNK ____SetVolCommon(void *, s64, s32);         /* extern */
M2C_UNK ____StatusWork(void *);                     /* extern */
s64 __umoddi3(s64, M2C_UNK);                        /* extern */
M2C_UNK func_003F7590(void *, s32);                 /* extern */
M2C_UNK func_003FBE28();                            /* extern */
M2C_UNK func_003FDCA0(M2C_UNK, s32);                /* extern */
M2C_UNK func_003FFA78(s32, s32);                    /* extern */
M2C_UNK func_003FFAE8(s32, s32);                    /* extern */
s32 func_00400890(s32);                             /* extern */
s32 func_00400B58(s32);                             /* extern */
M2C_UNK func_00402658(void *);                      /* extern */
M2C_UNK func_004026D8(s64);                         /* extern */
s32 func_00402838(s64);                             /* extern */
s32 func_00402888(s64, s32);                        /* extern */
M2C_UNK func_004028A0(M2C_UNK);                     /* extern */
void *func_00403410();                              /* extern */
u64 func_00422D30(u64, u64);                    /* extern */
M2C_UNK func_004387C8(M2C_UNK *);                   /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
s32 func_003F6250(s32 arg0, s32 arg1);              /* static */
M2C_UNK func_003F7850(void *, M2C_UNK, s32, s32);   /* static */
extern M2C_UNK D_00727460;
extern s32 D_0072C470;
extern f32 D_0072C474;
extern s32 D_0072C604;
extern s32 D_0072C608;
extern s32 D_0072C60C;
extern s32 (*D_0072C610)(void *, s32, s32, s32);
extern void (*D_00746E40)();
extern M2C_UNK D_00746EC0;
extern s32 D_00746EF0;
/*
Decompilation failure in function func_003F7850:
Cannot find branch target func_003F7850
*/

s32 func_003F6FD8(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x2D8) = arg1;
    return 0;
}
