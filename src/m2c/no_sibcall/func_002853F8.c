/* matching device: -fno-optimize-sibling-calls preserves the retail instruction order. */
#include "common.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
} Head;

extern Head D_007726B8;
extern s32 D_007726BC;
extern s8 D_0072D4A8;
void func_0051EDF0(Head *);

void func_002853F8(void) {
    if (!D_0072D4A8) {
        /* matching device: form the first field address before its store. */
        *(&D_007726B8.a) = -1;
        D_007726B8.c = -1;
        D_007726BC = 0;
        D_0072D4A8 = 1;
    }
    func_0051EDF0(&D_007726B8);
}
