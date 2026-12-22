#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00516C70(M2C_UNK *);                   /* extern */
extern M2C_UNK *D_006496F4;

void func_0026CC30(void) {
#ifdef VERSION_SCPS_15096
    func_00516C70(D_006496F4);
#else
    if (D_006496F4 != NULL) {
        func_00516C70(D_006496F4);
    }
#endif
}
