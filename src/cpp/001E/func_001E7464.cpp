#include "text_panel.h"

extern "C" void func_001E7464(TextLabel *self, s32 on)
{
    SET_TEXT_FLAG(self->panel->style.centred, on);
}
