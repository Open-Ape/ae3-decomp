#include "common.h"

extern u32 D_006A1E90;
extern u32 D_006A1E98[4];
extern s32 kFindAddress(u32 *start, u32 *end, u32 value);
extern s32 kCopy_systemCallTable(void);
s32 setup_systemCallTable(u32, u32);
u32 FindAddress(u32 start, u32 end, void *value);

void InitSystemCallTableAddress(void) {
    u32 a, b, ta, tb;

    setup_systemCallTable(D_006A1E98[0], D_006A1E98[1]);
    setup_systemCallTable(D_006A1E98[2], D_006A1E98[3]);
    a = FindAddress(0x80000000, 0x80080000, kFindAddress);
    b = FindAddress(0x80000000, 0x80080000, kCopy_systemCallTable);
    ta = a - 0x20C;
    tb = b - 0x168;
    while (ta != tb) {
        if (ta < tb) {
            a = FindAddress(a + 4, 0x80080000, kFindAddress);
            ta = a - 0x20C;
        } else {
            b = FindAddress(b + 4, 0x80080000, kCopy_systemCallTable);
            tb = b - 0x168;
        }
    }
    D_006A1E90 = ta;
}
