#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK Ipicture_construct();

/* Prepares the two picture decoders of the stage preview; the travel station sets the remaining fields and their size
 * of 256 x 256 afterwards. */
void StagePreview_construct(s32 arg0) {
    s32 i;

    for (i = 1; i != -1; i--) {
        Ipicture_construct(arg0);
        arg0 += 0x18;
    }
}
