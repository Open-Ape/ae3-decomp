#include "common.h"
#include "m2c_macros.h"

void func_002B2964(s32 **, s32);
void func_00315BAC(void *);
void func_0034B84C(void *);
void **func_00352868(void *);
s32 func_0036F508(void *, s32, s32);
void func_00441F40(void *);
s32 **func_0052575C(s32);
extern s32 D_00698E48;
extern s128 D_007128C0;
extern s32 D_00712938[4];

/* Mode and choice are inferred from the conditional second draw and the saved index. */
s32 func_0034BA4C(void *self, s32 requested)
{
    s32 choices[4];
    s128 matrix[4];
    s32 choice;
    /* matching device: retain the selected mode in s4 and the manager in s5. */
    register s32 mode asm("s4");
    register void **manager asm("s5");
    void **item;
    void *previous, *object, *vt;

    mode = requested;
    if (!requested)
        mode = M2C_FIELD(self, s32 *, 0x70);
    if (mode == 1) {
        func_0034B84C(self);
    } else {
        previous = M2C_FIELD(self, void **, 0x80);
        if (previous) {
            func_00315BAC(previous);
            M2C_FIELD(self, void **, 0x80) = NULL;
            M2C_FIELD(previous, s8 *, 4) = 0;
        }
        manager = func_00352868(self);
        item = M2C_FIELD(*manager, void **(**)(void **, s128), 8)(manager, D_007128C0);
        M2C_FIELD(*item, void (**)(void **), 0x1C)(item);

        __builtin_memcpy(choices, D_00712938, sizeof(choices));
        choice = choices[func_0036F508(&D_00698E48, 0, 4)];
        if (mode == 0x12)
            choice = choices[func_0036F508(&D_00698E48, 2, 4)];
        M2C_FIELD(self, s32 *, 0x88) = choice;
        func_00441F40(matrix);
        M2C_FIELD(M2C_FIELD(self, void **, 0), void (**)(void *, s128 *), 0x10)(self, matrix);
        M2C_FIELD(*item, void (**)(void **, s32, s128 *), 0x20)(item, choice, matrix);

        vt = *item;
        M2C_FIELD(manager, s8 *, 0x50) = 1;
        object = M2C_FIELD(vt, void *(**)(void **), 0)(item);
        func_002B2964(func_0052575C(0), M2C_FIELD(object, s32 *, 0x3B8));
        M2C_FIELD(self, s32 *, 0x74) = 1;
        M2C_FIELD(self, s128 *, 0x10) = matrix[3];
    }
    return mode;
}
