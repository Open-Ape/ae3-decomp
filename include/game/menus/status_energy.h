#ifndef GAME_MENUS_STATUS_ENERGY_H
#define GAME_MENUS_STATUS_ENERGY_H

#include "game/menus/parts.h"

/*
 * The energy of the player on the screen during play: five cookies and, as soon as the player can transform, the gauge for
 * the forms (knight, cowboy, ninja, ...) with its stocks, the time left in a form and the icon of the form that the quick
 * change takes. The data calls the cookies "biscuit".
 *
 * There are two layouts: "cs_biscuit" with the cookies alone, for the beginning of the game, and "cs_main" with everything.
 * StatusValues::canTransform says each frame which one is used.
 *
 * stageDisplays_create makes the object when a stage begins (0x294 bytes, stageDisplays_energy and D_006A3318),
 * StageDisplaysTask_run updates and draws it in every frame, stageDisplays_delete deletes it. Many menus and scenes hide it
 * with StatusEnergy_fadeTo.
 */

enum {
    STATUS_LAYER = 10,              /* the layer of sprites */
    COOKIES = 5,
    ENERGY_PER_COOKIE = 20,
    FORM_STOCKS = 10,               /* the most stocks of form energy; the player begins with fewer */
    TIME_DIGITS = 5                 /* m:ss.hh, minutes first */
};

/* The values that the displays show, statusValues. StatusValues_readPlayer takes them from the state of the player
 * (playerStatus). */
struct StatusValues {
    u8 lives;                       /* 0x00 */
    u8 monkeysLeft;                 /* 0x01: how many are left to catch in the present stage */
    u8 canTransform;                /* 0x02: a form is owned, or the story is at "castle" */
    u8 pad03;
    u16 energy;                     /* 0x04: 0 to 100, 20 for each cookie */
    u16 chips;                      /* 0x06 */
    f32 formTime;                   /* 0x08: how long the present form can last, seconds */
    f32 formTimeLeft;               /* 0x0C: seconds */
    u16 formEnergy;                 /* 0x10: 100 for each stock */
    u16 energyPerStock;             /* 0x12: 100 */
    u8 stocks;                      /* 0x14: how many stocks the player can fill */
    u8 pad15[3];

    u32 getEnergy() { return energy; }
};

/* Why a cookie flashes. It does so for 180 frames. */
enum CookieFlash {
    COOKIE_STEADY = 0,
    COOKIE_LOST = 1,                /* reddish */
    COOKIE_GAINED = 2               /* white */
};

/* The parts of a layout are kept as numbers; the name of the part is behind the field. */
struct StatusEnergy {
    bool isFading;                  /* 0x000 */
    f32 targetOpacity;              /* 0x004 */
    f32 opacityStep;                /* 0x008: for each frame */
    f32 cookieTime[COOKIES];        /* 0x00C: frames; a full cookie shows pictures 6 to 19 (small display 5 to 19), then
                                     * rests with picture 0 until 240 */
    f32 opacity;                    /* 0x020: of cs_main */
    s32 flashFrames[COOKIES];       /* 0x024: how long a cookie flashes already */
    s8 flash[COOKIES];              /* 0x038: CookieFlash */
    u8 pad03D[3];

    UiLayout *smallLayout;          /* 0x040: "cs_biscuit" */
    s32 smallCookies[COOKIES];      /* 0x044: bis04, bis03, ... bis00 */

    UiLayout *layout;               /* 0x058: "cs_main" */
    f32 lastFrame;                  /* 0x05C: of its animations */
    s32 cookies[COOKIES];           /* 0x060: biscuit5, biscuit4, ... biscuit1 */
    s32 gaugeBase;                  /* 0x074: jnt_power|base */
    s32 gaugePower;                 /* 0x078: jnt_power|power, shown without a form */
    s32 gaugeEffect;                /* 0x07C: jnt_power|fx, never shown */
    s32 gaugeTimer;                 /* 0x080: jnt_power|timer, shown in a form */
    s32 gaugeFlash;                 /* 0x084: flash */
    s32 gaugeLevel;                 /* 0x088: mask1, the real level of the gauge */
    s32 gaugeSlowLevel;             /* 0x08C: mask2, a level that follows it slowly */
    s32 gaugeChange;                /* 0x090: trans, hidden while the gauge turns from one side to the other */
    s32 clear;                      /* 0x094: clear, not used */
    f32 flashTime;                  /* 0x098: frame of gaugeFlash */
    s32 digits[TIME_DIGITS];        /* 0x09C: time10000 to time00001 */
    s32 digitBases[TIME_DIGITS];    /* 0x0B0: timebase10000 to timebase00001, behind the digits */
    s32 colon;                      /* 0x0C4: timecolon */
    s32 colonBase;                  /* 0x0C8: timebasecolon */
    s32 pink;                       /* 0x0CC: pink, never shown */
    f32 digitScale;                 /* 0x0D0: height of the time, 0 to 1 */
    s32 unknown_D4;                 /* 0x0D4: only set to 0 */
    bool flashesOnce;               /* 0x0D8: the gauge flashes once, because it gained something */
    bool showsPower;                /* 0x0D9: the gauge shows the energy, not the time; changes half-way through its turn.
                                     * Only the priorities of the cookies depend on it. */

    s32 quickIcon;                  /* 0x0DC: s_csQuickIcon: the present form, or without one that of the quick change */
    f32 iconTime;                   /* 0x0E0: frame of its animation */
    f32 iconScale;                  /* 0x0E4: 0 to 1; 4 for a moment after another form was chosen */
    f32 unknown_E8;                 /* 0x0E8: begins with 0.56 at a change and goes to 0, but nothing uses it */

    s32 stockBacks[FORM_STOCKS];    /* 0x0EC: stockbg01 to stockbg10 */
    s32 stockNumbers[FORM_STOCKS];  /* 0x114: stocknum01 ... */
    s32 stockBoxes[FORM_STOCKS];    /* 0x13C: box01 ... */
    s32 stockLights[FORM_STOCKS];   /* 0x164: stockon01 ..., shown for a full stock */
    f32 stockTime[FORM_STOCKS];     /* 0x18C: frames since the light last jumped */
    f32 unused_1B4[FORM_STOCKS];
    f32 stockScale[FORM_STOCKS];    /* 0x1DC: of the light */
    f32 stockScaleStep[FORM_STOCKS]; /* 0x204: for each frame; gets smaller */
    s32 shownStocks;                /* 0x22C: full stocks in the frame before */

    f32 formEnergy;                 /* 0x230 */
    f32 slowFormEnergy;             /* 0x234: follows it */
    f32 timeLeft;                   /* 0x238: seconds in the form */
    f32 slowTimeLeft;               /* 0x23C: follows it; -1 without a form */
    s32 slowDelay;                  /* 0x240: frames before the slow level begins to follow, up to 16 */
    s32 fullStocks;                 /* 0x244 */
    f32 stockPart;                  /* 0x248: how full the present stock is, 0 to 1 */
    f32 unused_24C[FORM_STOCKS];
    f32 cookieScaleTime[COOKIES];   /* 0x274: frame of the pulse that runs over the cookies */
    f32 formChangeTime;             /* 0x288: 0 without a form, last frame in a form: turns the gauge */
    s32 unknown_28C;                /* 0x28C: only set to 0 */
    s32 unused_290;

    StatusEnergy();                 /* loads both layouts */
    ~StatusEnergy() throw();
};

extern "C" {
/* Takes over the present values without any animation. Called when a stage begins. */
void StatusEnergy_reset(StatusEnergy *self);
void StatusEnergy_update(StatusEnergy *self, f32 unused);
void StatusEnergy_draw(StatusEnergy *self);
/* Brings the display to this opacity (0 to 1), by step in each frame. */
void StatusEnergy_fadeTo(StatusEnergy *self, f32 opacity, f32 step);
}

#endif
