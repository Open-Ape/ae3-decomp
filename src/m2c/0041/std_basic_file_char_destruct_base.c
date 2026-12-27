#include "common.h"
#include "m2c_macros.h"

s32 std_basic_file_char_is_open();
M2C_UNK fflush(s32);
s32 *std_basic_file_char_close(s32 *arg0);
extern M2C_UNK (*D_0069E690)();
extern M2C_UNK (*D_0069E694)();

/* Writes out and closes the file of a wrapper if one is open; copy for derived classes. */
void std_basic_file_char_destruct_base(s32 *arg0) {
    if (std_basic_file_char_is_open(arg0) == 0) {
        return;
    }
    fflush(*arg0);
    std_basic_file_char_close(arg0);
}
