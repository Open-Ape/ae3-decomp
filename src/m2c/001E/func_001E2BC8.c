#include "text_letter.h"

u8 *func_001EA804(void);
unsigned long func_003B11D0(s32, s32, s32, s32, f32);
char *strcpy(char *, const char *);

/* Sets the defaults. The two versions differ in the order of the stores and in the shift. */
#ifdef VERSION_SCPS_15096
void func_001E2BC8(LetterStyle *arg)
{
    LetterStyle *item = arg;
    f32 one = 1.0f;
    f32 pos = -250.0f;
    f32 zero = 0.0f;
    f32 size = 32.0f;

    item->height = size;
    item->growY = zero;
    item->column = 0;
    item->x = pos;
    arg->y = pos;
    item->growX = zero;
    item->width = size;
    item->color = func_003B11D0(0x80, 0x80, 0x80, 0x80, one);
    strcpy(item->font, (const char *)func_001EA804());

    item->fadeInStep = 8;
    item->scaleY = one;
    item->scaleX = one;
    item->mode = 3;
    item->fadeInLimit = 0xFF;
    item->blinks = 0;
    item->colored = 1;
    item->entrance = 0;
    item->effect = 2;
    item->fadeIn = 0;
    item->visible = 1;
    item->fadeStep = 0x10;
    item->motion = 0;
    item->q = 0xFF;
    item->alpha = 0xFF;
    item->blue = 0xFF;
    item->green = 0xFF;
    item->red = 0xFF;
    item->fadeStart = 0;
    item->delay = 0;
}
#else
void func_001E2BC8(LetterStyle *arg)
{
    LetterStyle *item = arg;
    f32 zero = 0.0f;
    f32 one = 1.0f;

    item->growY = zero;
    item->growX = zero;
    item->column = 0;
    item->x = -250.0f;
    arg->y = -250.0f;
    item->height = 32.0f;
    item->width = 32.0f;
    item->color = func_003B11D0(0x80, 0x80, 0x80, 0x80, one);
    strcpy(item->font, (const char *)func_001EA804());

    item->fadeInStep = 8;
    item->shift = zero;
    item->scaleY = one;
    item->scaleX = one;
    item->mode = 3;
    item->colored = 1;
    item->entrance = 0;
    item->effect = 2;
    item->fadeIn = 0;
    item->visible = 1;
    item->fadeStep = 0x10;
    item->fadeInLimit = 0xFF;
    item->motion = 0;
    item->q = 0xFF;
    item->alpha = 0xFF;
    item->blue = 0xFF;
    item->green = 0xFF;
    item->red = 0xFF;
    item->fadeStart = 0;
    item->delay = 0;
    item->blinks = 0;
}
#endif
