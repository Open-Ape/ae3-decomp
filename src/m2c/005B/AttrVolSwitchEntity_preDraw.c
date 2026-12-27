#include "common.h"
#include "m2c_macros.h"

s32 Model_setMatrix(void *, void *);
void EntityStateMachine_preDraw(void **);
void *EntityTransform_makeMatrix(void *);
s32 MessagePipe_takeText(s32, const char *);
extern const char D_007158F8[];

void AttrVolSwitchEntity_preDraw(void *self) {
    /* matching device: retain the current index in t6 for both offsets. */
    register s32 current asm("t6");
    s32 index;
    s32 previous;
    u8 swap;
    u8 *first;
    void *second;

    EntityStateMachine_preDraw(M2C_FIELD(self, void ***, 0x468));
    M2C_FIELD(self, u8 *, 0x5C) = M2C_FIELD(self, u8 *, 0x6C);
    s32 ok = MessagePipe_takeText((s32)(self + 0x478), D_007158F8);
    s32 step = 112;
    first = self + 0x300;
    second = self + 0x370;

    if (ok) {
        index = M2C_FIELD(self, s32 *, 0x644);
        if (index < (M2C_FIELD(self, s32 *, 0x640) - 1)) {
            M2C_FIELD(self, s32 *, 0x644) = (s32) (index + 1);
            M2C_FIELD(M2C_FIELD(self, void **, 0x46C), _Bool *, 8) = 1;
        }
    }
    if (!M2C_FIELD(self, s32 *, 0x640)) {
        swap = M2C_FIELD(self, u8 *, 0x5C);
        M2C_FIELD(self, void **, 0x3E0) = (void *) ((swap != 0) ? second : first);
        if (swap)
            second = first;
        M2C_FIELD(self, void **, 0x3E4) = second;
    } else {
        current = M2C_FIELD(self, s32 *, 0x644);
        /* matching device: read t6 before deriving the previous index. */
        __asm__("" : "+r"(current));
        previous = current - 1;
        M2C_FIELD(self, void **, 0x3E0) = (void *) (self + (current * step) + 0x480);
        M2C_FIELD(self, void **, 0x3E4) = (void *) (self + (((previous < 0) ? 0 : previous) * step) + 0x480);
    }
    Model_setMatrix(M2C_FIELD(self, void **, 0x230), EntityTransform_makeMatrix(self + 0x3F0));
}
