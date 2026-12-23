#include "text_panel.h"

extern "C" void func_001E45B8(TextLabel *self, s32 on)
{
    SET_TEXT_FLAG(self->panel->canSkip, on);
}
