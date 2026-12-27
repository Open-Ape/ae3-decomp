/*
 * The layouts, of which all menus are made (groups of pictures with a motion, read from a file), the effects over the scenes that
 * tell the story, and the wipe that closes the picture at the end of a stage.
 *
 * What does not match with the options of the game stays in small files, see docs/game/screen/wipe.md.
 */
#include "game/screen/wipe.h"

extern "C" {
extern LayoutFinder *boss_cutinLoader;
extern f32 filmEffect_frame;
extern const char *filmEffect_layoutName;   /* "fs_eff" */
extern s32 wipe_time;               /* counted by SceneWipe_update */
extern WipeState wipe_state;

void _ZdlPv(void *block);
s32 secondsToFrames(f32 seconds);     /* in frames */
void screenFade_toBlack(f32 seconds);    /* makes the picture black in that time */
f32 fastSin(f32 angle);
s32 strncmp(const char *a, const char *b, u32 length);
u32 strlen(const char *text);

/* The game reads the pixels a little inside of the edges, so that the neighbours in the texture do not show. */
#define TEXTURE_EDGE 0.004f

static inline LayoutSlotPicture *slotsOf(Layout *layout) { return (LayoutSlotPicture *)layout->slots; }
static inline Sprite *spriteOf(Layout *layout, s32 picture) { return slotsOf(layout)[picture].sprite; }

/* ------------------------------------------------------------------------------------------------------------ FilmEffect */

static inline void destroy(FilmEffect *self)
{
    Layout_clear(self->layouts[0]);
    Layout *layout = self->layouts[0];
    if (layout) {
        Layout_clear(layout);
        _ZdlPv(layout);
    }
    spriteLayers_delete(LAYER_00 + 29);
}

void FilmEffect_destruct_base(FilmEffect *self)
{
    destroy(self);
}

void FilmEffect_destruct(FilmEffect *self)
{
    destroy(self);
}

/* Empty; the scenes and the game call it with the updates of the other displays. */
void FilmEffect_update()
{
}

void FilmEffect_show(FilmEffect *self, s32 number, s32 shown, f32 opacity)
{
    self->number = number;
    self->isShown = shown;
    self->opacity = opacity;
}

/* ---------------------------------------------------------------------------------------------------------------- Layout */

/* Without effect. Menus call it where they delete or hide a layout; probably something was done with each picture once. */
void Layout_visitPictures(Layout *self)
{
    for (s32 i = 0; i < self->file->pictureCount; i++)
        Layout_getPicture(self, i);
}

/* Whether there is a file and it begins with "uis". */
s32 Layout_hasValidFile(Layout *self)
{
    const LayoutFile *file = self->file;
    s32 valid = 0;
    if (file)
        valid = (file->magic & 0xFFFFFF) == 0x736975;
    return valid;
}

void Layout_setPictureTexture(Layout *self, s32 picture, const char *texture, s32 layer)
{
    spriteLayers_addTexture(layer, texture);
    s32 place = spriteLayers_findTexture(layer, texture);
    Sprite_setTexture(spriteOf(self, picture), place, -1, -1);
}

void Layout_setFlags(Layout *self, u32 flags)
{
    for (s32 i = 0; i < self->file->pictureCount; i++)
        Layout_setPictureFlags(self, i, flags);
}

void Layout_setPictureFlags(Layout *self, s32 picture, u32 flags)
{
    spriteOf(self, picture)->flags |= flags;
}

void Layout_clearFlags(Layout *self, u32 flags)
{
    for (s32 i = 0; i < self->file->pictureCount; i++)
        Layout_clearPictureFlags(self, i, flags);
}

void Layout_clearPictureFlags(Layout *self, s32 picture, u32 flags)
{
    spriteOf(self, picture)->flags &= ~flags;
}

void Layout_setBrightness(Layout *self, f32 brightness)
{
    for (s32 i = 0; i < self->file->pictureCount; i++)
        Layout_setPictureBrightness(self, i, brightness);
}

void Layout_setPictureBrightness(Layout *self, s32 picture, f32 brightness)
{
    LayoutPicture *entry = Layout_getPicture(self, picture);
    if (brightness > 1.0f)
        Layout_setPictureBlend(self, picture, BLEND_ADD_BY_SCREEN);
    else
        Layout_setPictureBlend(self, picture, entry->blend);
    Layout_setPictureOpacity(self, picture, false, brightness);
    Layout_setPictureColor(self, picture, true, brightness, brightness, brightness);
}

void Layout_setOpacity(Layout *self, f32 opacity, u8 scaled)
{
    for (s32 i = 0; i < self->file->pictureCount; i++)
        Layout_setPictureOpacity(self, i, scaled, opacity);
}

f32 Layout_getPictureOpacity(Layout *self, s32 picture)
{
    return slotsOf(self)[picture].alpha * 0.0078125f;
}

void Layout_setColor(Layout *self, f32 red, f32 green, f32 blue)
{
    for (s32 i = 0; i < self->file->pictureCount; i++)
        Layout_setPictureColor(self, i, true, red, green, blue);
}

void Layout_setTextureMode(Layout *self, s32 mode)
{
    for (s32 i = 0; i < self->file->pictureCount; i++)
        Layout_setPictureTextureMode(self, i, mode);
}

void Layout_setPictureTextureMode(Layout *self, s32 picture, s32 mode)
{
    spriteOf(self, picture)->textureMode = mode;
}

void Layout_setPictureBlend(Layout *self, s32 picture, s32 blend)
{
    spriteOf(self, picture)->blend = blend;
}

void Layout_setPictureRotation(Layout *self, s32 picture, f32 angle)
{
    Sprite *sprite = spriteOf(self, picture);
    /* matching device: the zero has to be in f0. */
    register f32 zero asm("$f0") = 0.0f;
    sprite->rotation[0] = zero;
    sprite->rotation[1] = zero;
    sprite->rotation[2] = angle;
}

void Layout_setRotation(Layout *self, f32 angle)
{
    for (s32 i = 0; i < self->file->pictureCount; i++)
        Layout_setPictureRotation(self, i, angle);
}

void Layout_setPicturePivot(Layout *self, s32 picture, f32 x, f32 y)
{
    Sprite *sprite = spriteOf(self, picture);
    sprite->pivotX = x;
    sprite->pivotY = y;
}

void Layout_setPivot(Layout *self, f32 x, f32 y)
{
    for (s32 i = 0; i < self->file->pictureCount; i++)
        Layout_setPicturePivot(self, i, x, y);
}

void Layout_setPictureGrowPoint(Layout *self, s32 picture, f32 x, f32 y)
{
    Sprite *sprite = spriteOf(self, picture);
    sprite->growX = x;
    sprite->growY = y;
}

void Layout_setGrowPoint(Layout *self, f32 x, f32 y)
{
    for (s32 i = 0; i < self->file->pictureCount; i++)
        Layout_setPictureGrowPoint(self, i, x, y);
}

void Layout_setPriority(Layout *self, s32 priority)
{
    for (s32 i = 0; i < self->file->pictureCount; i++)
        Layout_setPicturePriority(self, i, priority);
}

void Layout_setPicturePriority(Layout *self, s32 picture, s32 priority)
{
    Sprite_setPriority(spriteOf(self, picture), priority, 1);
}

const LayoutFile *Layout_getFile(Layout *self)
{
    return self->file;
}

s32 Layout_findPicture(Layout *self, const char *name)
{
    const char *entry = (const char *)self->file + 0x10;
    for (s32 i = 0; i < self->file->pictureCount; i++, entry += sizeof(LayoutPicture)) {
        if (strncmp(entry, name, strlen(entry)) == 0 && strlen(entry) == strlen(name))
            return i;
    }
    return -1;
}

s32 Layout_findPictureOrFirst(Layout *self, const char *name)
{
    s32 picture = Layout_findPicture(self, name);
    return picture < 0 ? 0 : picture;
}

/* The pictures lie behind the 0x10 bytes at the start of the file. */
LayoutPicture *Layout_getPicture(Layout *self, s32 picture)
{
    /* matching device: as a variable, the distance is added before that of the picture. */
    s32 head = 0x10;
    return (LayoutPicture *)((u32)self->file + head + picture * sizeof(LayoutPicture));
}

LayoutPicture *Layout_getPictureByName(Layout *self, const char *name)
{
    return Layout_getPicture(self, Layout_findPictureOrFirst(self, name));
}

Sprite *Layout_getSprite(Layout *self, s32 picture)
{
    return spriteOf(self, picture);
}

void Layout_setOffset(Layout *self, f32 x, f32 y)
{
    for (s32 i = 0; i < self->file->pictureCount; i++)
        Layout_setPictureOffset(self, i, x, y);
}

void Layout_setPictureOffset(Layout *self, s32 picture, f32 x, f32 y)
{
    Layout_getPicture(self, picture);
    LayoutPicture *entry = Layout_getPicture(self, picture);
    Sprite_setRect(spriteOf(self, picture), entry->left + entry->offsetX + x, entry->top + entry->offsetY + y,
                   entry->right + entry->offsetX + x, entry->bottom + entry->offsetY + y);
}

void Layout_setRect(Layout *self, f32 left, f32 top, f32 right, f32 bottom)
{
    for (s32 i = 0; i < self->file->pictureCount; i++)
        Layout_setPictureRect(self, i, left, top, right, bottom);
}

void Layout_setPictureRect(Layout *self, s32 picture, f32 left, f32 top, f32 right, f32 bottom)
{
    Layout_getPicture(self, picture);
    Sprite_setRect(spriteOf(self, picture), left, top, right, bottom);
}

void Layout_setPictureTexturePart(Layout *self, s32 picture, f32 left, f32 top, f32 right, f32 bottom)
{
    Sprite *sprite = spriteOf(self, picture);
    sprite->left = left;
    sprite->top = top;
    sprite->right = right;
    sprite->bottom = bottom;
}

void Layout_setFrame(Layout *self, f32 frame)
{
    Layout_setPlaceFrame(self, frame);
    Layout_setOpacityFrame(self, frame);
    Layout_setTextureFrame(self, frame);
    Layout_setScaleFrame(self, frame, 1.0f, 1.0f);
}

void Layout_setPictureFrame(Layout *self, s32 picture, f32 frame)
{
    Layout_setPicturePlaceFrame(self, picture, frame);
    Layout_setPictureOpacityFrame(self, picture, frame);
    Layout_setPictureTextureFrame(self, picture, frame);
    Layout_setPictureScaleFrame(self, picture, frame, 1.0f, 1.0f);
}

/* Whether at least one picture has keys for this. */
b8 Layout_hasPlaceKeys(Layout *self)
{
    for (s32 i = 0; i < self->file->pictureCount; i++) {
        if (Layout_getPicture(self, i)->placeKeys)
            return true;
    }
    return false;
}

void Layout_setPlaceFrame(Layout *self, f32 frame)
{
    for (s32 i = 0; i < self->file->pictureCount; i++)
        Layout_setPicturePlaceFrame(self, i, frame);
}

f32 Layout_getPictureOffsetX(Layout *self, s32 picture)
{
    return Layout_getPicture(self, picture)->offsetX;
}

f32 Layout_getPictureOffsetY(Layout *self, s32 picture)
{
    return Layout_getPicture(self, picture)->offsetY;
}

/* Whether at least one picture has keys for this. */
b8 Layout_hasOpacityKeys(Layout *self)
{
    for (s32 i = 0; i < self->file->pictureCount; i++) {
        if (Layout_getPicture(self, i)->opacityKeys)
            return true;
    }
    return false;
}

void Layout_setOpacityFrame(Layout *self, f32 frame)
{
    for (s32 i = 0; i < self->file->pictureCount; i++)
        Layout_setPictureOpacityFrame(self, i, frame);
}

/* Whether at least one picture has keys for this. */
b8 Layout_hasTextureKeys(Layout *self)
{
    for (s32 i = 0; i < self->file->pictureCount; i++) {
        if (Layout_getPicture(self, i)->textureKeys)
            return true;
    }
    return false;
}

void Layout_setTextureFrame(Layout *self, f32 frame)
{
    for (s32 i = 0; i < self->file->pictureCount; i++)
        Layout_setPictureTextureFrame(self, i, frame);
}

/* Writes the part of the texture into the file as well. */
void Layout_setPictureTextureFrame(Layout *self, s32 picture, f32 frame)
{
    LayoutPicture *entry = Layout_getPicture(self, picture);
    if (entry->textureKeys) {
        LayoutTextureKey *key = Layout_getTextureKey(self, picture, frame);
        Sprite *sprite = spriteOf(self, picture);
        f32 left = key->left + TEXTURE_EDGE;
        f32 top = key->top + TEXTURE_EDGE;
        f32 right = key->right - TEXTURE_EDGE;
        f32 bottom = key->bottom - TEXTURE_EDGE;
        sprite->left = left;
        sprite->top = top;
        sprite->right = right;
        sprite->bottom = bottom;
        entry->textureLeft = key->left;
        entry->textureTop = key->top;
        entry->textureRight = key->right;
        entry->textureBottom = key->bottom;
    }
}

/* Whether at least one picture has keys for this. */
b8 Layout_hasScaleKeys(Layout *self)
{
    for (s32 i = 0; i < self->file->pictureCount; i++) {
        if (Layout_getPicture(self, i)->scaleKeys)
            return true;
    }
    return false;
}

void Layout_setScaleFrame(Layout *self, f32 frame, f32 x, f32 y)
{
    for (s32 i = 0; i < self->file->pictureCount; i++)
        Layout_setPictureScaleFrame(self, i, frame, x, y);
}

void Layout_setPictureScaleFrame(Layout *self, s32 picture, f32 frame, f32 x, f32 y)
{
    LayoutPicture *entry = Layout_getPicture(self, picture);
    if (entry->scaleKeys) {
        LayoutScaleKey *key = Layout_getScaleKey(self, picture, frame);
        Sprite *sprite = spriteOf(self, picture);
        f32 scaleX = key->x * x;
        f32 scaleY = key->y * y;
        f32 both = 1.0f;
        sprite->scale[0] = scaleX;
        sprite->scale[1] = scaleY;
        sprite->scale[2] = both;
    }
}

void Layout_setPictureScale(Layout *self, s32 picture, f32 x, f32 y)
{
    Sprite *sprite = spriteOf(self, picture);
    sprite->scale[0] = x;
    sprite->scale[1] = y;
    sprite->scale[2] = 1.0f;
}

void Layout_showPart(Layout *self, s32 mode, f32 amount)
{
    for (s32 i = 0; i < self->file->pictureCount; i++)
        Layout_showPicturePart(self, i, mode, amount);
}

void Layout_showPicturePart(Layout *self, s32 picture, s32 mode, f32 amount)
{
    LayoutPicture *entry = Layout_getPicture(self, picture);
    f32 left = entry->left + entry->offsetX;
    f32 top = entry->top + entry->offsetY;
    f32 right = entry->right + entry->offsetX;
    f32 bottom = entry->bottom + entry->offsetY;
    f32 textureLeft = entry->textureLeft + TEXTURE_EDGE;
    f32 textureTop = entry->textureTop + TEXTURE_EDGE;
    f32 textureRight = entry->textureRight - TEXTURE_EDGE;
    f32 textureBottom = entry->textureBottom - TEXTURE_EDGE;
    if (!mode) {
        f32 hidden = 1.0f - amount;
        Sprite_setRect(spriteOf(self, picture), left, top + (bottom - top) * hidden, right, bottom);
        Sprite *sprite = spriteOf(self, picture);
        sprite->left = textureLeft;
        sprite->top = textureTop + (textureBottom - textureTop) * hidden;
        sprite->right = textureRight;
        sprite->bottom = textureBottom;
    }
}

void Layout_stretchHeight(Layout *self, f32 progress, f32 scale)
{
    for (s32 i = 0; i < self->file->pictureCount; i++)
        Layout_stretchPictureHeight(self, i, progress, scale);
}

/* Layout_stretchPictureHeight is in src/m2c/0038/Layout_stretchPictureHeight.c. */

/* -------------------------------------------------------------------------------------------------------------- the wipe */

void wipe_reset()
{
    wipe_state.stage = WIPE_OFF;
}

void wipe_stop()
{
    wipe_state.stage = WIPE_OFF;
}

s32 wipe_getState()
{
    return wipe_state.stage;
}

b8 wipe_isAtEnd()
{
    return wipe_state.stage == WIPE_AT_END;
}

/*
 * Called once per frame. True when no wipe runs any more. When the time is over, the ordinary fade of the picture takes over
 * with black at once (screenFade_toBlack).
 */
s32 wipe_update()
{
    s32 stage = wipe_state.stage;
    if (stage == WIPE_OFF)
        return true;
    if (stage == WIPE_AT_END) {
        wipe_state.stage = WIPE_BEHIND_END;
    } else if (stage == WIPE_BEHIND_END) {
        wipe_stop();
        return true;
    }
    WipeState *state = &wipe_state;
    f32 elapsed = wipe_time - state->start;
    state->elapsed = (s32)elapsed;
    if (state->length < elapsed) {
        screenFade_toBlack(0.0f);
        if (state->stage < WIPE_AT_END)
            state->stage = WIPE_AT_END;
        return true;
    }
    return false;
}

void wipe_draw()
{
    if (wipe_state.stage != WIPE_OFF)
        wipe_drawFrame();
}

void SceneWipe_construct()
{
}

/* Empty: the owner calls it when it goes back to its first state. */
void SceneWipe_clear()
{
}

/* Empty; screenFade_stopWipe calls it. Probably what had to be done when the picture opens again. */
void SceneWipe_stop()
{
}

/* A wipe of two seconds, of a random kind. */
void SceneWipe_start()
{
    wipe_time = 0;
    wipe_start(secondsToFrames(1.9999999f), 0);
}

/* Whether the wipe is still running. */
s32 SceneWipe_update()
{
    if (!wipe_update())
        wipe_time++;
    return wipe_getState() == WIPE_RUNNING;
}

void WipeState_construct()
{
}

}
