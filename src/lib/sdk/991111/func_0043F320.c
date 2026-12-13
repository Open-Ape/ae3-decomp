#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00435790(M2C_UNK, M2C_UNK *);          /* extern */
extern s32 D_006A1B70;
extern M2C_UNK _kTLBException;

s32 func_0043F320(s32 arg0) {
    D_006A1B70 = arg0;
    func_00435790(1, &_kTLBException);
    func_00435790(2, &_kTLBException);
    func_00435790(3, &_kTLBException);
    return arg0;
}
