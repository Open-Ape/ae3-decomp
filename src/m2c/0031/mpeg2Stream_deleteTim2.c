#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
void *getTexDb(void);
void TexDb_removeAt(void *, s32, s32);
M2C_UNK MemoryManager_free();

/* Removes one of the pictures of a film from the texture database and frees it. */
void mpeg2Stream_deleteTim2(s32 arg0, s32 arg1) {
    s32 var_s0;
    s32 var_s1;

    var_s0 = arg1;
    var_s1 = arg0;
    TexDb_removeAt(getTexDb(), var_s0, 0);
    MemoryManager_free(var_s1);
    return;
}
