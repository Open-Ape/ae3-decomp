#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

typedef struct { s32 a, b, c, d; } D7EB4_s;

/* Puts title and lines of the menu to a frame of their animation; used with 0 after they have disappeared. */
void mgsTitleMenu_setLinesFrame(s32 arg0, D7EB4_s *arg1, s32 arg2) {
    s32 *var_a1;
    s32 i;
    s32 j;

    i = 0;
loop_1:
    ((D7EB4_s *)((u8 *)arg1 + (i << 4)))->c = arg2;
    i++;
    if (i < 2) {
        goto loop_1;
    }
    var_a1 = (s32 *)((u8 *)arg1 + 0x28);
    j = 4;
loop_3:
    *var_a1 = arg2;
    j--;
    var_a1 += 4;
    if (j >= 0) {
        goto loop_3;
    }
}
