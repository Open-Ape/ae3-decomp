#include "common.h"
#include "m2c_macros.h"

M2C_UNK std_basic_ostream_char_put();

/* Writes a zero byte to an output stream; iop_loadModule puts it behind each argument of an IOP module. */
void std_ends_char(s32 arg0) {
    std_basic_ostream_char_put(arg0, 0);
}
