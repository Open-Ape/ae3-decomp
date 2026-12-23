#include "text_panel.h"

extern "C" void func_001E7490(TextLabel *self, s32 on)
{
    SET_TEXT_FLAG(self->panel->fadesIn, on);
}
