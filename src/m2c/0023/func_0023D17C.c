#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0023D5AC();       /* extern */
void func_0023BF84();           /* static */
void func_0023C034();           /* static */
void func_0023C0E4();           /* static */

void func_0023D17C(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (M2C_FIELD(arg0, u8 *, 0x59) == 0) {
        func_0023B680(arg0);
    }
    func_0023D5AC(arg0 + 0xC0, arg1, arg2, arg3);
    func_0023BDCC(arg0, M2C_FIELD(arg0, s32 *, 0xC4));
    func_0023BF84(arg0, M2C_FIELD(arg0, s32 *, 0xC4));
    func_0023C034(arg0, M2C_FIELD(arg0, s32 *, 0xC4));
    func_0023C0E4(arg0, M2C_FIELD(arg0, s32 *, 0xC4));
}
