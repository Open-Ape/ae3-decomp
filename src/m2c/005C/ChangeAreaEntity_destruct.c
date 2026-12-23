#include "common.h"
#include "m2c_macros.h"

void func_0037D6B8();
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);
extern M2C_UNK ChangeAreaEntity_vtable;
extern M2C_UNK Entity_vtable;

void ChangeAreaEntity_destruct(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &ChangeAreaEntity_vtable;
    func_0037D6B8((u8 *)arg0 + 0x1e8);
    func_00381D38((u8 *)var_s0 + 0x1e4);
    *var_s0 = &Entity_vtable;
    return;
}
