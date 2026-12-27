/*
 * The display of the energy during play: the cookies, the gauge and the stocks for the forms, the time in a form and the icon
 * of the quick change. The header explains the parts.
 *
 * The larger half is in the folder status_energy, in files that need the option -fforce-addr: StatusEnergy_updateMain,
 * _updateSmall and _drawMain. The functions that follow in the executable, StatusEnergy_opacity to StatusEnergy_placeOfCookie (opacity, changes
 * of the energy, place of a cookie), work on the same object.
 */
#include "game/menus/status_energy_internal.h"

/* ---- Loading and freeing --------------------------------------------------------------------------------------------- */

static inline LayoutLoader *getLoader()
{
    if (!boss_cutinLoader)
        boss_cutinLoader = new LayoutLoader;
    return boss_cutinLoader;
}

static inline UiLayout *newLayout()
{
    UiLayout *layout = new UiLayout;
    layout->data = 0;
    layout->parts = 0;
    layout->partData = 0;
    layout->pad0C[0] = 0;
    layout->pad0C[1] = 0;
    layout->pad0C[2] = 0;
    return layout;
}

static inline void deleteLayout(UiLayout *layout)
{
    if (layout) {
        Layout_clear(layout);
        _ZdlPv(layout);
    }
}

/*
 * matching device: the constructor counts the arrays in its loops from one of two places in the object, 0x04 and 0x0C.
 * ARRAY is the array itself, reached from there; the object at 0x100 only serves to get its offset as a constant. With the
 * option of the folder status_energy the plain form, stockBacks[i] = ..., gives the same code.
 */
#define ARRAY(from, array) \
    (*(__typeof__(((StatusEnergy *)0)->array) *)((from) + ((u32)&((StatusEnergy *)0x100)->array - 0x100 - from##_OFFSET)))
enum { at04_OFFSET = 0x04, at0C_OFFSET = 0x0C };

StatusEnergy::StatusEnergy()
{
    char part[16];
    UiLayout *made;

    spriteLayers_create(STATUS_LAYER, 64, 0);
    targetOpacity = 1.0f;
    opacityStep = 0.0f;
    isFading = false;
    for (s32 i = 0; i < COOKIES; i++) {
        u8 *at0C = (u8 *)this + at0C_OFFSET;
        ARRAY(at0C, cookieTime)[i] = i * 4 + 35;
    }
    formChangeTime = 0.0f;

    made = newLayout();
    smallLayout = made;
    Layout_setFile(made, LayoutFinder_find(getLoader(), "cs_biscuit", "/static", "ui_static"));
    Layout_createSprites(made, STATUS_LAYER);
    Layout_clearFlags(smallLayout, SPRITE_DRAWN);
    Layout_setTextureMode(smallLayout, 5);
    smallCookies[4] = Layout_findPictureOrFirst(smallLayout, "bis00");
    smallCookies[3] = Layout_findPictureOrFirst(smallLayout, "bis01");
    smallCookies[2] = Layout_findPictureOrFirst(smallLayout, "bis02");
    smallCookies[1] = Layout_findPictureOrFirst(smallLayout, "bis03");
    smallCookies[0] = Layout_findPictureOrFirst(smallLayout, "bis04");

    made = newLayout();
    layout = made;
    Layout_setFile(made, LayoutFinder_find(getLoader(), "cs_main", "/static", "ui_static"));
    Layout_createSprites(made, STATUS_LAYER);
    Layout_clearFlags(layout, SPRITE_DRAWN);
    Layout_setTextureMode(layout, 5);
    Layout_setPriority(layout, 4);
    Layout_visitPictures(layout);
    Layout_setPicturePriority(layout, Layout_findPictureOrFirst(layout, "fire"), 7);
    lastFrame = layout->data->length - 1.0f;
    cookies[0] = Layout_findPictureOrFirst(layout, "biscuit5");
    cookies[1] = Layout_findPictureOrFirst(layout, "biscuit4");
    cookies[2] = Layout_findPictureOrFirst(layout, "biscuit3");
    cookies[3] = Layout_findPictureOrFirst(layout, "biscuit2");
    cookies[4] = Layout_findPictureOrFirst(layout, "biscuit1");
    gaugeBase = Layout_findPictureOrFirst(layout, "jnt_power|base");
    gaugePower = Layout_findPictureOrFirst(layout, "jnt_power|power");
    gaugeEffect = Layout_findPictureOrFirst(layout, "jnt_power|fx");
    gaugeTimer = Layout_findPictureOrFirst(layout, "jnt_power|timer");
    gaugeFlash = Layout_findPictureOrFirst(layout, "flash");
    gaugeLevel = Layout_findPictureOrFirst(layout, "mask1");
    gaugeSlowLevel = Layout_findPictureOrFirst(layout, "mask2");
    gaugeChange = Layout_findPictureOrFirst(layout, "trans");
    clear = Layout_findPictureOrFirst(layout, "clear");
    digits[0] = Layout_findPictureOrFirst(layout, "time10000");
    digits[1] = Layout_findPictureOrFirst(layout, "time01000");
    digits[2] = Layout_findPictureOrFirst(layout, "time00100");
    digits[3] = Layout_findPictureOrFirst(layout, "time00010");
    digits[4] = Layout_findPictureOrFirst(layout, "time00001");
    digitBases[0] = Layout_findPictureOrFirst(layout, "timebase10000");
    digitBases[1] = Layout_findPictureOrFirst(layout, "timebase01000");
    digitBases[2] = Layout_findPictureOrFirst(layout, "timebase00100");
    digitBases[3] = Layout_findPictureOrFirst(layout, "timebase00010");
    digitBases[4] = Layout_findPictureOrFirst(layout, "timebase00001");
    colon = Layout_findPictureOrFirst(layout, "timecolon");
    colonBase = Layout_findPictureOrFirst(layout, "timebasecolon");
    pink = Layout_findPictureOrFirst(layout, "pink");
    unknown_D4 = 0;
    shownStocks = 0;
    quickIcon = Layout_findPictureOrFirst(layout, "s_csQuickIcon");
    Layout_setPicturePriority(layout, quickIcon, 1);

    for (s32 i = 0; i < FORM_STOCKS; i++) {
        u8 *at0C = (u8 *)this + at0C_OFFSET, *at04 = (u8 *)this + at04_OFFSET;
        sprintf(part, "stockbg%02d", i + 1);
        ARRAY(at0C, stockBacks)[i] = Layout_findPictureOrFirst(layout, part);
        sprintf(part, "stocknum%02d", i + 1);
        ARRAY(at04, stockNumbers)[i] = Layout_findPictureOrFirst(layout, part);
        sprintf(part, "box%02d", i + 1);
        ARRAY(at0C, stockBoxes)[i] = Layout_findPictureOrFirst(layout, part);
        sprintf(part, "stockon%02d", i + 1);
        ARRAY(at04, stockLights)[i] = Layout_findPictureOrFirst(layout, part);
        /* matching device: 0.0 is stored as a whole number, so that the store keeps its place. */
        *(s32 *)&ARRAY(at04, stockScaleStep)[i] = 0;
        ARRAY(at0C, stockTime)[i] = (10 - i) * 3;
        ARRAY(at0C, stockScale)[i] = 1.0f;
    }
    for (s32 i = 0; i < COOKIES; i++) {
        u8 *at04 = (u8 *)this + at04_OFFSET;
        ARRAY(at04, flashFrames)[i] = 0;
        ARRAY(at04, cookieScaleTime)[i] = (f32)(i + 1) * 12.0f;
        /* matching device: the address of flash[i] is counted from i, and the byte is stored as a bool. */
        *(bool *)(i + (s32)this + 0x38) = false;
    }
    unknown_28C = 0;
}

StatusEnergy::~StatusEnergy() throw()
{
    Layout_clear(smallLayout);
    deleteLayout(smallLayout);
    Layout_clear(layout);
    deleteLayout(layout);
    spriteLayers_delete(STATUS_LAYER);
}

extern "C" {

void StatusEnergy_reset(StatusEnergy *self)
{
    StatusValues *values = statusValues_get();
    PlayerStatus *player = &playerStatus;

    if (values->canTransform && player->items.costume)
        self->formChangeTime = self->layout->data->length - 1.0f;
    self->flashTime = 0.0f;
    self->slowFormEnergy = values->formEnergy;
    self->shownStocks = self->fullStocks = (s32)self->slowFormEnergy / (values->energyPerStock + 1);
    if (player->items.costume) {
        self->showsPower = false;
        self->digitScale = 1.0f;
        self->iconScale = 1.0f;
    } else {
        self->digitScale = 0.0f;
        self->showsPower = true;
        self->iconScale = 0.0f;
    }
    self->unknown_E8 = 0.0f;
    self->flashesOnce = false;
    self->timeLeft = values->formTimeLeft;
}

/* Moves the display by one frame. */
void StatusEnergy_update(StatusEnergy *self, f32)
{
    if (statusValues_get()->canTransform)
        StatusEnergy_updateMain(self);
    else
        StatusEnergy_updateSmall(self);
}

/* Draws the display as the last update left it. */
void StatusEnergy_draw(StatusEnergy *self)
{
    if (statusValues_get()->canTransform)
        StatusEnergy_drawMain(self);
    else
        StatusEnergy_drawSmall(self);
}

/* The cookies alone; nothing is drawn in the game modes 1 and 2. */
void StatusEnergy_drawSmall(StatusEnergy *self)
{
    if (!gameMode_isTutorial())
        Layout_setFlags(self->smallLayout, SPRITE_DRAWN_NOW);
}

void StatusEnergy_fadeTo(StatusEnergy *self, f32 opacity, f32 step)
{
    self->targetOpacity = opacity;
    self->isFading = true;
    self->opacityStep = step;
}

}
