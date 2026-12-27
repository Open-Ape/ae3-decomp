#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern s128 D_00709180;

/* The name of the blocks in a stream that this handler takes. */
s128 Mpeg2VideoChunkHandler_key(void) {
    return D_00709180;
}
