#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800();                   /* extern */
M2C_UNK func_004621BC();                      /* extern */
M2C_UNK func_004C8C2C(); /* extern */

void func_001E1D84(M2C_UNK ***arg0) {
    u8 sp[0x10];
    M2C_UNK **temp_v0;

#ifdef VERSION_SCPS_15096
    /* the container is a std::vector here, a std::deque in the later versions */
    temp_v0 = func_0041B800(0xC);
    func_004621BC(temp_v0, sp);
#else
    temp_v0 = func_0041B800(0x28);
    func_004C8C2C(temp_v0, sp, 0);
#endif
    *arg0 = temp_v0;
}
