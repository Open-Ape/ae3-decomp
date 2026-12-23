#include "common.h"

s32 RCCarEntity_onHit(s32 arg0, s32 arg1) {
    if (arg1 == arg0) {
        return 0;
    }
    func_00338A04(arg0, 1);
    return 1;
}
