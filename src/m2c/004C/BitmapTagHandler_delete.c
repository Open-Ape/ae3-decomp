#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EE420();
M2C_UNK func_0041A3B0(M2C_UNK **);
extern M2C_UNK BitmapTagHandler_vtable;

void BitmapTagHandler_delete(M2C_UNK **arg0) {
    *arg0 = &BitmapTagHandler_vtable;
    func_001EE420(arg0);
    func_0041A3B0(arg0);
}
