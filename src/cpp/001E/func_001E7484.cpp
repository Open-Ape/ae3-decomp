#include "text_panel.h"

extern "C" void func_001E7484(TextLabel *self, s32 on)
{
    SET_TEXT_FLAG(self->panel->instant, on);
}
