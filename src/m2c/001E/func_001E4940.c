#include "text_panel.h"

s32 func_0038AA78(void *, s32);
extern u8 D_00699D38[];

#ifdef VERSION_SCPS_15096
s32 func_JP_001E0920(void);
#endif

/* Has the button been pressed that ends the text? */
s32 func_001E4940(TextLabel *self) {
    s32 pressed = 0;

    if (self->panel->canSkip) {
#ifdef VERSION_SCPS_15096
        pressed = func_JP_001E0920();
#else
        pressed = func_0038AA78(D_00699D38, 0) == 9;
#endif
    }
    return pressed;
}
