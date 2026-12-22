#include "common.h"

void func_001F071C(void *);                   /* static */

typedef struct {
    s8 m0;
#ifdef VERSION_SCPS_15096
    s32 m8 __attribute__((aligned(16)));
#else
    s32 m8 __attribute__((aligned(8)));
#endif
    s32 mC;
    s32 m10;
    s32 m14;
} S1F06E0;

void func_001F06E0(S1F06E0 *arg0) {
    arg0->m0 = 0;
    arg0->m8 = 0;
    arg0->mC = 0;
    arg0->m10 = 0x64;
    arg0->m14 = 0x64;
    func_001F071C(arg0);
}
