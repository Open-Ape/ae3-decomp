#include "common.h"
#include "m2c_macros.h"

typedef struct {
    s32 x[3];
    s32 c;
    f32 d;
    s32 e;
} S;

void vector_assign_DrawListTexture(S *, S *);

/* Copies a range of texture groups over existing ones, from the first to the last. */
S *vector_copy_DrawListGroup(S *arg0, S *arg1, S *arg2) {
    s32 n;
    for (n = arg1 - arg0; n > 0; n--) {
        vector_assign_DrawListTexture(arg2, arg0);
        arg2->c = arg0->c;
        arg2->d = arg0->d;
        arg2->e = arg0->e;
        ++arg0;
        ++arg2;
    }
    return arg2;
}
