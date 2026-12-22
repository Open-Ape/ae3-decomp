#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(void *);                      /* extern */
extern M2C_UNK D_006B6A38;

void func_003826AC(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B6A38;
    func_0041A3B0(M2C_FIELD(arg0, void **, 8));
    func_00381724(arg0);
    func_0041A3B0(arg0);
}
