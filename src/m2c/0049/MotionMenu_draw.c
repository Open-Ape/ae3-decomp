#include "common.h"
#include "m2c_macros.h"

s32 FilmList_isSetUnlocked(s32, s32);
void Layout_setFlags(s32, s32);
void Layout_clearPictureFlags(s32, s32, u32);
void Layout_setPictureOffset(s32, s32, f32, f32);
void Layout_setPictureFrame(s32, s32, f32);
void Layout_setPicturePlaceFrame(s32, s32, f32);
void Layout_setPictureOpacityFrame(s32, s32, f32);
void Layout_setPictureTextureFrame(s32, s32, f32);
void Layout_setPictureScaleFrame(s32, s32, f32, f32, f32);
extern s32 D_006A5AAC;
extern s32 D_006A5BA8[];

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 pad3C[6];
    s32 unk54;
    s32 unk58;
    s32 unk5C;
} Obj;

/* Shows the menu for its present choice, page and row; the second argument from 0 to 1 slides it out to the side. */
void MotionMenu_draw(Obj *arg0, f32 fparg0) {
    s32 v;
    f32 x;

    Layout_setFlags(arg0->unk0, 8);
    if (arg0->unk54 == 0) {
        if (arg0->unk30 == 0) {
            Layout_setPictureTextureFrame(arg0->unk0, arg0->unk4, 1.0f);
            Layout_setPictureTextureFrame(arg0->unk0, arg0->unk8, 0.0f);
            Layout_setPicturePlaceFrame(arg0->unk0, arg0->unk18, 0.0f);
        } else {
            Layout_setPictureTextureFrame(arg0->unk0, arg0->unk4, 0.0f);
            Layout_setPictureTextureFrame(arg0->unk0, arg0->unk8, 1.0f);
            Layout_setPicturePlaceFrame(arg0->unk0, arg0->unk18, 1.0f);
        }
        Layout_setPictureOpacityFrame(arg0->unk0, arg0->unk24, 0.0f);
        Layout_setPictureOpacityFrame(arg0->unk0, arg0->unk28, 0.0f);
        Layout_setPicturePlaceFrame(arg0->unk0, arg0->unkC, (f32) arg0->unk34);
        Layout_setPictureScaleFrame(arg0->unk0, arg0->unk10, (f32) arg0->unk34, 1.0f, 1.0f);
        if (arg0->unk34 < 5) {
            arg0->unk34 = 0;
        } else {
            arg0->unk34 = arg0->unk34 - 4;
        }
        Layout_setPictureFrame(arg0->unk0, arg0->unk2C, 0.0f);
        Layout_clearPictureFlags(arg0->unk0, arg0->unk1C, 8);
        Layout_clearPictureFlags(arg0->unk0, arg0->unk20, 8);
    } else {
        Layout_setPicturePlaceFrame(arg0->unk0, arg0->unkC, (f32) arg0->unk34);
        Layout_setPictureScaleFrame(arg0->unk0, arg0->unk10, (f32) arg0->unk34, 1.0f, 1.0f);
        if (arg0->unk34 >= 0x1A) {
            arg0->unk34 = 0x1E;
        } else {
            arg0->unk34 = arg0->unk34 + 4;
        }
        Layout_setPictureTextureFrame(arg0->unk0, arg0->unk4, 0.0f);
        Layout_setPictureTextureFrame(arg0->unk0, arg0->unk8, (f32) D_006A5BA8[arg0->unk58]);
        if (arg0->unk58 == 1) {
            Layout_setPictureOpacityFrame(arg0->unk0, arg0->unk24, 0.0f);
        } else {
            Layout_setPictureOpacityFrame(arg0->unk0, arg0->unk24, 1.0f);
        }
        if (arg0->unk58 == 5) {
            Layout_setPictureOpacityFrame(arg0->unk0, arg0->unk28, 0.0f);
        } else {
            Layout_setPictureOpacityFrame(arg0->unk0, arg0->unk28, 1.0f);
        }
        Layout_setPictureScaleFrame(arg0->unk0, arg0->unk24, (f32) arg0->unk38, 1.0f, 1.0f);
        Layout_setPictureScaleFrame(arg0->unk0, arg0->unk28, (f32) arg0->unk38, 1.0f, 1.0f);
        if (arg0->unk38 >= 0x17) {
            arg0->unk38 = 1;
        } else {
            arg0->unk38 = arg0->unk38 + 1;
        }
        if (arg0->unk58 == 1) {
            Layout_clearPictureFlags(arg0->unk0, arg0->unk1C, 8);
        }
        v = FilmList_isSetUnlocked(D_006A5AAC, 0x14) ? 7 : 6;
        if (v == arg0->unk58) {
            Layout_clearPictureFlags(arg0->unk0, arg0->unk20, 8);
        }
        Layout_setPictureFrame(arg0->unk0, arg0->unk2C, 1.0f);
        x = fparg0 * -0.5f;
        Layout_setPictureOffset(arg0->unk0, arg0->unk2C, x, ((f32) arg0->unk5C * 0.062499996f) + -0.12f);
    }
    x = fparg0 * -0.5f;
    Layout_setPictureOffset(arg0->unk0, arg0->unkC, x, 0.0f);
    Layout_setPictureOffset(arg0->unk0, arg0->unk10, x, 0.0f);
    Layout_setPictureOffset(arg0->unk0, arg0->unk14, x, 0.0f);
    Layout_setPictureOffset(arg0->unk0, arg0->unk4, x, 0.0f);
    Layout_setPictureOffset(arg0->unk0, arg0->unk8, x, 0.0f);
    Layout_setPictureOffset(arg0->unk0, arg0->unk18, x, 0.0f);
    Layout_setPictureOffset(arg0->unk0, arg0->unk24, x, 0.0f);
    Layout_setPictureOffset(arg0->unk0, arg0->unk28, x, 0.0f);
    Layout_setPictureOffset(arg0->unk0, arg0->unk1C, x, 0.0f);
    Layout_setPictureOffset(arg0->unk0, arg0->unk20, x, 0.0f);
}
