#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103DD8(s32);                         /* extern */
M2C_UNK func_0010ACA8(void *);                      /* extern */
M2C_UNK func_00275BC4(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */

/* Offset of a field given by its place in the later class. The Japanese class starts with its body, which comes 0x10 bytes
   later in the others, and is 0x20 bytes smaller between 0x184 and 0x1C0. */
#ifdef VERSION_SCPS_15096
#define AT(offset) ((offset) >= 0x1C0 ? (offset) - 0x30 : (offset) - 0x10)
#else
#define AT(offset) (offset)
#endif

void func_004441A8(void *arg0) {
    M2C_UNK **temp_s0;
    M2C_UNK **temp_s0_2;

    func_00103DD8(arg0 + AT(0x10));
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, AT(0x210));
    if (temp_s0 != NULL) {
        func_00275BC4(temp_s0);
        func_0041A3B0(temp_s0);
    }
    temp_s0_2 = M2C_FIELD(arg0, M2C_UNK ***, AT(0x214));
    M2C_FIELD(arg0, M2C_UNK ***, AT(0x210)) = NULL;
    if (temp_s0_2 != NULL) {
        func_00275BC4(temp_s0_2);
        func_0041A3B0(temp_s0_2);
    }
    M2C_FIELD(arg0, M2C_UNK ***, AT(0x214)) = NULL;
    func_0010ACA8(arg0 + AT(0x2B0));
}
