#include "common.h"

/* The two tests and the stores at 4, 0x38 and 0x3C suggest a state transition. */
typedef struct {
    s32 mode;
    s32 state;
    u8 pad08[0x28];
    s32 handle;
    u8 pad34[4];
    s32 result;
    u8 notified;
} State;

extern const u8 D_006354FB;
extern State *D_006477E8;
extern s32 D_006981D0;
s32 func_002029AC(void);
s32 func_00202DE8(f32, f32);
void func_00362CD4(s32);
s32 func_00363924(void);
s32 func_003695E4(s32);

void func_00203A74(void)
{
    if (D_006354FB || D_006477E8->state != 3)
        return;

    if (!D_006477E8->mode) {
        func_00362CD4(D_006477E8->handle);
        func_00202DE8(1.0f, 0.0f);
        State *current = D_006477E8;
        current->result = func_00363924();
        if (!current->notified && func_002029AC()) {
            func_003695E4(D_006981D0);
            current->notified = 1;
        }
    } else {
        func_00202DE8(1.0f, 0.33f);
    }

    if (func_002029AC()) {
        D_006477E8->state = 5;
        return;
    }
    D_006477E8->state = 4;
}
