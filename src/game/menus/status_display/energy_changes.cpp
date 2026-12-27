/*
 * Two functions of the display of the energy: a change of the energy, and the place of a cookie. In the original file they stand
 * around StatusEnergy_setFormEnergy, which is in status_display.cpp. They match only with the option -fforce-addr.
 */
#include "game/menus/status_display_internal.h"

/*
 * Sets the energy of the player (0 to 100) and makes the cookie flash that changes. When all of the energy comes back at once,
 * every cookie from the old value on flashes. A loss breaks a cookie (CookieCrumbs).
 */
void StatusEnergy_setEnergy(StatusEnergy *self, f32 energy)
{
    StatusValues *values = statusValues_get();
    s32 old = values->energy;
    f32 before = old;

    if (energy < before) {
        bool isWholeCookie = before - energy >= 20.0f;
        CookieCrumbs_start(CookieCrumbs_get(0), old / ENERGY_PER_COOKIE, isWholeCookie);
    }
    s32 now = (s32)energy;
    values->energy = now;
    if (energy < before) {
        s32 cookie = now / ENERGY_PER_COOKIE;
        self->flash[cookie] = COOKIE_LOST;
        self->flashFrames[cookie] = 0;
    } else if (before < energy) {
        if ((energy == 100.0f) & (old != 100)) {
            switch (old) {
            case 5: case 10: case 15:
                self->flashFrames[0] = 0;
                self->flash[0] = COOKIE_GAINED;
            case 20: case 25: case 30: case 35:
                self->flashFrames[1] = 0;
                self->flash[1] = COOKIE_GAINED;
            case 40: case 45: case 50: case 55:
                self->flashFrames[2] = 0;
                self->flash[2] = COOKIE_GAINED;
            case 60: case 65: case 70: case 75:
                self->flashFrames[3] = 0;
                self->flash[3] = COOKIE_GAINED;
            case 80: case 85: case 90: case 95:
                self->flashFrames[4] = 0;
                self->flash[4] = COOKIE_GAINED;
            }
        } else {
            s32 cookie = (now - 1) / ENERGY_PER_COOKIE;
            self->flash[cookie] = COOKIE_GAINED;
            self->flashFrames[cookie] = 0;
        }
    }
}

/* The middle of a cookie (0 to 4) on the screen, 0 to 1 in x and y. */
Place StatusEnergy_placeOfCookie(StatusEnergy *self, s32 cookie)
{
    if (statusValues_get()->canTransform)
        return Layout_getPicturePoint(self->layout, self->cookies[cookie], 4);
    else
        return Layout_getPicturePoint(self->smallLayout, self->smallCookies[cookie], 4);
}
