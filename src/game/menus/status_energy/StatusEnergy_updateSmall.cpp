/*
 * One frame of the small display, the layout "cs_biscuit": only the cookies. Called by StatusEnergy_update as long as the
 * player cannot transform.
 *
 * matching device: the folder has the option -fforce-addr, which keeps addresses in registers.
 */
#include "game/menus/status_energy_internal.h"

/* Brings the opacity to the wanted one, step by step. */
static ALWAYS_INLINE void fade(StatusEnergy *self)
{
    if (self->isFading) {
        f32 now = Layout_getPictureOpacity(self->smallLayout, 0);
        if ((s32)(self->targetOpacity * 100.0f) == (s32)(now * 100.0f)) {
            self->isFading = false;
        } else {
            if (self->targetOpacity <= now) {
                /* ends at 0, whatever was asked for */
                if (now <= self->targetOpacity + self->opacityStep)
                    now = 0.0f;
                else
                    now -= self->opacityStep;
            } else {
                if (self->targetOpacity - self->opacityStep <= now)
                    now = self->targetOpacity;
                else
                    now += self->opacityStep;
            }
            Layout_setOpacity(self->smallLayout, now, 0);
        }
    }
}

extern "C" void StatusEnergy_updateSmall(StatusEnergy *self)
{
    if (gameMode_isTutorial())
        return;

    StatusValues *values = statusValues_get();

    s32 i = 0;
    u32 energy = values->getEnergy();
    u8 full = energy / ENERGY_PER_COOKIE;
    u32 rest = energy % ENERGY_PER_COOKIE;
    /* how much of each cookie is there; the animation is half as fast as in the full display */
    for (; i < COOKIES; i++) {
        if (i < full) {
            if (self->cookieTime[i] <= 19.0f)
                Layout_setPictureTextureFrame(self->smallLayout, self->smallCookies[i], (s32)self->cookieTime[i]);
            else
                Layout_setPictureTextureFrame(self->smallLayout, self->smallCookies[i], COOKIE_FULL);
        } else if (i == full && rest) {
            if (rest < 6)
                Layout_setPictureTextureFrame(self->smallLayout, self->smallCookies[i], COOKIE_QUARTER);
            else if (rest < 11)
                Layout_setPictureTextureFrame(self->smallLayout, self->smallCookies[i], COOKIE_HALF);
            else if (rest < 16)
                Layout_setPictureTextureFrame(self->smallLayout, self->smallCookies[i], COOKIE_THREE_QUARTERS);
            else
                Layout_setPictureTextureFrame(self->smallLayout, self->smallCookies[i], COOKIE_THREE_QUARTERS);
        } else {
            Layout_setPictureTextureFrame(self->smallLayout, self->smallCookies[i], COOKIE_EMPTY);
        }
        if (self->cookieTime[i] >= 240.0f)
            self->cookieTime[i] = 5.0f;
        else
            self->cookieTime[i] += 0.5f;
    }

    fade(self);

    /* a cookie that changed flashes for 180 frames, reddish if it was lost, white if it was gained */
    for (i = 0; i < COOKIES; i++) {
        if (self->flash[i] == COOKIE_LOST) {
            s32 phase = self->flashFrames[i] % 10;
            if (phase >= 9)
                Layout_setPictureColor(self->smallLayout, self->smallCookies[i], 1, 2.0f, 1.6f, 1.6f);
            else if (phase >= 7)
                Layout_setPictureColor(self->smallLayout, self->smallCookies[i], 1, 1.0f, 0.6f, 0.6f);
            else
                Layout_setPictureColor(self->smallLayout, self->smallCookies[i], 1, 1.0f, 1.0f, 1.0f);
        } else if (self->flash[i] == COOKIE_GAINED) {
            s32 phase = self->flashFrames[i] % 10;
            if (phase >= 9)
                Layout_setPictureColor(self->smallLayout, self->smallCookies[i], 1, 2.0f, 2.0f, 2.0f);
            else if (phase >= 8)
                Layout_setPictureColor(self->smallLayout, self->smallCookies[i], 1, 1.4f, 1.8f, 1.8f);
            else
                Layout_setPictureColor(self->smallLayout, self->smallCookies[i], 1, 1.0f, 1.0f, 1.0f);
        }
        if (self->flash[i]) {
            if (self->flashFrames[i] >= 180) {
                self->flashFrames[i] = 0;
                self->flash[i] = COOKIE_STEADY;
            } else {
                self->flashFrames[i]++;
            }
        }
    }
}
