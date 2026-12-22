#include "common.h"
#include "m2c_macros.h"

s32 func_00253680();                          /* extern */
M2C_UNK func_003AEEA8();                    /* extern */
M2C_UNK func_003AEF08();           /* extern */
void func_0023BF84();           /* static */
void func_0023C034();           /* static */
void func_0023C0E4();           /* static */

void func_0023B680(void *arg0) {
    s32 temp_s2;
    s32 temp_v0;

    temp_v0 = func_00253680(M2C_FIELD(arg0, void **, 0x13C));
    temp_s2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x13C), s32 *, 4);
    func_0023BF84(arg0, temp_v0);
    func_0023C034(arg0, temp_v0);
    func_0023C0E4(arg0, temp_v0);
    func_003AEEA8(temp_s2, M2C_FIELD(arg0, s32 *, 0x68));
    func_003AEF08(temp_s2, M2C_FIELD(arg0, void ***, 0x70), M2C_FIELD(arg0, s32 *, 0x68));
    M2C_FIELD(arg0, s8 *, 0x59) = 1;
}
