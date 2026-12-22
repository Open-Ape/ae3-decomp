#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001DFC98();                            /* extern */
M2C_UNK func_001ED410();                            /* extern */
M2C_UNK func_001EE620();                            /* extern */
M2C_UNK func_001EF028();                            /* extern */

void func_001E92CC(void) {
    func_001EF028();
    func_001E12AC();
    func_001EE620();
#ifndef VERSION_SCPS_15096
    func_001ED410();
    func_001DFC98();
#endif
}
