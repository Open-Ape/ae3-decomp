/* The displays of the stage at the beginning and at the end of a visit to a shop. The rest of ShopDisplays is in shop_menu.cpp.
 * matching device: these two are compiled with -fno-cprop-registers. */
#include "game/menus/shop_menu_internal.h"

extern "C" {
/* The gadgets on the four buttons are not shown in a shop. */
void ShopDisplays_hideButtons(ShopDisplays *)
{
    GadgetButtons_fadeTo(gadgetButtons_instance, 0.0f, FADE_STEP);
}

/* The player leaves the shop: energy and gadgets come back. */
void ShopDisplays_restore(ShopDisplays *self)
{
    /* matching device: the registers of the three values. */
    register ShopDisplays *displays asm("t6") = self;
    displays->energyFrames = 0;
    register f32 opacity asm("$f20") = 1.0f;
    register f32 step asm("$f21") = FADE_STEP;
    StatusEnergy_fadeTo(D_006A3318, opacity, step);
    GadgetButtons_fadeTo(gadgetButtons_instance, opacity, step);
}
}
