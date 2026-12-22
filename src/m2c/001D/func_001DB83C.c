#include "common.h"
#include "m2c_macros.h"

s32 func_0010091C(s32);                             /* extern */
s32 func_00100958(s32, s32, void *, M2C_UNK *);     /* extern */
M2C_UNK func_001D3E78(void *, s32, s32);            /* extern */
M2C_UNK func_001D47D0(void *, s32, s32);            /* extern */
M2C_UNK func_001D5170(void *, s32, s32);            /* extern */
M2C_UNK func_001D5974(void *, s32, s32);            /* extern */
M2C_UNK func_001D6354(void *, s32, s32);            /* extern */
M2C_UNK func_001D6D70(void *, s32, s32);            /* extern */
M2C_UNK func_001D788C(void *, s32, s32);            /* extern */
M2C_UNK func_001D8024(void *, s32, s32);            /* extern */
M2C_UNK func_001D89E0(void *, s32, s32);            /* extern */
M2C_UNK func_001D8E18(M2C_UNK *);                   /* extern */
M2C_UNK func_001D8E20();                            /* extern */
M2C_UNK func_001D8FE8(M2C_UNK *);                   /* extern */
M2C_UNK func_001D908C(M2C_UNK *);                   /* extern */
M2C_UNK func_001D92E0(M2C_UNK *, s32);              /* extern */
M2C_UNK func_001D92E8(M2C_UNK *);                   /* extern */
M2C_UNK func_001D92F4(M2C_UNK *);                   /* extern */
M2C_UNK func_001D9EBC(s32, void *);                 /* extern */
M2C_UNK func_001DA1E8(s32);                         /* extern */
#ifdef VERSION_SCPS_15096
M2C_UNK _ZN10FileSystem9cacheFileEv(s32);           /* extern */
#endif
M2C_UNK func_001DD010(s32);                         /* extern */
s32 func_002BB0D0();                                /* extern */
s32 func_002BB0F4(s32);                             /* extern */
M2C_UNK func_0036D5A8(void *);                      /* extern */
M2C_UNK func_0036D610(void *, s32, s32);            /* extern */
M2C_UNK func_0036EDAC(s32, s32, M2C_UNK *);         /* extern */
M2C_UNK func_0036EDE8(s32);                         /* extern */
M2C_UNK sceCdInit(M2C_UNK);                     /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */
M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
M2C_UNK func_00438E28(M2C_UNK, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_00439240();                            /* extern */
s32 sceSifResetIop(M2C_UNK *, M2C_UNK);              /* extern */
s32 sceSifSyncIop();                                /* extern */
s32 func_001D39B4(void **arg0, s32 arg1);           /* static */
s32 func_001D430C(void **arg0, s32 arg1);           /* static */
s32 func_001D4CAC(void **arg0, s32 arg1);           /* static */
s32 func_001D54B0(void **arg0, s32 arg1);           /* static */
s32 func_001D5E90(void **arg0, s32 arg1);           /* static */
s32 func_001D68AC(void **arg0, s32 arg1);           /* static */
s32 func_001D73C8(void **arg0, s32 arg1);           /* static */
s32 func_001D7B60(void **arg0, s32 arg1);           /* static */
s32 func_001D8530(void **arg0, s32 arg1);           /* static */
s32 func_001DA138(void *arg1, s8 *arg2);            /* static */
s32 func_001DA194(void *arg1, u8 *arg2);            /* static */
extern s32 D_0063F7E8;
extern M2C_UNK D_0063F840;
extern M2C_UNK **D_0063F880;
extern M2C_UNK D_006AD4A0;
extern M2C_UNK D_006AD508;
extern M2C_UNK D_006DB2A8;
extern M2C_UNK D_006DB2C0;
extern M2C_UNK D_006DB3E0;
extern s8 D_0072C7D8;
extern M2C_UNK D_00771CC0;

s32 func_001DB83C(s32 arg0) {
    func_001D9EBC(arg0, func_001D9DE8());
#ifdef VERSION_SCPS_15096
    _ZN10FileSystem9cacheFileEv(arg0);
#else
    func_001DA1E8(arg0);
#endif
    return 1;
}
