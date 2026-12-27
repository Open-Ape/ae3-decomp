#ifndef GAME_MENUS_STATUS_ENERGY_INTERNAL_H
#define GAME_MENUS_STATUS_ENERGY_INTERNAL_H

/* What the sources of the display of the energy share. */
#include "game/menus/player_status.h"
#include "game/menus/status_energy.h"

/* A name of a sound or of a value: 32 bytes. */
struct Name {
    s128 lo, hi;
    Name() {}
    Name(const Name &other)
    {
        typedef s32 Words __attribute__((vector_size(16)));
        ((Words *)this)[0] = (Words)other.lo;
        ((Words *)this)[1] = (Words)other.hi;
    }
};

#define ALWAYS_INLINE inline __attribute__((always_inline))

struct NamedValues;
struct LayoutLoader {};

/* Flags of the sprites, see parts.h. */
enum { SPRITE_DRAWN_NOW = 8, SPRITE_DRAWN = 4 | 8 };

/* The pictures of a cookie, from full to empty. A full cookie has more of them: a short animation. */
enum { COOKIE_FULL = 0, COOKIE_THREE_QUARTERS = 1, COOKIE_HALF = 2, COOKIE_QUARTER = 3, COOKIE_EMPTY = 4 };

extern "C" {
/* The two ways to show the energy; StatusEnergy_update and StatusEnergy_draw choose. */
void StatusEnergy_updateMain(StatusEnergy *self);
void StatusEnergy_updateSmall(StatusEnergy *self);
void StatusEnergy_drawMain(StatusEnergy *self);
void StatusEnergy_drawSmall(StatusEnergy *self);

extern PlayerStatus playerStatus;
extern LayoutLoader *boss_cutinLoader;        /* made when it is first needed */
extern s32 statusEnergy_soundFrames;    /* since the last sound of the time that runs out */
extern const Name NAME_statusEnergy_quick_costume_flag, NAME_statusEnergy_quick_costume_type;    /* see options.h */
/* three times "COM3_NSYS_TimeGage_Normal": the ticking of the clock */
extern const Name NAME_statusEnergy_tick, NAME_statusEnergy_tickBelow6Seconds, NAME_statusEnergy_tickBelow3Seconds;
extern const Name NAME_statusEnergy_formEnd;    /* "COM3_NSYS_Heashin_Gage_End" (henshin: transformation) */

void _ZdlPv(void *);
void *_Znwj(u32);
s32 sprintf(char *, const char *, ...);

s32 gameMode_isTutorial();                    /* "game_mode" is 1 or 2 */
s32 gameMode_isKnightTutorialStart();                    /* the same in the stage "tb_kni", without a "player_spawn_tag" */
StatusValues *statusValues_get();
s32 pauseMenu_isOpen();                    /* the game stands still, for example for a menu (probably) */
s32 screenFade_isBusy();                    /* the picture fades */
NamedValues *getGameValues();
s32 Variables_getNumber(NamedValues *, const Name &);
s32 sound_play(const Name &);        /* plays a sound */

void spriteLayers_create(s32 layer, s32 textures, s32 sprites);
void spriteLayers_delete(s32 layer);
/* the functions of the layouts, see parts.h */
void *LayoutFinder_find(LayoutLoader *, const char *name, const char *file, const char *node);
void Layout_visitPictures(UiLayout *);
void Layout_setFile(UiLayout *, void *data);
void Layout_clear(UiLayout *);
void Layout_createSprites(UiLayout *, s32 layer);
s32 Layout_findPictureOrFirst(UiLayout *, const char *name);
void Layout_setFlags(UiLayout *, s32 flags);
void Layout_clearFlags(UiLayout *, s32 flags);
void Layout_clearPictureFlags(UiLayout *, s32 part, s32 flags);
void Layout_setTextureMode(UiLayout *, s32 mode);
void Layout_setPriority(UiLayout *, s32 priority);
void Layout_setPictureBlend(UiLayout *, s32 part, s32 blend);
void Layout_setPicturePriority(UiLayout *, s32 part, s32 priority);
/* Opacity of all parts or of one; with timesOwn it is multiplied with the one that the part has in the layout. */
void Layout_setOpacity(UiLayout *, f32 opacity, u8 timesOwn);
void Layout_setPictureOpacity(UiLayout *, s32 part, u8 timesOwn, f32 opacity);
f32 Layout_getPictureOpacity(UiLayout *, s32 part);        /* the opacity */
void Layout_setPictureColor(UiLayout *, s32 part, u8 areParts, f32 r, f32 g, f32 b); /* color; areParts: 1.0 is full */
void Layout_setPictureOffset(UiLayout *, s32 part, f32 x, f32 y);
/* These set a part to a frame of its animations: */
void Layout_setPictureFrame(UiLayout *, s32 part, f32 frame);                        /* all of them */
void Layout_setPicturePlaceFrame(UiLayout *, s32 part, f32 frame);                        /* the position */
void Layout_setPictureTextureFrame(UiLayout *, s32 part, f32 frame);                        /* the picture */
void Layout_setPictureScaleFrame(UiLayout *, s32 part, f32 frame, f32 scaleX, f32 scaleY); /* the scale, times two factors */
f32 Layout_getPictureOffsetX(UiLayout *, s32 part);        /* how far the animation moved it: x */
f32 Layout_getPictureOffsetY(UiLayout *, s32 part);        /* and y */
void Layout_setPictureScale(UiLayout *, s32 part, f32 scaleX, f32 scaleY);
}

static ALWAYS_INLINE s32 getValue(NamedValues *values, Name name) { return Variables_getNumber(values, name); }
static ALWAYS_INLINE void playSound(Name name) { sound_play(name); }

#endif
