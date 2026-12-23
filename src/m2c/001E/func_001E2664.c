#include "text_letter.h"

unsigned long func_003B11D0(s32, s32, s32, s32, f32);

void func_001E2664(LetterSprite *sprite, s32 red, s32 green, s32 blue, s32 alpha, f32 q) {
    sprite->color = func_003B11D0(red, green, blue, alpha, q);
}
