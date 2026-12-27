#include "common.h"

extern s32 D_0069E628;

/* Returns the facet that classifies characters and converts them for the stream's locale. */
s32 std_use_facet_ctype_char(s32 ***arg0) {
    s32 *t = ((s32 **)(*arg0)[1])[0];
    s32 i = D_0069E628;

    t += i;
    return *t;
}
