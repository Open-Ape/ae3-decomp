/*
 * One frame of the full display, the layout "cs_main": cookies, gauge, stocks, icon and time. Called by StatusEnergy_update as
 * soon as the player can transform.
 *
 * The gauge has two sides. Without a form it shows the energy for the next one: 100 fill the gauge, each further 100 a stock.
 * In a form it is turned and shows the time that is left, together with a clock.
 *
 * matching device: the folder has the option -fforce-addr, which keeps addresses in registers.
 */
#include "game/menus/status_energy_internal.h"

/*
 * Moves one cookie: how much of it is there, the pulse that runs over all of them, and the flashing after a change. The first
 * `full` cookies are complete, the next one has the rest of the energy.
 */
static ALWAYS_INLINE void updateCookie(StatusEnergy *self, s32 i, u8 full, u32 rest)
{
    if (i < full) {
        if (self->cookieTime[i] <= 19.0f)
            Layout_setPictureTextureFrame(self->layout, self->cookies[i], (s32)self->cookieTime[i]);
        else
            Layout_setPictureTextureFrame(self->layout, self->cookies[i], COOKIE_FULL);
        if (self->showsPower)
            Layout_setPicturePriority(self->layout, self->cookies[i], 2);
        else
            Layout_setPicturePriority(self->layout, self->cookies[i], 5);
    } else if (i == full && rest) {
        if (rest < 6)
            Layout_setPictureTextureFrame(self->layout, self->cookies[i], COOKIE_QUARTER);
        else if (rest < 11)
            Layout_setPictureTextureFrame(self->layout, self->cookies[i], COOKIE_HALF);
        else if (rest < 16)
            Layout_setPictureTextureFrame(self->layout, self->cookies[i], COOKIE_THREE_QUARTERS);
        else
            Layout_setPictureTextureFrame(self->layout, self->cookies[i], COOKIE_THREE_QUARTERS);
        /* matching device: one more use of the rest gives it the retail register; it makes no code. */
        asm("" : : "r"(rest));
        if (self->showsPower)
            Layout_setPicturePriority(self->layout, self->cookies[i], 2);
        else
            Layout_setPicturePriority(self->layout, self->cookies[i], 5);
    } else {
        Layout_setPictureTextureFrame(self->layout, self->cookies[i], COOKIE_EMPTY);
        if (self->showsPower)
            Layout_setPicturePriority(self->layout, self->cookies[i], 3);
        else
            Layout_setPicturePriority(self->layout, self->cookies[i], 6);
    }
    if (self->cookieTime[i] >= 240.0f)
        self->cookieTime[i] = 6.0f;
    else
        self->cookieTime[i] += 1.0f;

    /* the pulse takes a quarter of the time, then the cookie rests */
    if (self->cookieScaleTime[i] >= self->lastFrame * 4.0f)
        self->cookieScaleTime[i] = 0.0f;
    else
        self->cookieScaleTime[i] += 1.0f;
    if (self->cookieScaleTime[i] >= self->lastFrame)
        Layout_setPictureScaleFrame(self->layout, self->cookies[i], self->lastFrame, 1.0f, 1.0f);
    else
        Layout_setPictureScaleFrame(self->layout, self->cookies[i], self->cookieScaleTime[i], 1.0f, 1.0f);

    if (self->flash[i] == COOKIE_LOST) {
        if (self->flashFrames[i] % 10 >= 9)
            Layout_setPictureColor(self->layout, self->cookies[i], 1, 2.0f, 1.6f, 1.6f);
        else if (self->flashFrames[i] % 10 >= 7)
            Layout_setPictureColor(self->layout, self->cookies[i], 1, 1.0f, 0.6f, 0.6f);
        else
            Layout_setPictureColor(self->layout, self->cookies[i], 1, 1.0f, 1.0f, 1.0f);
    } else if (self->flash[i] == COOKIE_GAINED) {
        if (self->flashFrames[i] % 10 >= 9)
            Layout_setPictureColor(self->layout, self->cookies[i], 1, 2.0f, 2.0f, 2.0f);
        else if (self->flashFrames[i] % 10 >= 8)
            Layout_setPictureColor(self->layout, self->cookies[i], 1, 1.4f, 1.8f, 1.8f);
        else
            Layout_setPictureColor(self->layout, self->cookies[i], 1, 1.0f, 1.0f, 1.0f);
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

/*
 * Sets the two levels of the gauge. The real one jumps; the slow one waits up to 16 frames and then goes a tenth of the way in
 * each frame. When a value falls, both fall at once.
 */
static ALWAYS_INLINE void updateLevels(StatusEnergy *self, StatusValues *values, PlayerStatus *player)
{
    if (player->items.costume == COSTUME_NONE) {
        self->formEnergy = values->formEnergy;
        if (self->formEnergy <= self->slowFormEnergy)
            self->slowFormEnergy = self->formEnergy;
        else if (self->formEnergy - self->slowFormEnergy <= 2.0f)
            self->slowFormEnergy = self->formEnergy;
        else if (self->slowDelay >= 16)
            self->slowFormEnergy += (self->formEnergy - self->slowFormEnergy) * 0.1f;
        else
            self->slowDelay++;

        self->stockPart = ((s32)self->slowFormEnergy % values->energyPerStock) * 0.01f;
        self->fullStocks = (s32)self->slowFormEnergy / (values->energyPerStock + 1);
        /* exactly 100, 200, ... is a full gauge, not an empty one with one more stock */
        if ((self->slowFormEnergy >= 100.0f) & (self->stockPart == 0.0f))
            self->stockPart = 1.0f;
        f32 part = ((s32)self->formEnergy % values->energyPerStock) * 0.01f;
        if (self->formEnergy >= 100.0f && part == 0.0f)
            part = 1.0f;
        Layout_setPictureFrame(self->layout, self->gaugeLevel, self->lastFrame * part);
        Layout_setPictureFrame(self->layout, self->gaugeSlowLevel, self->lastFrame * self->stockPart);
        self->slowTimeLeft = -1.0f;
    } else {
        self->fullStocks = values->formEnergy / (values->energyPerStock + 1);
        if (self->timeLeft < values->formTimeLeft) {
            self->slowDelay = 0;
            self->flashesOnce = true;
            self->flashTime = 0.0f;
        }
        self->timeLeft = values->formTimeLeft;
        if (self->slowTimeLeft == -1.0f)
            self->slowTimeLeft = self->timeLeft;
        if (self->timeLeft <= self->slowTimeLeft)
            self->slowTimeLeft = self->timeLeft;
        else if (self->timeLeft - self->slowTimeLeft <= 0.1f)
            self->slowTimeLeft = self->timeLeft;
        else if (self->slowDelay >= 16)
            self->slowTimeLeft += (self->timeLeft - self->slowTimeLeft) * 0.1f;
        else
            self->slowDelay++;
        f32 part = self->timeLeft / values->formTime;
        f32 slowPart = self->slowTimeLeft / values->formTime;
        Layout_setPictureFrame(self->layout, self->gaugeLevel, self->lastFrame * part);
        Layout_setPictureFrame(self->layout, self->gaugeSlowLevel, self->lastFrame * slowPart);
    }
}

/* The gauge flashes again and again while it is full, and once after a gain. */
static ALWAYS_INLINE void updateGaugeFlash(StatusEnergy *self, StatusValues *values, PlayerStatus *player)
{
    if (player->items.costume == COSTUME_NONE) {
        if (self->stockPart >= 1.0f) {
            if (self->lastFrame <= self->flashTime)
                self->flashTime = 0.0f;
            else
                self->flashTime += 1.0f;
            Layout_setPictureFrame(self->layout, self->gaugeFlash, self->flashTime);
        } else if (self->flashesOnce) {
            if (self->lastFrame <= self->flashTime) {
                self->flashTime = self->lastFrame;
                self->flashesOnce = false;
            } else {
                self->flashTime += 2.0f;
            }
            Layout_setPictureFrame(self->layout, self->gaugeFlash, self->flashTime);
        }
    } else {
        if (values->formTime <= values->formTimeLeft) {
            if (self->lastFrame <= self->flashTime)
                self->flashTime -= self->lastFrame;
            else
                self->flashTime += 2.0f;
            Layout_setPictureFrame(self->layout, self->gaugeFlash, self->flashTime);
        } else if (self->flashesOnce) {
            if (self->flashTime >= self->lastFrame * 0.5f) {
                self->flashTime = self->lastFrame;
                self->flashesOnce = false;
            } else {
                self->flashTime += 2.0f;
            }
            Layout_setPictureFrame(self->layout, self->gaugeFlash, self->flashTime);
        }
    }
}

/* The light of a stock: a full one grows to its size and jumps a little now and then, an empty one shrinks to nothing. */
static ALWAYS_INLINE void updateStock(StatusEnergy *self, StatusValues *values, s32 i)
{
    if (i < values->stocks) {
        if (i < self->fullStocks) {
            if (self->stockScale[i] > 1.0f)
                self->stockScale[i] -= self->stockScaleStep[i];
            else if (self->stockScale[i] < 1.0f)
                self->stockScale[i] += self->stockScaleStep[i];
            self->stockScaleStep[i] *= 0.92f;
        } else {
            if (self->stockScale[i] > 0.0f)
                self->stockScale[i] -= self->stockScaleStep[i];
            else if (self->stockScale[i] < 0.0f)
                self->stockScale[i] += self->stockScaleStep[i];
            self->stockScaleStep[i] *= 0.92f;
        }
    }
    /* the last full stock is new */
    if ((self->shownStocks < self->fullStocks) & (i == self->fullStocks - 1)) {
        self->stockTime[i] = 0.0f;
        self->stockScaleStep[i] = 0.86f;
        self->stockScale[i] = 0.0f;
    }
    if (self->stockTime[i] >= (values->stocks >> 1) * 60.0f) {
        self->stockTime[i] = 0.0f;
        self->stockScale[i] = 1.2f;
        self->stockScaleStep[i] = 0.13f;
    } else {
        self->stockTime[i] += 1.0f;
    }
}

/* The icon shows the present form, otherwise the one of the quick change; without both it goes away. */
static ALWAYS_INLINE void updateIcon(StatusEnergy *self, PlayerStatus *player)
{
    if (player->items.costume) {
        Layout_setPictureTextureFrame(self->layout, self->quickIcon, player->items.costume - 1);
        if (self->lastFrame <= self->iconTime)
            self->iconTime = 1.0f;
        else
            self->iconTime += 1.0f;
        if (self->iconScale >= 1.0f)
            self->iconScale = 1.0f;
        else
            self->iconScale += 0.08f;
    } else if ((u8)getValue(getGameValues(), NAME_statusEnergy_quick_costume_flag)) {
        Layout_setPictureTextureFrame(self->layout, self->quickIcon, getValue(getGameValues(), NAME_statusEnergy_quick_costume_type) - 1);
        if (self->lastFrame <= self->iconTime)
            self->iconTime = 1.0f;
        else
            self->iconTime += 1.0f;
        if (self->iconScale >= 1.0f)
            self->iconScale = 1.0f;
        else
            self->iconScale += 0.08f;
    } else {
        if (self->iconTime <= 0.0f)
            self->iconTime = 0.0f;
        else
            self->iconTime -= 1.0f;
        if (self->iconScale <= 0.0f)
            self->iconScale = 0.0f;
        else
            self->iconScale -= 0.08f;
    }
    self->unknown_E8 *= 0.86f;
    Layout_setPictureScaleFrame(self->layout, self->quickIcon, self->iconTime, self->iconScale, self->iconScale);
}

/* A sound of the clock, each time after so many frames, but not while the picture fades. */
static ALWAYS_INLINE void tick(s32 frames, const Name &sound)
{
    if (statusEnergy_soundFrames >= frames) {
        statusEnergy_soundFrames -= frames;
        if (!screenFade_isBusy())
            playSound(sound);
    } else {
        statusEnergy_soundFrames++;
    }
}

/* In a form: the time that is left as m:ss.hh, and the ticking, which gets faster below 6 and 3 seconds. */
static ALWAYS_INLINE void updateTime(StatusEnergy *self, StatusValues *values, PlayerStatus *player)
{
    if (player->items.costume) {
        /* matching device: <? (the smaller one) gives the instruction min.s. */
        f32 left = values->formTime <? values->formTimeLeft;
        s32 minutes, tens, ones, tenths, hundredths;
        if ((s32)(values->formTimeLeft * 100.0f) == 0) {
            minutes = tens = ones = hundredths = tenths = 0;
        } else {
            minutes = (s32)left / 60;
            s32 seconds = (s32)left % 60;
            hundredths = (s32)(left * 100.0f) % 10;
            tenths = (s32)(left * 10.0f) % 10;
            tens = seconds / 10;
            ones = seconds % 10;
            if (minutes >= 9)
                minutes = 9;
            if (tens >= 9)
                tens = 9;
            if (ones >= 9)
                ones = 9;
            if (tenths >= 9)
                tenths = 9;
            if (hundredths >= 9)
                hundredths = 9;
        }
        Layout_setPictureTextureFrame(self->layout, self->digits[0], minutes);
        Layout_setPictureTextureFrame(self->layout, self->digits[1], tens);
        Layout_setPictureTextureFrame(self->layout, self->digits[2], ones);
        Layout_setPictureTextureFrame(self->layout, self->digits[3], tenths);
        Layout_setPictureTextureFrame(self->layout, self->digits[4], hundredths);
        Layout_setPictureTextureFrame(self->layout, self->digitBases[0], minutes);
        Layout_setPictureTextureFrame(self->layout, self->digitBases[1], tens);
        Layout_setPictureTextureFrame(self->layout, self->digitBases[2], ones);
        Layout_setPictureTextureFrame(self->layout, self->digitBases[3], tenths);
        Layout_setPictureTextureFrame(self->layout, self->digitBases[4], hundredths);
        if (self->digitScale >= 0.76f)
            self->digitScale = 1.0f;
        else
            self->digitScale += 0.24f;

        u8 running = pauseMenu_isOpen() ^ 1;
        if (Layout_getPictureOpacity(self->layout, self->gaugeBase) > 0.1f && (u8)(running & 1) &&
            values->formTimeLeft < values->formTime && !(left <= 0.01f)) {
            if ((s32)left < 3)
                tick(14, NAME_statusEnergy_tickBelow3Seconds);
            else if ((s32)left < 6)
                tick(30, NAME_statusEnergy_tickBelow6Seconds);
            else
                tick(60, NAME_statusEnergy_tick);
        }
    } else {
        self->unknown_D4 = 0;
        statusEnergy_soundFrames = 0;
        if (self->digitScale <= 0.08f)
            self->digitScale = 0.0f;
        else
            self->digitScale -= 0.16f;
    }
    Layout_setPictureScale(self->layout, self->digits[0], 1.0f, self->digitScale);
    Layout_setPictureScale(self->layout, self->digits[1], 1.0f, self->digitScale);
    Layout_setPictureScale(self->layout, self->digits[2], 1.0f, self->digitScale);
    Layout_setPictureScale(self->layout, self->digits[3], 1.0f, self->digitScale);
    Layout_setPictureScale(self->layout, self->digits[4], 1.0f, self->digitScale);
    Layout_setPictureScale(self->layout, self->digitBases[0], 1.0f, self->digitScale);
    Layout_setPictureScale(self->layout, self->digitBases[1], 1.0f, self->digitScale);
    Layout_setPictureScale(self->layout, self->digitBases[2], 1.0f, self->digitScale);
    Layout_setPictureScale(self->layout, self->digitBases[3], 1.0f, self->digitScale);
    Layout_setPictureScale(self->layout, self->digitBases[4], 1.0f, self->digitScale);
}

/* Brings the opacity to the wanted one, step by step. */
static ALWAYS_INLINE void fade(StatusEnergy *self)
{
    if (self->isFading) {
        f32 now = Layout_getPictureOpacity(self->layout, self->gaugeBase);
        self->opacity = now;
        if ((s32)(self->targetOpacity * 100.0f) == (s32)(now * 100.0f)) {
            self->isFading = false;
        } else {
            if (self->targetOpacity <= now) {
                /* ends at 0, whatever was asked for */
                if (now <= self->targetOpacity + self->opacityStep)
                    self->opacity = 0.0f;
                else
                    self->opacity = now - self->opacityStep;
            } else {
                if (now >= self->targetOpacity - self->opacityStep)
                    self->opacity = self->targetOpacity;
                else
                    self->opacity = now + self->opacityStep;
            }
            Layout_setOpacity(self->layout, self->opacity, 1);
        }
    }
}

extern "C" void StatusEnergy_updateMain(StatusEnergy *self)
{
    if (gameMode_isTutorial() && !gameMode_isKnightTutorialStart())
        return;

    StatusValues *values = statusValues_get();
    PlayerStatus *player = &playerStatus;

    s32 i = 0;
    u32 energy = values->getEnergy();
    u8 full = energy / ENERGY_PER_COOKIE;
    u32 rest = energy % ENERGY_PER_COOKIE;
    for (; i < COOKIES; i++)
        updateCookie(self, i, full, rest);

    updateLevels(self, values, player);
    updateGaugeFlash(self, values, player);
    for (i = 0; i < FORM_STOCKS; i++)
        updateStock(self, values, i);
    self->shownStocks = self->fullStocks;
    updateIcon(self, player);
    updateTime(self, values, player);

    /* matching device: the rest stands here and not in functions of its own, which would share fewer registers. */
    /* the gauge turns to its other side when the player takes or loses a form; both levels and the cookies move with it */
    if (player->items.costume) {
        if (self->formChangeTime <= 0.0f)
            self->unknown_E8 = 0.56f;
        if (self->formChangeTime >= self->layout->data->length - 1.0f)
            self->formChangeTime = self->layout->data->length - 1.0f;
        else
            self->formChangeTime += 1.0f;
    } else {
        if (self->formChangeTime >= self->layout->data->length - 1.0f) {
            self->unknown_E8 = 0.56f;
            playSound(NAME_statusEnergy_formEnd);
        }
        if (self->formChangeTime <= 1.0f)
            self->formChangeTime = 0.0f;
        else
            self->formChangeTime -= 1.0f;
    }
    Layout_setPicturePlaceFrame(self->layout, self->gaugeBase, self->formChangeTime);
    Layout_setPicturePlaceFrame(self->layout, self->gaugePower, self->formChangeTime);
    Layout_setPicturePlaceFrame(self->layout, self->gaugeTimer, self->formChangeTime);
    f32 x = Layout_getPictureOffsetX(self->layout, self->gaugeBase);
    f32 y = Layout_getPictureOffsetY(self->layout, self->gaugeBase);
    Layout_setPictureOffset(self->layout, self->gaugeLevel, x, y);
    Layout_setPictureOffset(self->layout, self->gaugeSlowLevel, x, y);
    for (i = 0; i < COOKIES; i++)
        Layout_setPicturePlaceFrame(self->layout, self->cookies[i], self->formChangeTime);

    /* fade changes the opacity of all parts; these keep the one that their animations have just given them */
    f32 flashOpacity = Layout_getPictureOpacity(self->layout, self->gaugeFlash);
    f32 levelOpacity = Layout_getPictureOpacity(self->layout, self->gaugeLevel);
    fade(self);
    /* the time is as visible as it is high */
    Layout_setPictureOpacity(self->layout, self->digits[0], 0, self->opacity * self->digitScale);
    Layout_setPictureOpacity(self->layout, self->digits[1], 0, self->opacity * self->digitScale);
    Layout_setPictureOpacity(self->layout, self->digits[2], 0, self->opacity * self->digitScale);
    Layout_setPictureOpacity(self->layout, self->digits[3], 0, self->opacity * self->digitScale);
    Layout_setPictureOpacity(self->layout, self->digits[4], 0, self->opacity * self->digitScale);
    Layout_setPictureOpacity(self->layout, self->digitBases[0], 0, self->opacity * self->digitScale);
    Layout_setPictureOpacity(self->layout, self->digitBases[1], 0, self->opacity * self->digitScale);
    Layout_setPictureOpacity(self->layout, self->digitBases[2], 0, self->opacity * self->digitScale);
    Layout_setPictureOpacity(self->layout, self->digitBases[3], 0, self->opacity * self->digitScale);
    Layout_setPictureOpacity(self->layout, self->digitBases[4], 0, self->opacity * self->digitScale);
    Layout_setPictureOpacity(self->layout, self->colon, 0, self->opacity * self->digitScale);
    Layout_setPictureOpacity(self->layout, self->colonBase, 0, self->opacity * self->digitScale);
    Layout_setPictureOpacity(self->layout, self->pink, 0, self->opacity * self->digitScale);
    for (i = 0; i < FORM_STOCKS; i++)
        Layout_setPictureScale(self->layout, self->stockLights[i], self->stockScale[i], self->stockScale[i]);
    Layout_setPictureOpacity(self->layout, self->gaugeFlash, 1, self->opacity * flashOpacity);
    Layout_setPictureOpacity(self->layout, self->gaugeLevel, 1, self->opacity * levelOpacity);
    Layout_setPictureOpacity(self->layout, self->gaugeSlowLevel, 1, self->opacity * levelOpacity);
}
