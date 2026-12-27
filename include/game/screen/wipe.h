#ifndef GAME_SCREEN_WIPE_H
#define GAME_SCREEN_WIPE_H

#include "game/screen/sprite_layer.h"
#include "game/screen/window.h"

/*
 * Three things that stand in one original file:
 *
 *     Layout       a group of pictures with a motion, read from a layout file ("uis"). All menus are made of them
 *     FilmEffect   the layout "fs_eff" and a plain color over the picture, for the scenes that tell the story
 *     wipe_...     the wipe that closes the picture at the end of a stage: the texture "ui_wipe" becomes smaller and turns
 *
 * `Layout` and `LayoutFile` themselves are in window.h.
 */

/* The kinds of the lists of keys in a layout file. */
enum LayoutKeyKind {
    KEYS_PLACE = 0,
    KEYS_OPACITY = 1,
    KEYS_TEXTURE = 2,
    KEYS_SCALE = 3,
    KEYS_PACKED_PLACE = 4   /* the place in thousandths, as short integers, and a rotation */
};

/* The keys of a motion. There is one for each frame. */
struct LayoutPlaceKey {
    f32 time, x, y;
};
struct LayoutOpacityKey {
    f32 time, opacity;
};
struct LayoutTextureKey {
    f32 time, left, top, right, bottom;
};
struct LayoutScaleKey {
    f32 time, x, y;
};
struct LayoutPackedPlaceKey {
    s16 time, x, y, rotation;   /* 1000 is 1.0 */
};

/* One picture in the file, behind the 0x10 bytes of the LayoutFile. Places are parts of the screen, 0 to 1. */
struct LayoutPicture {
    char name[0x20];
    char texture[0x20];             /* 0x20 */
    u8 unknown_40[0x20];
    f32 left, top, right, bottom;   /* 0x60 */
    f32 offsetX, offsetY;           /* 0x70: added to the four edges; the motion of the place writes them */
    f32 scaleX, scaleY;             /* 0x78 */
    f32 rotation;                   /* 0x80: around z, in radians */
    f32 opacity;                    /* 0x84 */
    f32 textureLeft, textureTop, textureRight, textureBottom;   /* 0x88 */
    LayoutPlaceKey *placeKeys;      /* 0x98: this and the next four are 0 in the file, Layout_setFile sets them */
    LayoutOpacityKey *opacityKeys;
    LayoutTextureKey *textureKeys;  /* 0xA0 */
    LayoutScaleKey *scaleKeys;
    LayoutPackedPlaceKey *packedPlaceKeys;
    u8 unknown_AC;
    u8 blend;                       /* 0xAD (SpriteBlend) */
    u8 unknown_AE[2];
    s16 pivotX, pivotY;             /* 0xB0: hundredths; these four only from version 2 of the file on, else 0.5 */
    s16 growX, growY;
};

/* sizeof is 0xB8. */

/* What stands in front of each list of keys. */
struct LayoutKeyList {
    char picture[0x20];
    u8 kind;                        /* 0x20 (LayoutKeyKind) */
    f32 count;                      /* 0x24 */
};

/* What a Layout keeps for each picture. */
struct LayoutSlotPicture {
    Sprite *sprite;
    u8 red, green, blue, alpha;     /* 0x04: 128 is 1.0. The color of the upper left corner, or of the whole picture */
    u32 cornerColors[3];            /* 0x08: of the other three corners, packed as in Sprite::colors */
    b8 isOneColor;                  /* 0x14 */
};

/* sizeof is 0x18. */

/* Finds layouts by name. It has no members; whoever needs it first makes boss_cutinLoader. */
struct LayoutFinder {};

/*
 * The effects over the picture in the scenes that tell the story, in LAYER_29. There is one object (filmEffect_getInstance). FilmEffect_draw is called once
 * per frame, by the scenes and by the game itself.
 */
struct FilmEffect {
    u8 isShown;
    s32 number;                     /* 0x04: which of the layouts; always 0 */
    f32 opacity;                    /* 0x08 */
    Layout *layouts[1];             /* 0x0C */
};

/* sizeof is 0x10. */

enum WipeStage {
    WIPE_OFF = 0,                   /* nothing is drawn */
    WIPE_RUNNING = 1,
    WIPE_AT_END = 2,                /* the picture is black */
    WIPE_BEHIND_END = 3             /* one frame later; the next update ends it */
};

struct WipeState {
    s32 kind;                       /* 0x00: 0 straight, 1 turning, 2 swinging, 3 with a late spin */
    s32 stage;                      /* 0x04 (WipeStage) */
    s32 unknown_08;
    s32 length;                     /* 0x0C: frames */
    s32 start;                      /* 0x10: wipe_time at the start */
    s32 elapsed;                    /* 0x14: frames since then */
};

/* The part of the object of the scene changes (screenFade, at 0x2C) that stands for the wipe. All its data are variables of this file. */
struct SceneWipe {};

extern "C" {

/* ---- FilmEffect */
void FilmEffect_draw(FilmEffect *self);
/* Shows or hides one of the layouts; it runs in a loop. */
void FilmEffect_show(FilmEffect *self, s32 number, s32 shown, f32 opacity);
/* One color over the whole screen, for this frame; blend is a SpriteBlend, the others go from 0 to 1. */
void FilmEffect_drawColor(FilmEffect *self, s32 blend, f32 red, f32 green, f32 blue, f32 alpha);

/* ---- Layout. A function without a number of a picture does the same for all pictures. */
void Layout_setFile(Layout *self, const LayoutFile *file);
void Layout_createSprites(Layout *self, s32 layer);
void Layout_clear(Layout *self);
s32 Layout_hasValidFile(Layout *self);
void Layout_visitPictures(Layout *self);
void Layout_setPictureTexture(Layout *self, s32 picture, const char *texture, s32 layer);
void Layout_setFlags(Layout *self, u32 flags);                  /* SpriteFlag or PictureFlag */
void Layout_setPictureFlags(Layout *self, s32 picture, u32 flags);
void Layout_clearFlags(Layout *self, u32 flags);
void Layout_clearPictureFlags(Layout *self, s32 picture, u32 flags);
/* 1 is the picture as it is, 0 black and invisible. Above 1 the picture is added to what is behind it. */
void Layout_setBrightness(Layout *self, f32 brightness);
void Layout_setPictureBrightness(Layout *self, s32 picture, f32 brightness);
/* scaled: times the opacity in the file. */
void Layout_setOpacity(Layout *self, f32 opacity, u8 scaled);
void Layout_setPictureOpacity(Layout *self, s32 picture, u8 scaled, f32 opacity);
f32 Layout_getPictureOpacity(Layout *self, s32 picture);
void Layout_setColor(Layout *self, f32 red, f32 green, f32 blue);
/* scaled: the colors go from 0 to 1, else to 127. */
void Layout_setPictureColor(Layout *self, s32 picture, u8 scaled, f32 red, f32 green, f32 blue);
void Layout_applyPictureCornerColors(Layout *self, s32 picture);
void Layout_setTextureMode(Layout *self, s32 mode);             /* SpriteTextureMode */
void Layout_setPictureTextureMode(Layout *self, s32 picture, s32 mode);
void Layout_setPictureBlend(Layout *self, s32 picture, s32 blend);  /* SpriteBlend */
void Layout_setRotation(Layout *self, f32 angle);               /* radians */
void Layout_setPictureRotation(Layout *self, s32 picture, f32 angle);
void Layout_setPivot(Layout *self, f32 x, f32 y);
void Layout_setPicturePivot(Layout *self, s32 picture, f32 x, f32 y);
void Layout_setGrowPoint(Layout *self, f32 x, f32 y);
void Layout_setPictureGrowPoint(Layout *self, s32 picture, f32 x, f32 y);
void Layout_setPriority(Layout *self, s32 priority);
void Layout_setPicturePriority(Layout *self, s32 picture, s32 priority);
const LayoutFile *Layout_getFile(Layout *self);
s32 Layout_findPicture(Layout *self, const char *name);         /* -1: there is none */
s32 Layout_findPictureOrFirst(Layout *self, const char *name);  /* 0: there is none, or it is the first */
LayoutPicture *Layout_getPicture(Layout *self, s32 picture);
Sprite *Layout_getSprite(Layout *self, s32 picture);
/* Away from the places in the file. */
void Layout_setOffset(Layout *self, f32 x, f32 y);
void Layout_setPictureOffset(Layout *self, s32 picture, f32 x, f32 y);
void Layout_setRect(Layout *self, f32 left, f32 top, f32 right, f32 bottom);
void Layout_setPictureRect(Layout *self, s32 picture, f32 left, f32 top, f32 right, f32 bottom);
void Layout_setPictureTexturePart(Layout *self, s32 picture, f32 left, f32 top, f32 right, f32 bottom);
void Layout_insetPictureTexture(Layout *self, s32 picture, f32 top, f32 bottom, f32 left, f32 right);   /* pixels */
void Layout_setPictureScale(Layout *self, s32 picture, f32 x, f32 y);
/* mode 0: shows only the lower part of the pictures, amount from 0 to 1. Other modes do nothing. */
void Layout_showPart(Layout *self, s32 mode, f32 amount);
void Layout_showPicturePart(Layout *self, s32 picture, s32 mode, f32 amount);
/* Pulls the pictures apart, up and down: by scale * sin(1 - progress) of their height at each side. */
void Layout_stretchHeight(Layout *self, f32 progress, f32 scale);
void Layout_stretchPictureHeight(Layout *self, s32 picture, f32 progress, f32 scale);

/* The motion. What a picture has no keys for stays as it is. */
void Layout_setFrame(Layout *self, f32 frame);
void Layout_setPictureFrame(Layout *self, s32 picture, f32 frame);
void Layout_setPlaceFrame(Layout *self, f32 frame);
void Layout_setPicturePlaceFrame(Layout *self, s32 picture, f32 frame);
void Layout_setOpacityFrame(Layout *self, f32 frame);
void Layout_setPictureOpacityFrame(Layout *self, s32 picture, f32 frame);
void Layout_setTextureFrame(Layout *self, f32 frame);
void Layout_setPictureTextureFrame(Layout *self, s32 picture, f32 frame);
/* x and y: factors for the scale. */
void Layout_setScaleFrame(Layout *self, f32 frame, f32 x, f32 y);
void Layout_setPictureScaleFrame(Layout *self, s32 picture, f32 frame, f32 x, f32 y);
/* The values between the two keys next to the frame. The first two return the same variable each time. */
LayoutOpacityKey *Layout_getOpacityKey(Layout *self, s32 picture, f32 frame);
LayoutTextureKey *Layout_getTextureKey(Layout *self, s32 picture, f32 frame);
LayoutScaleKey *Layout_getScaleKey(Layout *self, s32 picture, f32 frame);

const LayoutFile *LayoutFinder_find(LayoutFinder *self, const char *name, const char *archive, const char *file);

/* Frames of a 59.94 Hz screen for each frame of the game. */
f32 getFrameScale();

/* ---- the wipe */
void wipe_reset();
/* Begins a wipe of so many frames, unless one runs. */
void wipe_start(s32 length, u32 kind);
void wipe_stop();
s32 wipe_getState();
b8 wipe_isAtEnd();
s32 wipe_update();
void wipe_draw();
void wipe_drawFrame();
void wipe_drawPicture();
void wipe_drawBlack(f32 opacity);
void wipe_setAreaOffset(f32 progress);
}

#endif
