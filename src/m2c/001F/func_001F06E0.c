#include "gs_color.h"

void func_001F071C(void *);

typedef struct {
    s8 m0;
    Color color;
    s32 m8;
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
