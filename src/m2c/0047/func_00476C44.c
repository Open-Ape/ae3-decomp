#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001043E8(M2C_UNK **, M2C_UNK, M2C_UNK); /* extern */

#ifdef VERSION_SCPS_15096
/* Does nothing in the Japanese version. */
void func_00476C44(void *arg0) {
}
#else
void func_00476C44(void *arg0) {
    M2C_UNK **temp_t7;

    temp_t7 = M2C_FIELD(arg0, M2C_UNK ***, 0x5C);
    if (temp_t7 != NULL) {
        func_001043E8(temp_t7, 5, 1);
    }
}
#endif
