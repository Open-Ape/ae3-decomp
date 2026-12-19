/* Per-frame step of a small state machine: in state 0 poll the pad and pick the next action. */
#include "common.h"

extern s32 D_00647934;
extern s32 D_00647940;
extern u32 D_006496FC;
extern u8 D_0073B3C8[];

s32 func_0015C1E8(void);
s32 func_0015C180(s32 pad);
void func_00208F94(void);
void func_002090D4(void);
void func_00209154(s32 step);
void func_00322C28(void *arg);
void func_00322D60(void);

void func_00209644(void)
{
    if (D_00647934 == 0) {
        s32 next = 1;

        if (D_006496FC & 0x200) {
            switch (func_0015C180(func_0015C1E8())) {
            case 0:
                D_00647934 = next;
                func_00208F94();
                break;
            case 1:
                D_00647934 = 2;
                func_00322C28(D_0073B3C8);
                break;
            case 6:
                func_00209154(-D_00647940);
                break;
            case 7:
                func_00209154(D_00647940);
                break;
            }
        }
    } else if (D_00647934 == 1) {
        func_002090D4();
    } else if (D_00647934 == 2) {
        func_00322D60();
    }
}
