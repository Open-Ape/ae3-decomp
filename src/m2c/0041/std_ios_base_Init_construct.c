#include "common.h"
#include "m2c_macros.h"

M2C_UNK std_ios_base_Init_S_ios_create();
extern s32 D_0069E614;
extern u8 D_0069E618;

/* Creates cin, cout, cerr and clog for the first source file that uses them and counts further ones; called at program
 * start. */
void std_ios_base_Init_construct(void) {
    s32 v = D_0069E614;
    if (v == 0) {
        D_0069E618 = 1;
        std_ios_base_Init_S_ios_create(1);
        v = D_0069E614;
    }
    D_0069E614 = v + 1;
}
