#include "text_panel.h"

/* The Japanese version does not have this function. */
#ifndef VERSION_SCPS_15096
void func_001E59AC(TextLabel *, s32);

/* Adds a command for the plain color. */
void func_001E689C(TextLabel *self) {
    func_001E59AC(self, 0x80000000);
}
#endif
