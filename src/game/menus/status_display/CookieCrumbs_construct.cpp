/*
 * The constructor of the crumbs of a cookie. The rest of the class is in status_display.cpp. It matches with the options of the
 * other files too, but there its constants do not lie as in the original as long as other functions are missing.
 */
#include "game/menus/status_display_internal.h"

static inline void construct(CookieCrumbs *self)
{
    LOAD_LAYOUT(self->layout, "ui_cs_biscuitcrush", FRONT_LAYER, SPRITE_DRAWN_ALWAYS);
    UiLayout *layout = self->layout;
    self->isRunning = false;
    self->length = layout->data->length - 1.0f;
}

void CookieCrumbs_construct_base(CookieCrumbs *self)
{
    construct(self);
}

void CookieCrumbs_construct(CookieCrumbs *self)
{
    construct(self);
}
