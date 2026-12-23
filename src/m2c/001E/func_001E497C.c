#include "text_panel.h"

s32 func_001E4940(TextLabel *);

/* Has the text ended, by itself or by a button? */
s32 func_001E497C(TextLabel *self)
{
    s32 result = 0;
    if (self->panel->ended || func_001E4940(self))
        result = 1;
    return result;
}
