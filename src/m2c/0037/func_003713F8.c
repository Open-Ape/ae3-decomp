#include "common.h"
#include "quadword_pair.h"
#include "m2c_macros.h"

M2C_UNK func_00101584(s32, s32);                    /* extern */
M2C_UNK func_001015D0(s32);                         /* extern */
s32 func_002369B4();                                /* extern */
M2C_UNK func_0035AB88(M2C_UNK *, M2C_UNK *);        /* extern */
M2C_UNK func_0036C8EC(s32);                         /* extern */
M2C_UNK func_0036C9FC(void *, s32, u32, s32);       /* extern */
M2C_UNK func_0036CB04(void *, s32);                 /* extern */
M2C_UNK func_0036CB84(void *, s32);                 /* extern */
s32 *func_0036D6F4(s32, const QuadwordPair *);                            /* extern */
M2C_UNK func_0036E294(s32, s32);                    /* extern */
M2C_UNK func_0036E368(s32);                         /* extern */
M2C_UNK func_0036EDE8(s32);                         /* extern */
M2C_UNK func_0036F178(s32);                         /* extern */
M2C_UNK func_0036F2DC();                            /* extern */
M2C_UNK func_0036F3C0(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_003700FC(M2C_UNK, M2C_UNK);            /* extern */
s32 func_00370AE4(s32);                             /* extern */
s32 func_00370CF8();                                /* extern */
M2C_UNK func_00370DEC(s32, s32);                    /* extern */
M2C_UNK func_0037100C(s32);                         /* extern */
M2C_UNK func_003710E0(s32);                         /* extern */
s32 func_00372B84();                                /* extern */
M2C_UNK func_003E5C70(s32, M2C_UNK);                /* extern */
M2C_UNK func_003E5F90(s32);                         /* extern */
M2C_UNK func_003E61D8(s32, M2C_UNK);                /* extern */
s32 func_003E66A0(M2C_UNK);                         /* extern */
M2C_UNK func_003E6838(s32, M2C_UNK *, void *, M2C_UNK *); /* extern */
s32 func_003EEA60();                                /* extern */
M2C_UNK func_003EEAF0(s32);                         /* extern */
M2C_UNK sceGsSyncPath(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK *);                   /* extern */
M2C_UNK func_0041A3D8(s32);                         /* extern */
M2C_UNK *func_0041B800(M2C_UNK);                    /* extern */
M2C_UNK memmove(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_0042BDA0(M2C_UNK, M2C_UNK *, s32);     /* extern */
M2C_UNK func_00435D60(M2C_UNK);                     /* extern */
s32 DIntr();                                /* extern */
M2C_UNK func_0043FBF0(s32);                         /* extern */
M2C_UNK LoadExecPS2(s32, M2C_UNK, void *);        /* extern */
M2C_UNK func_005B9968(M2C_UNK *, s32 *, void *, s32); /* extern */
M2C_UNK func_005B9988(s32);                         /* extern */
M2C_UNK func_005B9A50(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_005B9A94(s32, s32 *, void *, s32);     /* extern */
s32 func_005B9C10(s32, s32, void *, M2C_UNK, M2C_UNK *); /* extern */
M2C_UNK func_005B9E6C(s32);                         /* extern */
M2C_UNK func_005B9E88(M2C_UNK *);                   /* extern */
M2C_UNK func_005B9EFC(M2C_UNK *, s32);              /* extern */
M2C_UNK func_005B9F58(s32, s32);                    /* extern */
M2C_UNK func_005B9F78(s32);                         /* extern */
M2C_UNK func_005B9F94(M2C_UNK *);                   /* extern */
M2C_UNK func_005BA048(s32);                         /* extern */
M2C_UNK func_005BA064(s32);                         /* extern */
M2C_UNK func_005BA654(M2C_UNK *, s32);              /* extern */
M2C_UNK func_005BB918(M2C_UNK *, s32);              /* extern */
M2C_UNK func_005BBD04(M2C_UNK *, s32);              /* extern */
M2C_UNK func_005BD314(M2C_UNK *, s32);              /* extern */
M2C_UNK func_005C457C(M2C_UNK *, s32);              /* extern */
M2C_UNK func_005C5EC8(M2C_UNK *, s32);              /* extern */
M2C_UNK func_005C8F54(M2C_UNK *, s32);              /* extern */
M2C_UNK func_005CADF0(void *, s32 *, void *);       /* extern */
M2C_UNK func_005CAF4C(M2C_UNK *, void *);           /* extern */
M2C_UNK func_005CAF5C(M2C_UNK *);                   /* extern */
M2C_UNK func_005CAF8C(M2C_UNK *, s32);              /* extern */
M2C_UNK func_005CEC4C(M2C_UNK *, s32);              /* extern */
M2C_UNK func_005CF714(M2C_UNK *, s32);              /* extern */
M2C_UNK func_005D0174(M2C_UNK *, s32);              /* extern */
s32 func_0036EDAC(M2C_UNK *arg1, M2C_UNK *arg2, M2C_UNK *); /* static */
s32 func_0036EE4C(s32 arg0, M2C_UNK *, M2C_UNK *);  /* static */
void func_0036F150(s32 *arg0, s32 arg1, s32 arg2, s32 arg3); /* static */
void func_0036F18C(s32 *arg0);                      /* static */
extern s32 D_0063526C;
extern s32 D_00635470;
extern u8 D_006354D0;
extern u8 D_00647930;
extern s32 D_00649714;
extern s32 D_0069821C;
extern M2C_UNK D_00698220;
extern s32 D_00698230;
extern s32 D_00698234;
extern M2C_UNK D_00698238;
extern M2C_UNK D_00698248;
extern u8 D_00698E40;
extern M2C_UNK D_00698E48;
extern s32 D_00699818;
extern u8 D_0069981C;
extern M2C_UNK D_006AE290;
extern M2C_UNK D_007154E8;
extern M2C_UNK D_00715528;
extern M2C_UNK D_00715618;
extern M2C_UNK D_007156E8;
extern M2C_UNK D_007156F0;
extern M2C_UNK D_00715728;
extern M2C_UNK D_00715820;
extern M2C_UNK D_00715828;
extern M2C_UNK D_00715830;
extern M2C_UNK D_00716A00;
extern M2C_UNK D_00716A18;
extern s32 D_00744DB0;
extern M2C_UNK **D_00744DB4;
extern M2C_UNK *D_00745040;
extern M2C_UNK D_00745050;
extern M2C_UNK D_00745070;
extern M2C_UNK D_10000;
extern M2C_UNK D_1FA0000;
extern M2C_UNK D_77390F;
extern M2C_UNK InitTLB;
extern M2C_UNK func_005B9950;

s32 func_003713F8(void *table, const QuadwordPair *key) {
    s32 *temp_v0;
    s32 var_t7;

    temp_v0 = func_0036D6F4(*(s32 *)table, key);
    var_t7 = 0;
    if (temp_v0 != NULL) {
        var_t7 = *temp_v0;
    }
    return var_t7;
}
