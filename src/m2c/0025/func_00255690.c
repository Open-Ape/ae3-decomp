#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00254E68(M2C_UNK **, M2C_UNK *);       /* extern */
M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
extern M2C_UNK **D_00649440;
extern M2C_UNK D_006EB818;

void func_00255690(void) {
    M2C_UNK **temp_v0;

    temp_v0 = func_0041B800(0x40);
    func_00254E68(temp_v0, &D_006EB818);
    D_00649440 = temp_v0;
}
