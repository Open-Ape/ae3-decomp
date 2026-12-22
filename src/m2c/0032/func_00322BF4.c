#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
M2C_UNK func_00322320();                            /* extern */
M2C_UNK func_003224E8();                            /* extern */
extern s32 D_006496FC;

void func_00322BF4(void) {
    func_00322320();
    if (D_006496FC & 0x200) {
        func_003224E8();
    }
}
