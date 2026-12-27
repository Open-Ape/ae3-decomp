/*
 * The small displays on the screen during play: chips, monkeys, lives, shells, the radar, the robot and others. The header has a
 * list of them and says when they are made, updated and drawn. Each display is one section here: constructor and destructor,
 * what the rest of the game calls, update and draw. The first functions belong to the display of the energy.
 *
 * Parts of the original file that match only with one more option of the compiler are in the folder status_display: the counter
 * of the chips, the robot, three functions of the names of caught monkeys, two of the energy and one of the monkeys that are
 * left. The constructor of CookieCrumbs is there too.
 */
#include "game/menus/status_display_internal.h"

/* ---- The display of the energy (more of status_energy.cpp) ----------------------------------------------------------- */

/* The opacity of the display of the energy, 0 to 1. Every display here draws itself with it. */
f32 StatusEnergy_opacity(StatusEnergy *self)
{
    StatusValues *values = statusValues_get();
    if (values->canTransform)
        return Layout_getPictureOpacity(self->layout, 0);
    return Layout_getPictureOpacity(self->smallLayout, 0);
}

/*
 * Sets the energy for the forms, 100 for each stock, at most 100 more than the stocks of the player hold. Outside of a form a
 * gain of 9 or more makes the gauge flash once. With `atOnce` the gauge jumps to the new level.
 */
void StatusEnergy_setFormEnergy(StatusEnergy *self, u8 atOnce, f32 energy)
{
    StatusValues *values = statusValues_get();
    s32 now = (s32)energy;
    if (D_0064991C == 0 && now >= values->formEnergy + 9) {
        self->flashTime = 0;
        self->slowDelay = 0;
        self->flashesOnce = true;
    }
    s32 most = values->stocks * 100 + 100;
    /* matching device: read the stocks before the energy is stored. */
    asm volatile("" : : "r"(most) : "memory");
    values->formEnergy = now;
    if (most <= energy)
        values->formEnergy = most;
    if (atOnce)
        self->formEnergy = values->formEnergy;
}

/* Shows the icon of the quick change four times as large; update shrinks it again. The pause menu calls it when the player has
 * chosen another form for the quick change. */
void StatusEnergy_enlargeQuickIcon(StatusEnergy *self)
{
    self->iconScale = 4.0f;
    self->unknown_E8 = 0.56f;
}

/* ---- Monkeys that are left ------------------------------------------------------------------------------------------- */

static inline __attribute__((always_inline)) void construct(MonkeyCounter *self)
{
    LOAD_LAYOUT(self->layout, "info_rest_saru", COUNTER_LAYER, SPRITE_DRAWN);
    Layout_setTextureMode(self->layout, 5);
    Layout_visitPictures(self->layout);

    self->unknown_04 = true;
    self->pulse = 0;
    self->unknown_50 = 0;
    self->slide = 0;
    self->frames = 0;
    self->length = 60.0f;
    self->state = MonkeyCounter::SLIDES_IN;

    self->text = Layout_findPictureOrFirst(self->layout, "nokori");
    self->monkeys[0] = Layout_findPictureOrFirst(self->layout, "saru0");
    self->monkeys[1] = Layout_findPictureOrFirst(self->layout, "saru1");
    self->monkeys[2] = Layout_findPictureOrFirst(self->layout, "saru2");
    self->monkeys[3] = Layout_findPictureOrFirst(self->layout, "saru3");
    self->times = Layout_findPictureOrFirst(self->layout, "xxx");
    self->numbers[0] = Layout_findPictureOrFirst(self->layout, "num0");
    self->numbers[1] = Layout_findPictureOrFirst(self->layout, "num1");
    self->lastEffect = Layout_findPictureOrFirst(self->layout, "lastFx");
    self->specter = Layout_findPictureOrFirst(self->layout, "specter");
    Layout_setPlaceFrame(self->layout, self->length);
    self->restY = Layout_getPictureOffsetY(self->layout, 0);

    Layout_insetPictureTexture(self->layout, self->text, 0.0f, 1.0f, 0.0f, 0.0f);
    Layout_insetPictureTexture(self->layout, self->monkeys[0], 0.0f, 1.0f, 0.0f, 0.0f);
    Layout_insetPictureTexture(self->layout, self->monkeys[1], 0.0f, 1.0f, 0.0f, 0.0f);
    Layout_insetPictureTexture(self->layout, self->monkeys[2], 0.0f, 1.0f, 0.0f, 0.0f);
    Layout_insetPictureTexture(self->layout, self->monkeys[3], 0.0f, 1.0f, 0.0f, 0.0f);

    for (s32 i = 0; i < MonkeyCounter::PICTURES; ++i) {
        s32 *frames = self->monkeyFrames;
        frames[i] = 7 * i;
    }
    self->textScale = 0;
    self->monkeyScale = 0;
    self->jinglePlayed = false;
    self->isDone = false;
}

void MonkeyCounter_construct_base(MonkeyCounter *self)
{
    construct(self);
}

void MonkeyCounter_construct(MonkeyCounter *self)
{
    construct(self);
}

void MonkeyCounter_destruct_base(MonkeyCounter *self)
{
    freeLayout(self->layout);
}

void MonkeyCounter_destruct(MonkeyCounter *self)
{
    freeLayout(self->layout);
}

static inline void hide(MonkeyCounter *self, const s32 &part)
{
    Layout_clearPictureFlags(self->layout, part, SPRITE_DRAWN);
}

/*
 * Every frame: draws the counter for StatusValues::monkeysLeft, the monkeys that are left. 2 to 4 are that many pictures, from 5
 * on it is one picture with a number up to 99. The last one has the text "last" (picture 1 of `text`), which comes in from the
 * right while an effect comes from the left. In the stages "tomo..." and "space...", while they are the present step of the
 * story, there is only a picture of Specter.
 */
void MonkeyCounter_draw(MonkeyCounter *self)
{
    RETURN_WITHOUT_MONKEYS();
    StatusValues *values = statusValues_get();
    Name progress = savedName(getGameValues(), NAME("stage_progress"));
    s32 onlySpecter = (strcmp("tomo", (const char *)&progress) == 0) & (strncmp("tomo", (const char *)stage_getAreaName(), 4) == 0);
    if ((strcmp("space", (const char *)&progress) == 0) & (strncmp("space", (const char *)stage_getAreaName(), 5) == 0))
        onlySpecter = 1;

    if (onlySpecter) {
        Layout_setFlags(self->layout, SPRITE_DRAWN_NOW);
        Layout_setFrame(self->layout, self->slide);
        {
            f32 frame = self->slide + 90.0f;
            f32 last = self->layout->data->length - 1.0f;
            Layout_setPictureFrame(self->layout, self->specter, frame <? last);
        }
        hide(self, self->lastEffect);
        hide(self, self->monkeys[0]);
        hide(self, self->monkeys[1]);
        hide(self, self->monkeys[2]);
        hide(self, self->monkeys[3]);
        hide(self, self->numbers[1]);
        hide(self, self->times);
        hide(self, self->numbers[0]);
        Layout_setPictureFrame(self->layout, self->specter, (f32)self->monkeyFrames[0]);
        Layout_setPictureOffset(self->layout, self->specter, 0.0f, Layout_getPictureOffsetY(self->layout, self->text));
        Layout_setPictureTextureFrame(self->layout, self->text, 0.0f);
        Layout_setOpacity(self->layout, StatusEnergy_opacity(D_006A3318), 0);
        return;
    }

    f32 textOpacity = 1.0f;
    Layout_setFlags(self->layout, SPRITE_DRAWN_NOW);
    Layout_setFrame(self->layout, self->slide);
    hide(self, self->specter);
    if (values->monkeysLeft == 0) {
        Layout_clearFlags(self->layout, SPRITE_DRAWN);
    } else if (values->monkeysLeft == 1) {
        hide(self, self->times);
        hide(self, self->numbers[0]);
        hide(self, self->numbers[1]);
        hide(self, self->monkeys[0]);
        hide(self, self->monkeys[2]);
        hide(self, self->monkeys[3]);
        if (self->state == MonkeyCounter::SLIDES_IN) {
            hide(self, self->monkeys[1]);
            Layout_setPictureFrame(self->layout, self->lastEffect, 30.0f - self->textScale * 30.0f);
            Layout_setPictureBrightness(self->layout, self->lastEffect, self->textScale * 0.5f);
            Layout_setPictureOffset(self->layout, self->lastEffect, self->textScale * 0.4f + -0.4f, 0.0f);
            f32 y = -Layout_getPictureOffsetY(self->layout, self->text);
            textOpacity = self->textScale * 0.5f;
            Layout_setPictureOpacity(self->layout, self->text, 0, textOpacity);
            Layout_setPictureOffset(self->layout, self->text, 0.4f - self->textScale * 0.4f, y);
            Layout_setPictureTextureFrame(self->layout, self->text, 1.0f);
            Layout_insetPictureTexture(self->layout, self->text, 0.0f, 1.0f, 0.0f, 0.0f);
        } else {
            hide(self, self->lastEffect);
            f32 scale;
            if (self->monkeyScale >= 1.0f) {
                scale = (self->monkeyScale - 1.0f) * 0.6f + 1.0f;
                Layout_setPictureFrame(self->layout, self->monkeys[1], (f32)self->monkeyFrames[1]);
                Layout_setPictureScale(self->layout, self->monkeys[1], scale, scale);
                Layout_setPictureBrightness(self->layout, self->monkeys[1], self->monkeyScale);
                Layout_setPictureOffset(self->layout, self->monkeys[1], 0.0f, Layout_getPictureOffsetY(self->layout, self->text));
            } else {
                hide(self, self->monkeys[1]);
            }
            scale = (self->textScale - 1.0f) * 0.6f + 1.0f;
            Layout_setPictureScale(self->layout, self->text, scale, scale);
            Layout_setPictureBrightness(self->layout, self->text, self->textScale);
            Layout_setPictureTextureFrame(self->layout, self->text, 1.0f);
            Layout_insetPictureTexture(self->layout, self->text, 0.0f, 1.0f, 0.0f, 0.0f);
        }
    } else if (values->monkeysLeft >= 5) {
        Layout_setPictureFrame(self->layout, self->monkeys[0], (self->slide + 90.0f) <? (self->layout->data->length - 1.0f));
        hide(self, self->lastEffect);
        hide(self, self->monkeys[1]);
        hide(self, self->monkeys[2]);
        hide(self, self->monkeys[3]);
        if (values->monkeysLeft >= MAX_SHOWN) {
            self->tens = 9;
            self->ones = 9;
        } else {
            self->tens = values->monkeysLeft / 10u;
            self->ones = values->monkeysLeft % 10u;
        }
        Layout_setPictureFrame(self->layout, self->monkeys[0], (f32)self->monkeyFrames[0]);
        Layout_setPictureOffset(self->layout, self->monkeys[0], 0.0f, Layout_getPictureOffsetY(self->layout, self->text));
        Layout_setPictureTextureFrame(self->layout, self->numbers[0], (f32)self->tens);
        Layout_setPictureTextureFrame(self->layout, self->numbers[1], (f32)self->ones);
        Layout_setPictureTextureFrame(self->layout, self->text, 0.0f);
    } else {
        hide(self, self->lastEffect);
        hide(self, self->times);
        hide(self, self->numbers[0]);
        hide(self, self->numbers[1]);
        switch (values->monkeysLeft) {
        case 1:
            hide(self, self->monkeys[1]);
        case 2:
            hide(self, self->monkeys[2]);
        case 3:
            hide(self, self->monkeys[3]);
            break;
        }
        Layout_setPictureFrame(self->layout, self->monkeys[0], (f32)self->monkeyFrames[0]);
        Layout_setPictureFrame(self->layout, self->monkeys[1], (f32)self->monkeyFrames[1]);
        Layout_setPictureFrame(self->layout, self->monkeys[2], (f32)self->monkeyFrames[2]);
        Layout_setPictureFrame(self->layout, self->monkeys[3], (f32)self->monkeyFrames[3]);
        f32 y = Layout_getPictureOffsetY(self->layout, self->text);
        Layout_setPictureOffset(self->layout, self->monkeys[0], 0.0f, y);
        Layout_setPictureOffset(self->layout, self->monkeys[1], 0.0f, y);
        Layout_setPictureOffset(self->layout, self->monkeys[2], 0.0f, y);
        Layout_setPictureOffset(self->layout, self->monkeys[3], 0.0f, y);
        Layout_setPictureTextureFrame(self->layout, self->text, 0.0f);
    }
    Layout_setOpacity(self->layout, StatusEnergy_opacity(D_006A3318), 0);
    if (values->monkeysLeft == 1)
        Layout_setPictureOpacity(self->layout, self->text, 0, textOpacity * StatusEnergy_opacity(D_006A3318));
}

/* Sets how many monkeys are left and shows the counter again, as at the beginning of a stage. */
void MonkeyCounter_set(MonkeyCounter *self, s32 left)
{
    statusValues_get()->monkeysLeft = left;
    self->state = MonkeyCounter::SLIDES_IN;
    self->frames = 240.0f;
    self->unknown_04 = false;
    self->pulse = 0;
    self->textScale = 0.001f;
    for (s32 i = 0; i < MonkeyCounter::PICTURES; ++i) {
        s32 *frames = self->monkeyFrames;
        frames[i] = 7 * i;
    }
    self->jinglePlayed = false;
}

/* How far down the counter is at the moment. The gauge of the air stands below it and makes room. */
f32 MonkeyCounter_offsetY(MonkeyCounter *self)
{
    return Layout_getPictureOffsetY(self->layout, 0) - 0.11f;
}

/* ---- Lives ----------------------------------------------------------------------------------------------------------- */

static inline void construct(LifeCounter *self)
{
    LOAD_LAYOUT(self->layout, "info_rest_player", COUNTER_LAYER, SPRITE_DRAWN);
    Layout_setTextureMode(self->layout, 5);
    self->isLeaving = true;
    UiLayout *layout = self->layout;
    self->length = layout->data->length;
    self->slide = 0;
    self->frames = 0;
    self->numbers[0] = Layout_findPictureOrFirst(layout, "num0");
    self->numbers[1] = Layout_findPictureOrFirst(self->layout, "num1");
    f32 zero = 0;
    self->jumps[1] = zero;
    self->jumps[0] = zero;
}

void LifeCounter_construct_base(LifeCounter *self)
{
    construct(self);
}

void LifeCounter_construct(LifeCounter *self)
{
    construct(self);
}

void LifeCounter_destruct_base(LifeCounter *self)
{
    freeLayout(self->layout);
}

void LifeCounter_destruct(LifeCounter *self)
{
    freeLayout(self->layout);
}

/* Every frame: takes the digits from the status values and moves the counter into the picture and out again. */
void LifeCounter_update(LifeCounter *self)
{
    u8 digits[2];

    StatusValues *values = statusValues_get();
    u8 lives = values->lives;
    if (lives >= MAX_SHOWN) {
        digits[1] = 9;
        /* matching device: store the ones before the tens. */
        asm volatile("" ::: "memory");
        digits[0] = 9;
    } else {
        digits[0] = lives / 10u;
        digits[1] = values->lives % 10u;
    }
    u8 tens = digits[0];
    if ((u8)self->digits[0] != tens && self->jumps[0] <= 0.2f)
        self->jumps[0] = 1.0f;
    self->digits[0] = tens;
    u8 ones = digits[1];
    if ((u8)self->digits[1] != ones && self->jumps[1] <= 0.2f)
        self->jumps[1] = 1.0f;
    self->digits[1] = ones;

    if (self->frames <= 240.0f) {
        self->frames += 1.0f;
    } else {
        f32 slide;
        if (self->isLeaving) {
            slide = self->length - 1.0f;
            if (!(slide <= self->slide))
                slide = self->slide + 1.0f;
        } else {
            f32 before = self->slide;
            slide = 0.0f;
            if (before <= 0.0f) {
                self->frames = 0.0f;
                self->isLeaving = true;
            } else {
                slide = before - 1.0f;
            }
        }
        self->slide = slide;
    }

    for (s32 i = 0; i < 2; i++) {
        self->jumps[i] *= 0.64f;
        if (self->jumps[i] <= 0.0f)
            self->jumps[i] = 0.0f;
    }
}

/* Every frame: draws the number. One digit alone stands in the place of the first. */
void LifeCounter_draw(LifeCounter *self)
{
    Layout_setFlags(self->layout, SPRITE_DRAWN_NOW);
    Layout_setPlaceFrame(self->layout, self->slide);
    if (self->digits[0] == 0) {
        self->digits[0] = self->digits[1];
        Layout_clearPictureFlags(self->layout, self->numbers[1], SPRITE_DRAWN);
        Layout_setPictureOffset(self->layout, self->numbers[0], 0.0f, -(self->jumps[1] * 0.01f));
        Layout_setPictureScale(self->layout, self->numbers[0], 1.0f, self->jumps[1] * 0.1f + 1.0f);
    } else {
        Layout_setPictureOffset(self->layout, self->numbers[0], 0.0f, -(self->jumps[0] * 0.01f));
        Layout_setPictureScale(self->layout, self->numbers[0], 1.0f, self->jumps[0] * 0.1f + 1.0f);
        Layout_setPictureOffset(self->layout, self->numbers[1], 0.0f, -(self->jumps[1] * 0.01f));
        Layout_setPictureScale(self->layout, self->numbers[1], 1.0f, self->jumps[1] * 0.1f + 1.0f);
    }
    Layout_setPictureTextureFrame(self->layout, self->numbers[0], self->digits[0]);
    Layout_setPictureTextureFrame(self->layout, self->numbers[1], self->digits[1]);
    Layout_setOpacity(self->layout, StatusEnergy_opacity(D_006A3318), 0);
}

/* Changes the shown number and brings the counter into the picture. */
void LifeCounter_set(LifeCounter *self, s32 lives)
{
    StatusValues *values = statusValues_get();
    self->isLeaving = false;
    self->frames = 240.0f;
    values->lives = lives;
}

void LifeCounter_add(LifeCounter *self, s32 lives)
{
    StatusValues *values = statusValues_get();
    self->isLeaving = false;
    self->frames = 240.0f;
    values->lives += lives;
}

/* ---- Shells of the slingshot ----------------------------------------------------------------------------------------- */

static inline __attribute__((always_inline)) void construct(ShellDisplay *self)
{
    LOAD_LAYOUT(self->layout, "info_shell", COUNTER_LAYER, SPRITE_DRAWN_ALWAYS);
    Layout_visitPictures(self->layout);
    self->isLeaving = true;
    self->length = self->layout->data->length - 1.0f;
    self->slide = 0;
    self->frames = 0;
    self->bases[0] = Layout_findPictureOrFirst(self->layout, "base_00");
    self->bases[1] = Layout_findPictureOrFirst(self->layout, "base_02");
    self->bases[2] = Layout_findPictureOrFirst(self->layout, "base_01");
    self->endless[0] = Layout_findPictureOrFirst(self->layout, "mugen_01");
    self->endless[1] = Layout_findPictureOrFirst(self->layout, "mugen_03");
    self->endless[2] = Layout_findPictureOrFirst(self->layout, "mugen_02");
    self->numbers[0] = Layout_findPictureOrFirst(self->layout, "figure_02");
    self->numbers[1] = Layout_findPictureOrFirst(self->layout, "figure_03");
    s32 kind = D_00649990;
    self->lastKind = kind;
    f32 zero = 0.0f;
    self->brightness[2] = zero;
    self->brightness[1] = zero;
    self->brightness[0] = zero;
    self->flash = 0;
    self->isForced = false;
    self->forcedOn = false;
}

void ShellDisplay_construct_base(ShellDisplay *self)
{
    construct(self);
}

void ShellDisplay_construct(ShellDisplay *self)
{
    construct(self);
}

void ShellDisplay_destruct_base(ShellDisplay *self)
{
    freeLayout(self->layout);
}

void ShellDisplay_destruct(ShellDisplay *self)
{
    freeLayout(self->layout);
}

/* The limit arrives as a variable, which keeps it first in max.s. */
static inline f32 atLeast(f32 limit, f32 value) { return limit >? value; }

/* The chosen kind goes back from its flash to the ordinary brightness. */
static inline void calmDown(f32 &brightness)
{
    brightness *= 0.86f;
    if (brightness <= 1.0f)
        brightness = 1.0f;
}

static inline void darken(f32 &brightness)
{
    brightness -= 0.08f;
    if (brightness <= 0.2f)
        brightness = 0.2f;
}

static inline s32 costumeOf(const PlayerItems &items) { return items.costume; }
static inline s32 gadgetOn(const PlayerItems &items, s32 button) { return items.buttons[button]; }

/*
 * Every frame: the display is in the picture while the slingshot is in the hand, without a costume, the pause menu or the action
 * 41 of the player; or as ShellDisplay_force said for this frame. A change of the kind makes the new one flash.
 */
void ShellDisplay_update(ShellDisplay *self)
{
    PlayerStatus *state = &playerStatus;
    s32 blocked = 0;
    s32 forced = 0;
    Player *player = getPlayer();
    if (player) {
        PlayerAction *action = actionOf(player);
        blocked = action->kind() == 41;
    }
    if (self->isForced) {
        if (self->forcedOn)
            forced = 1;
        else
            blocked = 1;
    }
    if (!(pauseMenu_isOpen() | blocked) && !costumeOf(state->items) &&
        (gadgetOn(state->items, state->selected) == GADGET_SLINGSHOT || forced)) {
        self->isLeaving = false;
        self->frames = 240.0f;
    } else if (self->frames >= 240.0f) {
        self->isLeaving = true;
    } else {
        self->isLeaving = false;
        self->frames += 1.0f;
    }

    s32 last = self->lastKind;
    s32 kind = state->shell;
    if (last != kind) {
        self->flash = 1;
        if (kind == 0)
            self->brightness[0] = 2.0f;
        else if (kind == 1)
            self->brightness[1] = 2.0f;
        else if (kind == 2)
            self->brightness[2] = 2.0f;
    }
    self->lastKind = kind;

    f32 slide = self->slide;
    if (self->isLeaving)
        slide = slide >= self->length ? self->length : slide + 1.0f;
    else
        slide = slide <= 0.0f ? 0.0f : slide - 1.0f;
    self->slide = slide;

    /* matching device: store the slide before the next flag is read. */
    asm("" : : "m"(self->slide));
    s32 isForced = self->isForced;
    /* matching device: hide that it is only a byte, so that the second test masks it again. */
    asm("" : "+r"(isForced));
    if (isForced) {
        calmDown(self->brightness[0]);
        self->brightness[1] = atLeast(1.0f, self->brightness[1] * 0.86f);
        calmDown(self->brightness[2]);
    } else if (state->shell == 0) {
        calmDown(self->brightness[0]);
        darken(self->brightness[1]);
        darken(self->brightness[2]);
    } else if (state->shell == 1) {
        calmDown(self->brightness[1]);
        darken(self->brightness[0]);
        darken(self->brightness[2]);
    } else if (state->shell == 2) {
        calmDown(self->brightness[2]);
        darken(self->brightness[0]);
        self->brightness[1] = atLeast(0.2f, self->brightness[1] - 0.08f);
    }
    if (self->flash++ >= ShellDisplay::FLASH_LOOP)
        self->flash = 0;
    if ((u8)isForced)
        self->flash = 1;
    self->isForced = false;
}

static inline void drawChosen(ShellDisplay *self, int kind, f32 opacity)
{
    if (!self->flash)
        Layout_setPictureBrightness(self->layout, self->bases[kind], 2.0f * opacity);
    else
        Layout_setPictureBrightness(self->layout, self->bases[kind], self->brightness[kind] * opacity);
}

/* Every frame, once the player has the slingshot: draws the three kinds with their numbers. A kind that flashes also moves to
 * the left. */
void ShellDisplay_draw(ShellDisplay *self)
{
    PlayerStatus *state = &playerStatus;
    s32 shells[2];
    f32 x[3];

    if (state->items.gadgets[GADGET_SLINGSHOT] != 2)
        return;

    Layout_setFlags(self->layout, SPRITE_DRAWN_NOW);
    Layout_setPlaceFrame(self->layout, self->slide);
    shells[0] = state->shells[1];
    shells[1] = state->shells[2];
    Layout_clearPictureFlags(self->layout, shells[0] != NO_LIMIT ? self->endless[1] : self->numbers[0], SPRITE_DRAWN);
    Layout_clearPictureFlags(self->layout, shells[1] != NO_LIMIT ? self->endless[2] : self->numbers[1], SPRITE_DRAWN);
    Layout_setPictureTextureFrame(self->layout, self->numbers[0], shells[0]);
    Layout_setPictureTextureFrame(self->layout, self->numbers[1], shells[1]);

    f32 opacity = StatusEnergy_opacity(D_006A3318);
    Layout_setOpacity(self->layout, opacity, 0);
    Layout_setPictureOpacity(self->layout, self->bases[0], 0, self->brightness[0] * opacity);
    Layout_setPictureOpacity(self->layout, self->endless[0], 0, self->brightness[0] * opacity);
    Layout_setPictureOpacity(self->layout, self->bases[1], 0, self->brightness[1] * opacity);
    Layout_setPictureOpacity(self->layout, self->endless[1], 0, self->brightness[1] * opacity);
    Layout_setPictureOpacity(self->layout, self->numbers[0], 0, self->brightness[1] * opacity);
    Layout_setPictureOpacity(self->layout, self->bases[2], 0, self->brightness[2] * opacity);
    Layout_setPictureOpacity(self->layout, self->endless[2], 0, self->brightness[2] * opacity);
    Layout_setPictureOpacity(self->layout, self->numbers[1], 0, self->brightness[2] * opacity);

    if (state->shell == 0)
        drawChosen(self, 0, opacity);
    else if (state->shell == 1)
        drawChosen(self, 1, opacity);
    else if (state->shell == 2)
        drawChosen(self, 2, opacity);

    x[0] = self->brightness[0] - 1.0f;
    f32 zero = 0.0f;
    if (x[0] <= zero)
        x[0] = zero;
    /* matching device: store both values before they are scaled. */
    volatile f32 *stored = x;
    stored[1] = zero >? (self->brightness[1] - 1.0f);
    stored[2] = zero >? (self->brightness[2] - 1.0f);
    x[0] *= -0.02f;
    x[1] *= -0.02f;
    x[2] *= -0.02f;

    Layout_setPictureOffset(self->layout, self->bases[0], x[0], zero);
    Layout_setPictureOffset(self->layout, self->endless[0], x[0], zero);
    Layout_setPictureOffset(self->layout, self->bases[1], x[1], zero);
    Layout_setPictureOffset(self->layout, self->endless[1], x[1], zero);
    Layout_setPictureOffset(self->layout, self->numbers[0], x[1], zero);
    Layout_setPictureOffset(self->layout, self->bases[2], x[2], zero);
    Layout_setPictureOffset(self->layout, self->endless[2], x[2], zero);
    Layout_setPictureOffset(self->layout, self->numbers[1], x[2], zero);
}

/* Shows (1) or hides (0) the display at the next update, whatever the player holds. ShopDisplays_update calls it in every frame of
 * the shop: with 1 for a time after new shells, otherwise with 0. */
void ShellDisplay_force(ShellDisplay *self, s32 on)
{
    (u8 &)self->forcedOn = on;
    self->isForced = true;
}

/* ---- The sight of the slingshot -------------------------------------------------------------------------------------- */

static inline void construct(SlingSight *self)
{
    LOAD_LAYOUT(self->layout, "p_sight", COUNTER_LAYER, SPRITE_DRAWN_ALWAYS);
    Layout_setTextureMode(self->layout, 5);
    Layout_visitPictures(self->layout);
    self->length = self->layout->data->length - 1.0f;
    self->power = 0;
    self->parts[0] = Layout_findPictureOrFirst(self->layout, "aim00");
    self->parts[1] = Layout_findPictureOrFirst(self->layout, "aim01");
    self->parts[2] = Layout_findPictureOrFirst(self->layout, "aim02");
    self->parts[3] = Layout_findPictureOrFirst(self->layout, "aim03");
    self->blink = 0;
    self->wasSet = false;
    self->isShown = false;
    self->size = 1.0f;
}

void SlingSight_construct_base(SlingSight *self)
{
    construct(self);
}

void SlingSight_construct(SlingSight *self)
{
    construct(self);
}

void SlingSight_destruct_base(SlingSight *self)
{
    freeLayout(self->layout);
}

void SlingSight_destruct(SlingSight *self)
{
    freeLayout(self->layout);
}

/* Every frame: the sight stays only if the power was set since the last frame was drawn. */
void SlingSight_update(SlingSight *self)
{
    self->isShown = self->wasSet;
    self->size *= 1.13f;
    if (self->size >= 1.0f)
        self->size = 1.0f;
    if (++self->blink >= SlingSight::BLINK_LOOP)
        self->blink -= SlingSight::BLINK_LOOP;
}

/* Every frame while the slingshot is in the hand: draws the sight. From 0.8 of the power on it blinks: 5 frames in another
 * picture, 5 in the ordinary one. */
void SlingSight_draw(SlingSight *self)
{
    if (gadgetInHand(&playerStatus) == GADGET_SLINGSHOT && self->isShown) {
        f32 scale = 0.3f;
        Layout_setFlags(self->layout, SPRITE_DRAWN_NOW);
        Layout_setFrame(self->layout, self->power * self->length);
        f32 size = self->size * scale;
        Layout_setScaleFrame(self->layout, self->power * self->length, size, size);
        Layout_setPictureScaleFrame(self->layout, self->parts[0], self->power * self->length, scale, scale);
        Layout_setPictureScaleFrame(self->layout, self->parts[1], self->power * self->length, scale, scale);
        Layout_setPictureScaleFrame(self->layout, self->parts[2], self->power * self->length, scale, scale);
        Layout_setPictureScaleFrame(self->layout, self->parts[3], self->power * self->length, scale, scale);
        f32 picture;
        if ((self->power >= 0.8f) & (self->blink < 5)) {
            picture = 1.0f;
            /* matching device: keeps the two values apart, so that the compiler does not load one of them in advance. */
            asm volatile("" ::: "memory");
        } else {
            picture = 0.0f;
        }
        Layout_setPictureTextureFrame(self->layout, self->parts[0], picture);
        Layout_setPictureTextureFrame(self->layout, self->parts[1], picture);
        Layout_setPictureTextureFrame(self->layout, self->parts[2], picture);
        Layout_setPictureTextureFrame(self->layout, self->parts[3], picture);
    }
    self->wasSet = false;
}

/* Every frame while the slingshot is drawn: `power` is how far, 0 to 1. Everything below 0.2 counts as 0 and above 0.8 as 1. The
 * sight follows it quickly, on the way back even more quickly. */
void SlingSight_setPower(SlingSight *self, f32 power, f32)
{
    if (power >= 0.8f)
        power = 1.0f;
    else if (power <= 0.2f)
        power = 0.0f;
    else {
        power -= 0.2f;
        power *= 1.666f;
    }
    f32 shown = self->power;
    if (shown < power)
        self->power = shown + (power - shown) * 0.5f;
    else if (power < shown)
        self->power = shown - (shown - power) * 0.8f;
    self->wasSet = true;
}

/* A shell was shot: the sight jumps to a small size and grows back. The caller hands over the kind of shell, which is not used. */
void SlingSight_onShot(SlingSight *self, s32)
{
    self->size = 0.6f;
    self->power = 1.0f;
    self->wasSet = true;
}

/* Hides the sight at once. With 1 it does nothing: the next power shows it again. */
void SlingSight_setShown(SlingSight *self, s32 on)
{
    if (!(on & 0xFF)) {
        self->wasSet = false;
        self->isShown = false;
        self->power = 0;
        self->size = 1.0f;
    }
}

/* ---- What the radar points to ---------------------------------------------------------------------------------------- */

static inline __attribute__((always_inline)) void construct(RadarDisplay *self)
{
    LOAD_LAYOUT(self->layout, "saru_rader", COUNTER_LAYER, SPRITE_DRAWN);
    Layout_setTextureMode(self->layout, 5);
    self->face = Layout_findPictureOrFirst(self->layout, "r_saru");
    self->help[0] = Layout_findPictureOrFirst(self->layout, "but_l1");
    self->help[1] = Layout_findPictureOrFirst(self->layout, "but_l2");
    self->help[2] = Layout_findPictureOrFirst(self->layout, "help_mes");
    self->help[3] = Layout_findPictureOrFirst(self->layout, "help_base");
    Layout_setPictureGrowPoint(self->layout, self->help[0], 0.0f, 1.0f);
    Layout_setPictureGrowPoint(self->layout, self->help[2], 0.0f, 1.0f);
    Layout_setPictureGrowPoint(self->layout, self->help[3], 0.0f, 1.0f);
    Layout_setPictureTexture(self->layout, self->face, "ui_face", COUNTER_LAYER);
    Layout_insetPictureTexture(self->layout, self->face, 0.0f, 1.0f, 0.0f, 0.0f);

    LOAD_LAYOUT(self->banana, "info_banana", COUNTER_LAYER, SPRITE_DRAWN);
    Layout_setTextureMode(self->banana, 5);
    self->bananaLength = self->banana->data->length - 1.0f;
    self->bananaTime = 0;
    self->opacity = 0;
    self->level = 0;
    self->wave = 0;
    self->target = RADAR_OFF;
    self->drawnTarget = RADAR_OFF;
    self->isBeat = false;
}

void RadarDisplay_construct_base(RadarDisplay *self)
{
    construct(self);
}

void RadarDisplay_construct(RadarDisplay *self)
{
    construct(self);
}

void RadarDisplay_destruct_base(RadarDisplay *self)
{
    freeLayout(self->banana);
    freeLayout(self->layout);
}

void RadarDisplay_destruct(RadarDisplay *self)
{
    freeLayout(self->banana);
    freeLayout(self->layout);
}

/* The radar found something (RadarTarget), or 0 to close the display. The radar calls it in every frame while its signal is
 * strong enough; the opacity is 0.3 to 1 with the strength. */
void RadarDisplay_set(RadarDisplay *self, s32 target, f32 opacity, f32)
{
    if (self->level <= 0.0f) {
        self->wave = 0.0f;
        self->level = 0.12f;
    }
    self->target = target;
    self->opacity = opacity;
}

/* Every frame: opens and closes the display and starts a new wave of the pulse every 9 frames. */
void RadarDisplay_update(RadarDisplay *self)
{
    u32 target = self->target;
    switch (target) {
    case RADAR_NOTHING:
    case RADAR_BANANA:
        break;
    case RADAR_OFF:
        self->level *= 0.64f;
        if (self->level <= 0.01f)
            self->level = 0.0f;
        break;
    case RADAR_MONKEY:
    case RADAR_MECHA_3:
    case RADAR_MECHA_4:
        self->level *= 1.86f;
        if (1.0f <= self->level)
            self->level = 1.0f;
        break;
    }
    self->wave -= 0.36f;
    if (self->wave <= 0.0f) {
        self->isBeat = true;
        self->wave += 3.14f;
    }
    self->drawnTarget = target;
}

/* The help slides in from the left with the level and grows. */
static inline void placeHelp(RadarDisplay *self)
{
    Layout_setPictureOffset(self->layout, self->help[0], -0.24f + self->level * 0.24f, 0.0f);
    Layout_setPictureOffset(self->layout, self->help[1], -0.24f + self->level * 0.24f, 0.0f);
    Layout_setPictureOffset(self->layout, self->help[2], -0.24f + self->level * 0.24f, 0.0f);
    Layout_setPictureOffset(self->layout, self->help[3], -0.24f + self->level * 0.24f, 0.0f);
}

/* The open display with the face that pulses. In each case of the switch, since retail has it three times for the compiler to join. */
static inline __attribute__((always_inline)) void drawTarget(RadarDisplay *self)
{
    f32 pulse = sinf(self->wave) * 0.2f;
    Layout_setFlags(self->layout, SPRITE_DRAWN);
    Layout_setOpacity(self->layout, self->opacity, 0);
    Layout_setPictureScale(self->layout, self->face, pulse + 1.2f, pulse + 1.2f);
    Layout_setPictureOffset(self->layout, self->face, 0.0f, -0.05f);
    if (self->isBeat) {
        Layout_setPictureColor(self->layout, self->face, 1, 2.0f, 2.0f, 2.0f);
        Layout_setPictureOpacity(self->layout, self->face, 0, self->opacity + 0.2f);
    } else {
        Layout_setPictureColor(self->layout, self->face, 1, 1.0f, 1.0f, 1.0f);
        Layout_setPictureOpacity(self->layout, self->face, 0, self->opacity);
    }
    Layout_setPictureOpacity(self->layout, self->help[0], 0, self->opacity * 0.3f);
    placeHelp(self);
    Layout_setPictureScale(self->layout, self->help[0], self->level * 0.2f + 0.8f, self->level * 0.8f + 0.2f);
    Layout_setPictureScale(self->layout, self->help[1], self->level * 0.2f + 0.8f + pulse, self->level * 0.8f + 0.2f + pulse);
    Layout_setPictureScale(self->layout, self->help[2], self->level * 0.2f + 0.8f, self->level * 0.8f + 0.2f);
    Layout_setPictureScale(self->layout, self->help[3], self->level * 0.2f + 0.8f, self->level * 0.8f + 0.2f);
}

/* Every frame: draws the display for its target. While it closes, the face gets wide and flat. L1 is dark in the help and L2
 * pulses: L2 is the button to press. */
void RadarDisplay_draw(RadarDisplay *self)
{
    switch (self->drawnTarget) {
    case RADAR_OFF:
        if (self->level > 0.0f) {
            Layout_setFlags(self->layout, SPRITE_DRAWN);
            Layout_setOpacity(self->layout, self->opacity, 0);
            Layout_setPictureScale(self->layout, self->face, 14.0f - self->level * 14.0f + 1.2f, self->level * 0.2f * 2.0f);
            Layout_setPictureOffset(self->layout, self->face, 0.0f, -0.05f);
            Layout_setPictureBrightness(self->layout, self->face, self->opacity);
            Layout_setPictureOpacity(self->layout, self->help[0], 0, self->opacity * 0.3f);
            placeHelp(self);
            Layout_setPictureScale(self->layout, self->help[0], self->level * 0.2f + 0.8f, self->level * 0.8f + 0.2f);
            Layout_setPictureScale(self->layout, self->help[1], self->level * 0.2f + 0.8f, self->level * 0.8f + 0.2f);
            Layout_setPictureScale(self->layout, self->help[2], self->level * 0.2f + 0.8f, self->level * 0.8f + 0.2f);
            Layout_setPictureScale(self->layout, self->help[3], self->level * 0.2f + 0.8f, self->level * 0.8f + 0.2f);
        }
        break;
    case RADAR_MONKEY:
        Layout_setPictureTexture(self->layout, self->face, "ui_face", COUNTER_LAYER);
        Layout_insetPictureTexture(self->layout, self->face, 0.0f, 1.0f, 0.0f, 0.0f);
        drawTarget(self);
        break;
    case RADAR_MECHA_3: {
        f32 zero = 0.0f;
        Layout_setPictureTexture(self->layout, self->face, "ui_b_mecha", COUNTER_LAYER);
        UiSprite *sprite = Layout_getSprite(self->layout, self->face);
        sprite->u0 = 0.5f;
        sprite->v0 = zero;
        sprite->u1 = 1.0f;
        sprite->v1 = 0.19999999f;
        drawTarget(self);
        break;
    }
    case RADAR_MECHA_4: {
        f32 zero = 0.0f;
        Layout_setPictureTexture(self->layout, self->face, "ui_b_mecha", COUNTER_LAYER);
        UiSprite *sprite = Layout_getSprite(self->layout, self->face);
        sprite->u0 = zero;
        sprite->v0 = zero;
        sprite->u1 = 0.5f;
        sprite->v1 = 0.19999999f;
        drawTarget(self);
        break;
    }
    case RADAR_BANANA:
        Layout_setFlags(self->banana, SPRITE_DRAWN);
        Layout_setOpacity(self->banana, self->opacity, 0);
        break;
    }
    self->target = RADAR_OFF;
    self->isBeat = false;
}

/* ---- Air ------------------------------------------------------------------------------------------------------------- */

static inline void construct(SwimGauge *self)
{
    LOAD_LAYOUT(self->layout, "ui_swimgauge", COUNTER_LAYER, SPRITE_DRAWN_ALWAYS);
    Layout_setTextureMode(self->layout, 5);
    self->face = Layout_findPictureOrFirst(self->layout, "s_face");
    self->mask = Layout_findPictureOrFirst(self->layout, "s_mask");
    self->length = self->layout->data->length - 1.0f;
    self->isShown = false;
    self->level = 0;
    self->y = 0;
    self->faceTime = 0;
    self->sinceWarning = 0;
    self->pulses = 0;
}

void SwimGauge_construct_base(SwimGauge *self)
{
    construct(self);
}

void SwimGauge_construct(SwimGauge *self)
{
    construct(self);
}

void SwimGauge_destruct_base(SwimGauge *self)
{
    freeLayout(self->layout);
}

void SwimGauge_destruct(SwimGauge *self)
{
    freeLayout(self->layout);
}

/* Shows the gauge for this frame. `air` is what is left, 0 to 1. */
void SwimGauge_show(SwimGauge *self, f32 air)
{
    self->isShown = true;
    self->used = 1.0f - air;
}

/*
 * Every frame: slides the gauge in from the side while it is asked for. When half of the air is used it warns once in a second
 * with a sound and a vibration, from three quarters on twice in a second; not during the action 15 of the player.
 */
void SwimGauge_update(SwimGauge *self)
{
    bool isQuiet = false;
    Player *player = getPlayer();
    if (player)
        isQuiet = actionOf(player)->kind() == 15;
    if (self->isShown) {
        if (isQuiet) {
            self->pulses = 0;
        } else if (self->used >= 0.75f) {
            if (self->sinceWarning >= (s32)game_pictureRate / 2) {
                self->sinceWarning = 0;
                if (!preference_hide_cockpit) {
                    playSound(NAME("Mech_Air_Warning"));
                    self->pulses = 1;
                }
            }
        } else if (self->used >= 0.5f) {
            if (self->sinceWarning >= (s32)game_pictureRate) {
                self->sinceWarning = 0;
                if (!preference_hide_cockpit) {
                    playSound(NAME("Mech_Air_Warning"));
                    self->pulses = 1;
                }
            }
        }
        if (self->pulses > 0) {
            FilmEffect_drawColor(filmEffect_getInstance(0), 1, 0.46875f, 0.234375f, 0.125f, 0.5f);
            self->pulses--;
        }
        self->sinceWarning++;
        if (self->level >= 1.0f - 0.08f)
            self->level = 1.0f;
        else
            self->level += 0.08f;
    } else {
        self->pulses = 0;
        if (self->level <= 0.08f)
            self->level = 0.0f;
        else
            self->level -= 0.08f;
    }
    if (self->faceTime >= self->length - 1.0f)
        self->faceTime = 0.0f;
    else
        self->faceTime += 1.0f;
}

/* Every frame: draws it. The used part of the air is the frame of the animation; only the face moves with the time. */
void SwimGauge_draw(SwimGauge *self)
{
    if (self->layout != 0) {
        Layout_setFlags(self->layout, SPRITE_DRAWN);
        Layout_setPlaceFrame(self->layout, self->length * self->used);
        Layout_setTextureFrame(self->layout, self->length * self->used);
        Layout_setScaleFrame(self->layout, self->length * self->used, 1.0f, 1.0f);
        Layout_setPictureTextureFrame(self->layout, self->face, (f32)(s32)(self->length * self->used));
        Layout_insetPictureTexture(self->layout, self->face, 0.0f, 1.0f, 0.0f, 0.0f);
        Layout_setPictureScaleFrame(self->layout, self->face, self->faceTime, 1.0f, 1.0f);
        Layout_setOffset(self->layout, (1.0f - self->level) * 0.38f, self->y);
        Layout_setOpacity(self->layout, StatusEnergy_opacity(D_006A3318), 0);
        self->isShown = false;
    }
}

/* ---- The screen of the radar ----------------------------------------------------------------------------------------- */

static inline void construct(RadarPicture *self)
{
    LOAD_LAYOUT(self->layout, "sc_subcam", FRONT_LAYER, SPRITE_DRAWN_ALWAYS);
    UiLayout *layout = self->layout;
    self->length = layout->data->length - 1.0f;
    self->noise = Layout_findPictureOrFirst(layout, "s_noise");
    self->monkey = Layout_findPictureOrFirst(self->layout, "s_saru");
    self->live = Layout_findPictureOrFirst(self->layout, "s_live");
    self->screen = Layout_findPictureOrFirst(self->layout, "s_screen");
    self->lastMode = -1;
}

void RadarPicture_construct_base(RadarPicture *self)
{
    construct(self);
}

void RadarPicture_construct(RadarPicture *self)
{
    construct(self);
}

void RadarPicture_destruct_base(RadarPicture *self)
{
    freeLayout(self->layout);
}

void RadarPicture_destruct(RadarPicture *self)
{
    freeLayout(self->layout);
}

/* Puts the screen outside of the picture. Called when a stage begins. */
void RadarPicture_reset(RadarPicture *self)
{
    self->slide = 0;
    self->isShown = false;
}

/* What is on the screen (RadarPictureMode). The radar calls it in every frame while it is in the hand. */
void RadarPicture_setMode(RadarPicture *self, s32 mode, f32)
{
    self->mode = mode;
}

/*
 * Every frame: the screen slides in while the player turns the radar with the right stick, and out when they let it go. It is
 * closed in scenes, in the pause menu, while the displays are hidden and during some actions of the player.
 */
void RadarPicture_update(RadarPicture *self)
{
    bool isUsed = false;
    if (gadgetInHand(&playerStatus) == GADGET_RADAR)
        isUsed = ((s32)(pads_states.rightX * 100.0f) != 0) | ((s32)(pads_states.rightY * 100.0f) != 0);
    if (gadgetButtons_instance->opacityTarget < 1.0f)
        isUsed = false;
    if (costumeMenu_isOpen())
        isUsed = false;
    if (pauseMenu_isOpen())
        isUsed = false;
    if (GadgetButtons_getReelState(gadgetButtons_instance))
        isUsed = false;
    if (!(u8)((MainPlayer *)getPlayer()->query(NAME16("main_player")))->virtual_30())
        isUsed = false;
#ifndef VERSION_SCPS_15096
    PlayerAction *action = actionOf(getPlayer());
    if (action->kind() == 1)
        isUsed = false;
    if (action->kind() == 24)
        isUsed = false;
    if (action->kind() == 12)
        isUsed = false;
    if (action->kind() == 18)
        isUsed = false;
    if (action->kind() == 29)
        isUsed = false;
    if (action->kind() == 23)
        isUsed = false;
#endif
    if (isUsed) {
        if (monkeyCamera_isOpen()) {
            self->slide = 0.0f;
            self->unknown_18 = 0.0f;
            self->isShown = false;
        } else {
            self->noisePicture = Random_int(&gameRandom, 0, 4);
            if (self->length <= self->slide)
                self->slide = self->length;
            else
                self->slide += 1.0f;
            self->isShown = true;
            self->unknown_18 = 1.0f;
        }
    } else {
        if (self->slide <= 1.0f) {
            self->slide = 0.0f;
        } else {
            self->slide -= 1.0f;
            self->noisePicture = Random_int(&gameRandom, 0, 4);
        }
        self->unknown_18 = 0.0f;
        self->isShown = false;
    }
}

/* Every frame: draws the parts of the screen that belong to the mode. */
void RadarPicture_draw(RadarPicture *self)
{
    if (self->layout == 0 || self->slide <= 0.0f)
        return;
    f32 opacity = StatusEnergy_opacity(D_006A3318);
    Layout_setFlags(self->layout, SPRITE_DRAWN);
    Layout_setPlaceFrame(self->layout, self->slide);
    if (self->isShown)
        Layout_setScaleFrame(self->layout, self->slide, 1.0f, 1.0f);
    Layout_setOpacity(self->layout, opacity, 0);
    if (self->mode == PICTURE_LIVE) {
        Layout_setPictureTextureFrame(self->layout, self->noise, self->noisePicture);
        Layout_setPictureOpacity(self->layout, self->live, 0, opacity);
        Layout_setPictureOpacity(self->layout, self->monkey, 0, 0.0f);
        if (self->lastMode != self->mode)
            self->liveFrames = 0;
        if (self->liveFrames++ >= 4) {
            Layout_setPictureOpacity(self->layout, self->noise, 0, 0.0f);
            Layout_setPictureOpacity(self->layout, self->screen, 0, opacity);
        } else {
            Layout_setPictureOpacity(self->layout, self->noise, 0, opacity);
            Layout_setPictureOpacity(self->layout, self->screen, 0, 0.0f);
        }
    } else if (self->mode == 1) {
        Layout_setPictureTextureFrame(self->layout, self->noise, self->noisePicture);
        Layout_setPictureOpacity(self->layout, self->live, 0, 0.0f);
        Layout_setPictureOpacity(self->layout, self->monkey, 0, opacity * 0.3f);
        Layout_setPictureOpacity(self->layout, self->screen, 0, 0.0f);
    } else if (self->mode == 0) {
        Layout_setPictureTextureFrame(self->layout, self->noise, self->noisePicture);
        Layout_setPictureOpacity(self->layout, self->live, 0, 0.0f);
        Layout_setPictureOpacity(self->layout, self->monkey, 0, opacity * 0.3f);
        Layout_setPictureOpacity(self->layout, self->screen, 0, 0.0f);
    } else if (self->mode == PICTURE_NOISY) {
        Layout_setPictureTextureFrame(self->layout, self->noise, self->noisePicture);
        Layout_setPictureOpacity(self->layout, self->noise, 0, opacity * 0.5f);
        Layout_setPictureOpacity(self->layout, self->live, 0, 0.0f);
        Layout_setPictureOpacity(self->layout, self->monkey, 0, 0.0f);
        Layout_setPictureOpacity(self->layout, self->screen, 0, opacity);
    } else {
        Layout_setPictureTextureFrame(self->layout, self->noise, self->noisePicture);
        Layout_setPictureOpacity(self->layout, self->live, 0, 0.0f);
        Layout_setPictureOpacity(self->layout, self->monkey, 0, 0.0f);
        Layout_setPictureOpacity(self->layout, self->screen, 0, 0.0f);
    }
    self->lastMode = self->mode;
}

/* ---- Names of caught monkeys ----------------------------------------------------------------------------------------- */

static inline __attribute__((always_inline)) void construct(CaughtNames *self)
{
    for (int i = 0; i < CaughtNames::LINES; ++i) {
        UiLayout **layouts = self->layouts;
        LOAD_LAYOUT(layouts[i], "ui_getyou", FRONT_LAYER, SPRITE_DRAWN_ALWAYS);
        Layout_setOffset(layouts[i], 0.0f, i * 0.08f);
        f32 *lengths = self->length;
        f32 *times = self->time;
        f32 *left = self->framesLeft;
        /* matching device: read the length before the addresses are used. */
        register f32 length asm("$f1") = layouts[i]->data->length;
        lengths[i] = length - 1.0f;
        left[i] = 0;
        times[i] = 0;
    }
}

void CaughtNames_construct_base(CaughtNames *self)
{
    construct(self);
}

void CaughtNames_construct(CaughtNames *self)
{
    construct(self);
}

static inline void destruct(CaughtNames *self)
{
    for (s32 i = 0; i < CaughtNames::LINES; i++) {
        if ((u8)SHandle_isAlive(caughtNames_texts[i]))
            CTask_kill(SHandle_h2p(caughtNames_texts[i]));
        UiLayout *&layout = *(UiLayout **)(i * sizeof(UiLayout *) + (u32)self->layouts);
        freeLayout(layout);
    }
}

void CaughtNames_destruct_base(CaughtNames *self)
{
    destruct(self);
}

void CaughtNames_destruct(CaughtNames *self)
{
    destruct(self);
}

/* ---- A cookie that breaks -------------------------------------------------------------------------------------------- */

void CookieCrumbs_destruct_base(CookieCrumbs *self)
{
    freeLayout(self->layout);
}

void CookieCrumbs_destruct(CookieCrumbs *self)
{
    freeLayout(self->layout);
}

/* The player lost energy: crumbs fly from this cookie. The loss of a whole cookie or more has a louder sound. */
void CookieCrumbs_start(CookieCrumbs *self, s32 cookie, u8 isWholeCookie)
{
    if (cookie >= COOKIES)
        self->cookie = COOKIES - 1;
    else
        self->cookie = cookie;
    self->time = 0;
    self->isRunning = true;
    if (isWholeCookie)
        playSound(NAME("COM3_NSYS_Biscuit_Break_L"));
    else
        playSound(NAME("COM3_NSYS_Biscuit_Break_S"));
}

void CookieCrumbs_update(CookieCrumbs *self)
{
    if (self->length <= self->time) {
        self->time = self->length;
        self->isRunning = false;
        return;
    }
    self->time += 1.0f;
}

/* Every frame: draws the crumbs at the place of their cookie. The layout itself is made for the middle of the screen. */
void CookieCrumbs_draw(CookieCrumbs *self)
{
    if (self->isRunning) {
        Layout_setFlags(self->layout, SPRITE_DRAWN_NOW);
        Layout_setFrame(self->layout, self->time);
        Place place = StatusEnergy_placeOfCookie(D_006A3318, self->cookie);
        Layout_setOffset(self->layout, place[0] - 0.5f, place[1] - 0.5f);
        Layout_setOpacity(self->layout, StatusEnergy_opacity(D_006A3318), 0);
    }
}

/* ---- Free play ------------------------------------------------------------------------------------------------------- */

static inline void construct(FreePlaySign *self)
{
    LOAD_LAYOUT(self->layout, "info_freeplay", FRONT_LAYER, SPRITE_DRAWN_ALWAYS);
    self->length = self->layout->data->length - 1.0f;
}

void FreePlaySign_construct_base(FreePlaySign *self)
{
    construct(self);
}

void FreePlaySign_construct(FreePlaySign *self)
{
    construct(self);
}

void FreePlaySign_destruct_base(FreePlaySign *self)
{
    freeLayout(self->layout);
}

void FreePlaySign_destruct(FreePlaySign *self)
{
    freeLayout(self->layout);
}

void FreePlaySign_update(FreePlaySign *self)
{
    if (gameMode_isFreePlay()) {
        if (self->length <= self->time)
            self->time = 0.0f;
        else
            self->time += 1.0f;
    }
}

/* Every frame, in the free play only: the opacity of its own animation times the one of the displays. */
void FreePlaySign_draw(FreePlaySign *self)
{
    if (gameMode_isFreePlay()) {
        Layout_setFlags(self->layout, SPRITE_DRAWN_NOW);
        Layout_setFrame(self->layout, self->time);
        f32 opacity = Layout_getPictureOpacity(self->layout, 0);
        Layout_setOpacity(self->layout, StatusEnergy_opacity(D_006A3318) * opacity, 0);
    }
}

/* ---- Time attack ----------------------------------------------------------------------------------------------------- */

static inline __attribute__((always_inline)) void construct(StageClock *self)
{
    int isTimeAttack = gameMode_isTimeAttack();
    (u8 &)self->isTimeAttack = isTimeAttack;
    if (!isTimeAttack)
        return;

    LOAD_LAYOUT(self->countdown, "ui_time_start", FRONT_LAYER, SPRITE_DRAWN);
#ifdef VERSION_SCES_53642
    self->countdownLength = self->countdown->data->length - 1.0f;
    self->soundTime = 0;
    self->countdownTime = self->countdownLength;
#else
    self->countdownTime = self->countdownLength = self->countdown->data->length - 1.0f;
#endif

    LOAD_LAYOUT(self->clock, "info_time", FRONT_LAYER, SPRITE_DRAWN);
    Layout_visitPictures(self->clock);
    self->clockLength = self->clock->data->length - 1.0f;
    self->clockTime = 0;
    self->numbers[0] = Layout_findPictureOrFirst(self->clock, "cupnum4");
    self->numbers[1] = Layout_findPictureOrFirst(self->clock, "cupnum3");
    self->numbers[2] = Layout_findPictureOrFirst(self->clock, "cupnum2");
    self->numbers[3] = Layout_findPictureOrFirst(self->clock, "cupnum1");
    self->numbers[4] = Layout_findPictureOrFirst(self->clock, "cupnum0");
}

void StageClock_construct_base(StageClock *self)
{
    construct(self);
}

void StageClock_construct(StageClock *self)
{
    construct(self);
}

static inline void destruct(StageClock *self)
{
    if (self->isTimeAttack) {
        deleteLayout(self->countdown);
        deleteLayout(self->clock);
    }
}

void StageClock_destruct_base(StageClock *self)
{
    destruct(self);
}

void StageClock_destruct(StageClock *self)
{
    destruct(self);
}

/* The countdown begins. Until then its animation stands at the end, where nothing is to be seen (probably). */
void StageClock_startCountdown(StageClock *self)
{
    self->countdownTime = 0;
#ifdef VERSION_SCES_53642
    self->soundTime = 0;
#endif
}

/* The clock is moved when it is drawn. */
void StageClock_update(StageClock *self)
{
}

/*
 * Every frame in the time attack: draws and moves the countdown, with a sound for 3, 2, 1 and the start as long as the clock
 * stands at 0, and draws the clock: minutes, seconds, tenths. In the European editions (language_isEuropean), which have 50 frames in a second,
 * the pictures run faster to make up for it, and the sounds have a time of their own.
 */
void StageClock_draw(StageClock *self)
{
    if (!self->isTimeAttack)
        return;

    Layout_setFlags(self->countdown, SPRITE_DRAWN_NOW);
    Layout_setFrame(self->countdown, self->countdownTime);
    Layout_setTextureFrame(self->countdown, (f32)(s32)self->countdownTime);
    Layout_insetPictureTexture(self->countdown, 0, 1.0f, 1.0f, 0, 0);
    s32 hundredths;
#ifdef VERSION_SCES_53642
    if (self->countdownLength <= self->countdownTime) {
        self->countdownTime = self->countdownLength;
    } else if (language_isEuropean) {
        self->countdownTime += 0.599999964f;
        self->soundTime += 0.5f;
    } else {
        self->countdownTime += 0.5f;
    }
    hundredths = stageTime_getHundredths();
    if (hundredths == 0) {
        if (language_isEuropean) {
            if (self->soundTime == 1.0f)
                playSound(NAME("COM2_SYS_TimeAttack_Count1"));
            if (self->soundTime == 26.0f)
                playSound(NAME("COM2_SYS_TimeAttack_Count1"));
            if (self->soundTime == 51.0f)
                playSound(NAME("COM2_SYS_TimeAttack_Count1"));
            if (self->soundTime == 75.0f)
                playSound(NAME("COM2_SYS_TimeAttack_Count2"));
        } else {
            if (self->countdownTime == 1.0f)
                playSound(NAME("COM2_SYS_TimeAttack_Count1"));
            if (self->countdownTime == 31.0f)
                playSound(NAME("COM2_SYS_TimeAttack_Count1"));
            if (self->countdownTime == 61.0f)
                playSound(NAME("COM2_SYS_TimeAttack_Count1"));
            if (self->countdownTime == 89.0f)
                playSound(NAME("COM2_SYS_TimeAttack_Count2"));
        }
    }
#else
    if (self->countdownLength <= self->countdownTime)
        self->countdownTime = self->countdownLength;
    else
        self->countdownTime += 0.5f;
    hundredths = stageTime_getHundredths();
    if (hundredths == 0) {
        if (self->countdownTime == 1.0f)
            playSound(NAME("COM2_SYS_TimeAttack_Count1"));
        if (self->countdownTime == 31.0f)
            playSound(NAME("COM2_SYS_TimeAttack_Count1"));
        if (self->countdownTime == 61.0f)
            playSound(NAME("COM2_SYS_TimeAttack_Count1"));
        if (self->countdownTime == 89.0f)
            playSound(NAME("COM2_SYS_TimeAttack_Count2"));
    }
#endif
    Layout_setFlags(self->clock, SPRITE_DRAWN_NOW);
    Layout_setFrame(self->clock, self->clockTime);
    if (self->clockLength <= self->clockTime)
        self->clockTime = self->clockLength;
    else
        self->clockTime += 1.0f;
    Layout_setPictureTextureFrame(self->clock, self->numbers[0], (f32)(hundredths % 100 / 10));
    s32 seconds = hundredths / 100 % 60;
    Layout_setPictureTextureFrame(self->clock, self->numbers[1], (f32)(seconds % 10));
    Layout_setPictureTextureFrame(self->clock, self->numbers[2], (f32)(seconds / 10));
    s32 minutes = hundredths / 6000 % 60;
    Layout_setPictureTextureFrame(self->clock, self->numbers[3], (f32)(minutes % 10));
    Layout_setPictureTextureFrame(self->clock, self->numbers[4], (f32)(minutes / 10));
}

/* ---- Help while the player looks around ------------------------------------------------------------------------------ */

static inline void construct(FirstPersonHelp *self)
{
    LOAD_LAYOUT(self->layout, "selfcam_help", COUNTER_LAYER, SPRITE_DRAWN);
    Layout_setTextureMode(self->layout, 5);
    Layout_visitPictures(self->layout);
}

void FirstPersonHelp_construct_base(FirstPersonHelp *self)
{
    construct(self);
}

void FirstPersonHelp_construct(FirstPersonHelp *self)
{
    construct(self);
}

void FirstPersonHelp_destruct_base(FirstPersonHelp *self)
{
    deleteLayout(self->layout);
}

void FirstPersonHelp_destruct(FirstPersonHelp *self)
{
    deleteLayout(self->layout);
}

/*
 * Shows or closes the help (FirstPersonHelpMode). A refusal comes with a buzzer and only if nothing else is shown. The camera
 * calls it when the player begins and ends to look around, and closes the help while the pause menu is open.
 */
void FirstPersonHelp_show(FirstPersonHelp *self, s32 mode)
{
    if (!self->isLocked) {
        if (mode == HELP_CLOSE)
            SlingSight_setShown(SlingSight_get(0), 0);
        if (mode == HELP_OPEN) {
            self->mode = mode;
            /* matching device: separate the mode store from the flag. */
            while (0) {}
            self->isShown = true;
            self->blink = 0;
            self->below = 0.001f;
            self->left = 0.3f;
        } else if (mode == HELP_CLOSE) {
            self->mode = mode;
            self->isShown = true;
            self->left = 0.032f;
            self->below = 0.001f;
        } else if (!self->isShown) {
            playSound(NAME("COM2_SYS_Buzzer"));
            self->mode = mode;
            self->framesLeft = FirstPersonHelp::REFUSAL_FRAMES;
            self->left = 0.0f;
            self->isShown = true;
            /* matching device: this store stays behind the others. */
            asm volatile("");
            self->below = 0.001f;
        }
    }
}

/* The help is moved when it is drawn. */
void FirstPersonHelp_update(FirstPersonHelp *self)
{
}

static inline void hide(FirstPersonHelp *self, const char *name)
{
    s32 part = Layout_findPictureOrFirst(self->layout, name);
    Layout_clearPictureFlags(self->layout, part, SPRITE_DRAWN_NOW);
}

static inline void setOpacity(FirstPersonHelp *self, const char *name, f32 opacity)
{
    s32 part = Layout_findPictureOrFirst(self->layout, name);
    Layout_setPictureOpacity(self->layout, part, 0, opacity);
}

/* A refusal: the sign "not possible" (l1ng or l2ng) blinks on one button, the other button is half transparent. */
static inline void drawRefusal(FirstPersonHelp *self, const char *otherSign, const char *sign, const char *otherButton)
{
    hide(self, "help_base");
    hide(self, "help_mes");
    hide(self, otherSign);
    if (self->framesLeft <= 30 || self->framesLeft % 14 >= 10)
        hide(self, sign);
    setOpacity(self, otherButton, 0.5f);
}

static inline void drawHelp(FirstPersonHelp *self)
{
    hide(self, "l1ng");
    hide(self, "l2ng");
    setOpacity(self, "but_l1", 0.5f);
    setOpacity(self, "but_l2", 1.0f);
}

/* Every frame: draws the help and moves it. The help for looking around slides in from the left and out to the left; a refusal
 * is there at once and falls out of the picture in its last 30 frames. */
void FirstPersonHelp_draw(FirstPersonHelp *self)
{
    if (!self->isShown)
        return;

    Layout_setFlags(self->layout, SPRITE_DRAWN_NOW);
    Layout_setOffset(self->layout, -self->left, self->below + 0.001f);
    if (self->mode == HELP_NO_L1) {
        drawRefusal(self, "l2ng", "l1ng", "but_l2");
    } else if (self->mode == HELP_NO_L2) {
        drawRefusal(self, "l1ng", "l2ng", "but_l1");
    } else if (self->mode == HELP_OPEN) {
        drawHelp(self);
        if (self->blink % 24 >= 20)
            hide(self, "but_l2");
        self->left *= 0.56f;
        if (++self->blink >= 24)
            self->blink -= 24;
        return;
    } else if (self->mode == HELP_CLOSE) {
        drawHelp(self);
        self->left *= 1.86f;
        if (self->left >= 0.3f) {
            self->left = 0.3f;
            self->isShown = false;
        }
        return;
    }

    if (self->framesLeft <= 30) {
        self->below *= 1.64f;
        if (self->below >= 0.2f)
            self->below = 0.2f;
    }
    if (self->framesLeft-- <= 0)
        self->isShown = false;
}

/* ---- Static objects -------------------------------------------------------------------------------------------------- */

/* The initialiser of the file, as GCC makes it for static objects with a constructor: here the five handles of texts. */
void statusDisplay_constructStatics(s32 isConstruction, s32 priority)
{
    if (((priority ^ 0xFFFF) | (isConstruction ^ 1)) == 0) {
        s32 *text = caughtNames_texts;
        for (s32 left = CaughtNames::LINES - 1; left != -1; left--)
            *text++ = 0;
    }
}

void statusDisplay_constructStaticsAtStart()
{
    statusDisplay_constructStatics(1, 0xFFFF);
}
