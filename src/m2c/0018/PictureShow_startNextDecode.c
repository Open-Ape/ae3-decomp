#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
s32 Ipicture_startDecoding();
extern M2C_UNK D_0063F1B0;
extern s32 D_0063F1E0;
extern s32 D_0063F1E4;
extern s32 D_0063F1F0[];

/* Starts decoding the selected picture, advancing to the next of ten entries on success and wrapping at the end. */
void PictureShow_startNextDecode(void) {
    s32 *var_s0;
    s32 temp_t7;

    var_s0 = &D_0063F1E4;
    if (Ipicture_startDecoding((u8 *)&D_0063F1B0 + (D_0063F1E0 * 0x18), D_0063F1F0[D_0063F1E4]) == 0) {
        goto block_2;
    }
    temp_t7 = D_0063F1E4 + 1;
    D_0063F1E4 = (temp_t7 >= 0xA) ? 0 : temp_t7;
block_2:
    return;
}
