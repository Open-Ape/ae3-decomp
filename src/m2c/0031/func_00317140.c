#include "common.h"

typedef struct { s32 f0; s32 f4; s32 f8; } T;
extern T D_00696CA0;
extern T D_00696CD0;
void func_0057BA00(T *);

s32 func_00317140(void) {
    func_0057BA00(&D_00696CA0);
    if (D_00696CA0.f8 != 0) {
#ifdef VERSION_SCPS_15096
        return 1;
#else
        return 2;
#endif
    }
    func_0057BA00(&D_00696CD0);
#ifdef VERSION_SCPS_15096
    return 0;
#else
    return D_00696CD0.f8 != 0;
#endif
}
