#include "common.h"
#include "m2c_macros.h"

s32 func_001BFA8C();
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);
s32 func_002BB0D0();
M2C_UNK func_0036D610();

void func_001BF998(s32 *arg0) {
    s32 i;
    s32 count = func_002BB0D0();
    for (i = 0; i < count; i++) {
        s32 entry = func_001BFA8C(*arg0, i);
        func_0036D610((u8 *)arg0 + 0x10, entry, entry);
    }
}
