#include "common.h"
#include "m2c_macros.h"

M2C_UNK fileno(s32);
extern M2C_UNK (*D_0069E690)();
extern M2C_UNK (*D_0069E694)();

/* Returns the descriptor of the file behind a stream; no caller is known. */
void std_basic_file_char_fd(s32 *arg0) {
    fileno(*arg0);
}
