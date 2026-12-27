#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK XmlReader_construct_base();
extern M2C_UNK PathSequenceReader_vtable;

/* Prepares the reader of the monkey_pathseq file with empty lists of spans, effects and sounds. */
void PathSequenceReader_construct(void *arg0) {
    u8 scratch[48];
    void *var_s0;

    var_s0 = arg0;
    XmlReader_construct_base(arg0);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &PathSequenceReader_vtable;
    M2C_FIELD(var_s0, s32 *, 0x30) = 0;
    M2C_FIELD(var_s0, s32 *, 0x34) = 0;
    M2C_FIELD(var_s0, s32 *, 0x38) = 0;
    M2C_FIELD(var_s0, s32 *, 0x3C) = 0;
    M2C_FIELD(var_s0, s32 *, 0x40) = 0;
    M2C_FIELD(var_s0, s32 *, 0x44) = 0;
    M2C_FIELD(var_s0, s32 *, 0x48) = 0;
    M2C_FIELD(var_s0, s32 *, 0x4C) = 0;
    M2C_FIELD(var_s0, s32 *, 0x50) = 0;
    return;
}
