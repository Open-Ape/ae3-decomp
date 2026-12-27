#include "common.h"

/*
Decompilation failure:
Failed to parse instruction at _chunk_444.s line 197: vsqi.xyzw $vf16, ($vi0++)
*/

void vu0_copyVector(s128 *arg0, s128 *arg1) {
    *arg0 = *arg1;
}
