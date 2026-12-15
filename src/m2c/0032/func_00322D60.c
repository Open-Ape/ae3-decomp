#include "common.h"

typedef struct Pad {
    s32 f0;
    s32 f4;
} Pad;

extern s32 D_00697070;
/* matching device: volatile, as in the other readers of this pad block; it keeps the field offset in a separate addiu */
extern volatile Pad D_006496F8;
extern void func_0032242C(void);
extern void func_003225F8(void);
extern void func_00322BF4(void);
extern void func_003225BC(void);

void func_00322D60(void)
{
    s32 mode = D_00697070;

    if (mode == 0) {
        func_0032242C();
        if (D_006496F8.f4 & 0x200)
            func_003225F8();
    } else if (mode == 1) {
        func_00322BF4();
    } else if (mode == 2) {
        func_003225BC();
    }
}
