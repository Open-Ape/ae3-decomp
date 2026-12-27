#include "common.h"
#include "m2c_macros.h"

s32 strcmp(s32, M2C_UNK *);
M2C_UNK PathSequenceReader_storeSequence(s32);
extern M2C_UNK D_007080D8;

/* Called by the XML parser at the end of each element; the end of a sequence stores it in the map. */
void PathSequenceReader_endElement(s32 arg0, s32 arg1) {
    if (strcmp(arg1, &D_007080D8) == 0) {
        PathSequenceReader_storeSequence(arg0);
    }
}
