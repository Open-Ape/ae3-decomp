#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001D9EBC(s32, void *);                 /* extern */
M2C_UNK func_001DA1E8(s32);                         /* extern */
#ifdef VERSION_SCPS_15096
M2C_UNK _ZN10FileSystem9cacheFileEv(s32);           /* extern */
#endif

s32 func_001DB83C(s32 arg0) {
    func_001D9EBC(arg0, func_001D9DE8());
#ifdef VERSION_SCPS_15096
    _ZN10FileSystem9cacheFileEv(arg0);
#else
    func_001DA1E8(arg0);
#endif
    return 1;
}
