#include "common.h"
#include "m2c_macros.h"

s32 strcmp();
M2C_UNK PathSequenceReader_readSequence();
M2C_UNK PathSequenceReader_readSpan();
M2C_UNK PathSequenceReader_readEffectEvent();
M2C_UNK PathSequenceReader_readSoundEvent();
extern M2C_UNK D_007080D8;
extern M2C_UNK D_007080E8;
extern M2C_UNK D_007080F0;
extern M2C_UNK D_00708100;

/* Called by the XML parser at the start of each element; hands its attributes to the function that reads this kind of
 * element. */
void PathSequenceReader_startElement(s32 arg0, s32 arg1, s32 arg2) {
    if (strcmp(arg1, &D_007080D8) == 0) {
        PathSequenceReader_readSequence(arg0, arg2);
        return;
    }
    if (strcmp(arg1, &D_007080E8) == 0) {
        PathSequenceReader_readSpan(arg0, arg2);
        return;
    }
    if (strcmp(arg1, &D_007080F0) == 0) {
        PathSequenceReader_readEffectEvent(arg0, arg2);
        return;
    }
    if (strcmp(arg1, &D_00708100) == 0) {
        PathSequenceReader_readSoundEvent(arg0, arg2);
    }
}
