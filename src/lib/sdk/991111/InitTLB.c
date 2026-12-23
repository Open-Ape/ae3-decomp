#include "common.h"

s32 GetMemorySize(void);
s32 InitTLB32MB(void);
s32 _InitTLB(void);

s32 InitTLB(void) {
    s32 r;
    if (GetMemorySize() == 0x2000000) {
        r = InitTLB32MB();
    } else {
        r = _InitTLB();
    }
    return r;
}
