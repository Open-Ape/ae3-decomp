#include "common.h"
#include "m2c_macros.h"

M2C_UNK XmlReader_destruct_base();
M2C_UNK operator_delete();
M2C_UNK vector_destroyPointers_PathSequenceSpan();
M2C_UNK vector_destroyPointers_PathSequenceEffect();
M2C_UNK vector_destroyPointers_PathSequenceSound();
M2C_UNK vector_free_PathSequenceSpan();
M2C_UNK vector_free_PathSequenceEffect();
M2C_UNK vector_free_PathSequenceSound();
extern M2C_UNK PathSequenceReader_vtable;

/* Destroys the reader of the monkey_pathseq file and frees its memory. */
void PathSequenceReader_delete(M2C_UNK **arg0) {
    s32 temp_t6;
    s32 temp_t7;
    s32 temp_t7_2;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &PathSequenceReader_vtable;
    vector_destroyPointers_PathSequenceSound(M2C_FIELD(arg0, s32 *, 0x48), M2C_FIELD(arg0, s32 *, 0x4C), 0);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x48);
    vector_free_PathSequenceSound(temp_t7, ((s32) (M2C_FIELD(arg0, s32 *, 0x50) - temp_t7) >> 4) * 0xAAAAAAAB);
    vector_destroyPointers_PathSequenceEffect(M2C_FIELD(arg0, s32 *, 0x3C), M2C_FIELD(arg0, s32 *, 0x40), 0);
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x3C);
    vector_free_PathSequenceEffect(temp_t6, ((s32) (M2C_FIELD(arg0, s32 *, 0x44) - temp_t6) >> 4) * 0xCCCCCCCD);
    vector_destroyPointers_PathSequenceSpan(M2C_FIELD(arg0, s32 *, 0x30), M2C_FIELD(arg0, s32 *, 0x34), 0);
    temp_t7_2 = M2C_FIELD(arg0, s32 *, 0x30);
    vector_free_PathSequenceSpan(temp_t7_2, ((s32) (M2C_FIELD(arg0, s32 *, 0x38) - temp_t7_2) >> 4) * 0xAAAAAAAB);
    XmlReader_destruct_base(arg0);
    operator_delete(arg0);
}
