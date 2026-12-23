#include "text_letter.h"

void *func_001EC440(s32);
void func_001EAE70(void *, s32);
void *func_001DE4FC(void);
void func_001E2664(LetterSprite *, s32, s32, s32, s32, f32);
s32 func_001EB0D8(void *, LetterSprite *);

/* The sprites of a frame; there is room for 1000. */
typedef struct {
    LetterSprite *sprites;
    u32 count;
} SpriteList;

#ifndef VERSION_SCPS_15096 /* the Japanese version is in src/jp/001E/text_entry_create.cpp */
/* Adds an empty sprite for a letter. */
LetterSprite *func_001E2750(SpriteList *self, s32 id) {
    s32 code;
    void *found;
    void *font;
    u32 count;
    LetterSprite *sprite;
    LetterSprite *result;

    code = id & 0xFFFF;
    found = func_001EC440(code);
    font = found;
    if (found != NULL) {
        if ((u32) (id - 0x2000) < 0x10FFU) {
            func_001EAE70(found, id);
        }
    } else {
        func_001DE4FC();
        u32 isPicture = (u32)(code - 0xFFEB) < 4U;
        if ((u8)isPicture) {
            font = func_001EC440(0x20);
        }
    }
    count = self->count;
    result = NULL;
    if ((count < 1000U) && (font != NULL)) {
        sprite = &self->sprites[count];
        sprite->width = 16.0f;
        sprite->effect = 2;
        sprite->code = id;
        sprite->font = font;
        sprite->centred = 0;
        sprite->x = 0;
        sprite->height = 16.0f;
        sprite->y = 0;
        sprite->z = 0;
        func_001E2664(sprite, 0x80, 0x80, 0x80, 0x80, 1.0f);
        sprite->scaleY = 1.0f;
        sprite->field0C = 0;
        sprite->scaleX = 1.0f;
        func_001EB0D8(sprite->font, sprite);
        result = sprite;
        self->count = self->count + 1;
    }
    return result;
}
#endif
