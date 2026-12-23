#include "common.h"
#include "m2c_macros.h"

char *func_001D9DE8(s32, char *);
M2C_UNK func_001D9EBC(s32, void *);
M2C_UNK func_001DA1E8(s32);
#ifdef VERSION_SCPS_15096
M2C_UNK _ZN10FileSystem9cacheFileEv(s32);
#endif

s32 func_001DB83C(s32 arg0, char *path) {
    func_001D9EBC(arg0, func_001D9DE8(arg0, path));
#ifdef VERSION_SCPS_15096
    _ZN10FileSystem9cacheFileEv(arg0);
#else
    func_001DA1E8(arg0);
#endif
    return 1;
}
