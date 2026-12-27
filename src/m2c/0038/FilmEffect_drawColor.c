#include "common.h"
#include "m2c_macros.h"
s32 spriteLayers_addTexture();
s32 spriteLayers_findTexture();
void *spriteLayers_newSprite();
void Sprite_setRect(void *, f32, f32, f32, f32);
void Sprite_setTexture(void *, s32, s32, s32);
void Sprite_setPriority();
extern M2C_UNK D_0071E128;
extern void *filmEffect_sprite;

void FilmEffect_drawColor(void *arg0, s32 arg1, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3) {
    f32 zero = 0.0f, one = 1.0f;
    s32 temp_s0;
    s32 temp_t7;
    void *temp_v0;

    spriteLayers_addTexture(0x20, &D_0071E128);
    temp_s0 = spriteLayers_findTexture(0x20, &D_0071E128);
    temp_v0 = spriteLayers_newSprite(0x20);
    filmEffect_sprite = temp_v0;
    Sprite_setTexture(temp_v0, temp_s0, -1, -1);
    Sprite_setPriority(filmEffect_sprite, 0, 1);
    M2C_FIELD(filmEffect_sprite, s8 *, 0x85) = 6;
    M2C_FIELD(filmEffect_sprite, s8 *, 0x84) = arg1;
    M2C_FIELD(filmEffect_sprite, f32 *, 0x44) = 0.5f;
    M2C_FIELD(filmEffect_sprite, f32 *, 0x48) = 0.5f;
    M2C_FIELD(filmEffect_sprite, f32 *, 0x58) = 0.5f;
    M2C_FIELD(filmEffect_sprite, f32 *, 0x5C) = 0.5f;
    temp_t7 = (s8) (s32) (fparg0 * 127.0f);
    temp_t7 += ((s8) (s32) (fparg1 * 127.0f) << 8);
    temp_t7 += ((s8) (s32) (fparg2 * 127.0f) << 0x10);
    temp_t7 += ((s32) (fparg3 * 127.0f) << 0x18);
    M2C_FIELD(filmEffect_sprite, s32 *, 0x74) = temp_t7;
    M2C_FIELD(filmEffect_sprite, s32 *, 0x78) = temp_t7;
    M2C_FIELD(filmEffect_sprite, s32 *, 0x7C) = temp_t7;
    M2C_FIELD(filmEffect_sprite, s32 *, 0x80) = temp_t7;
    Sprite_setRect(filmEffect_sprite, zero, zero, one, one);
    M2C_FIELD(filmEffect_sprite, f32 *, 0x64) = zero;
    M2C_FIELD(filmEffect_sprite, f32 *, 0x68) = zero;
    M2C_FIELD(filmEffect_sprite, f32 *, 0x6C) = one;
    M2C_FIELD(filmEffect_sprite, f32 *, 0x70) = one;
    M2C_FIELD(filmEffect_sprite, s32 *, 4) = (s32) (M2C_FIELD(filmEffect_sprite, s32 *, 4) | 2);
}
