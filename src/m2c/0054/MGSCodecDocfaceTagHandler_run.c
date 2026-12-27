#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
s32 strstr(s32, M2C_UNK *);
extern M2C_UNK D_006FC518;

/* Runs when a text of a radio call reaches a tag; for "docface" it lets the face of the "doc" in the picture change. */
s32 MGSCodecDocfaceTagHandler_run(void *arg0, s32 arg1) {
    if (strstr(arg1, &D_006FC518) != 0) {
        M2C_FIELD(arg0, s8 *, 0x30) = 1;
    }
    return 1;
}
