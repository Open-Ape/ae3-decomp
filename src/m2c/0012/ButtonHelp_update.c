#include "common.h"
#include "m2c_macros.h"

void ButtonHelp_updateText(void *);
void Layout_setFlags(s32, s32);
void Layout_clearPictureFlags(s32, s32, u32);
s32 Layout_findPictureOrFirst(s32, char *);
void Layout_setFrame(s32, f32);
void Layout_setPictureTextureFrame(s32, s32, f32);
extern char D_006C6108[];
extern char D_006C6118[];
extern char D_006C6128[];
extern char D_006C6138[];
extern char D_006C6148[];
extern char D_006C6158[];
extern char D_006C6168[];
extern char D_006C6178[];
extern char D_006C6188[];
extern char D_006C6198[];
extern char D_006C61A8[];

typedef struct {
    s32 unk0;
    s32 unk4;
    f32 unk8;
} Pad;
extern Pad pads_states;

typedef struct {
    f32 unk0;
    f32 unk4;
    s32 unk8;
    u32 unkC;
    u32 unk10;
    u32 unk14;
    f32 unk18;
    f32 unk1C;
} Obj;

static inline s32 PadHeld(Pad *pad, s32 mask) {
    return pad->unk0 & mask;
}

/* Runs the button help in every picture: shows the buttons of the chosen kind, slides them out and in when the kind
 * changes, moves the text line. */
void ButtonHelp_update(Obj *arg0) {
    Pad *pad = &pads_states;

    if (!PadHeld(pad, 0x400) && !PadHeld(pad, 0x10) && !(pad->unk8 <= -0.4f)) {
        arg0->unk0 = 1.0f;
    }
    if (!PadHeld(pad, 0x2000) && !PadHeld(pad, 0x20) && !(pad->unk8 >= 0.4f)) {
        arg0->unk4 = 1.0f;
    }
    if (arg0->unk10 != 8) {
        Layout_setFlags(arg0->unk8, 8);
        Layout_setFrame(arg0->unk8, arg0->unk18);
        switch (arg0->unk10) {
        case 1:
            Layout_clearPictureFlags(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6108), 8);
            Layout_clearPictureFlags(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6118), 8);
            Layout_clearPictureFlags(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6128), 8);
            Layout_clearPictureFlags(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6138), 8);
        case 0:
            Layout_clearPictureFlags(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6148), 8);
            Layout_clearPictureFlags(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6158), 8);
            Layout_clearPictureFlags(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6168), 8);
            break;
        case 2:
            Layout_clearPictureFlags(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6178), 8);
            Layout_clearPictureFlags(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6188), 8);
            Layout_clearPictureFlags(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6198), 8);
            Layout_clearPictureFlags(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C61A8), 8);
            Layout_clearPictureFlags(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6148), 8);
            Layout_clearPictureFlags(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6158), 8);
            Layout_clearPictureFlags(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6168), 8);
            break;
        case 3:
            Layout_clearPictureFlags(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6108), 8);
            Layout_clearPictureFlags(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6118), 8);
            Layout_clearPictureFlags(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6128), 8);
            Layout_clearPictureFlags(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6138), 8);
            Layout_clearPictureFlags(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6178), 8);
            Layout_clearPictureFlags(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6188), 8);
            Layout_clearPictureFlags(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6198), 8);
            Layout_clearPictureFlags(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C61A8), 8);
            Layout_setPictureTextureFrame(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6148), 0.0f);
            Layout_setPictureTextureFrame(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6168), 0.0f);
            break;
        case 4:
            Layout_setPictureTextureFrame(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6148), 0.0f);
            Layout_setPictureTextureFrame(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6168), 0.0f);
            break;
        case 5:
            Layout_setPictureTextureFrame(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6148), 0.0f);
            Layout_setPictureTextureFrame(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6168), 1.0f);
            break;
        case 6:
            Layout_setPictureTextureFrame(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6148), 0.0f);
            Layout_setPictureTextureFrame(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6168), 0.0f);
            Layout_clearPictureFlags(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6108), 8);
            Layout_clearPictureFlags(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6118), 8);
            Layout_clearPictureFlags(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6128), 8);
            Layout_clearPictureFlags(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6138), 8);
            break;
        case 7:
            Layout_setPictureTextureFrame(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6148), 1.0f);
            Layout_setPictureTextureFrame(arg0->unk8, Layout_findPictureOrFirst(arg0->unk8, D_006C6168), 1.0f);
            break;
        }
    }
    switch (arg0->unkC) {
    case 0:
    case 2:
    case 4:
        if (arg0->unk10 != arg0->unk14) {
            arg0->unkC = 3;
        }
        break;
    case 1:
        if (arg0->unk1C <= arg0->unk18) {
            arg0->unk18 = arg0->unk1C;
        } else {
            arg0->unk18 = arg0->unk18 + 4.0f;
        }
        if (arg0->unk1C <= arg0->unk18) {
            if (arg0->unk10 == arg0->unk14) {
                arg0->unkC = 2;
            } else {
                arg0->unkC = 3;
            }
        }
        break;
    case 3:
        if (arg0->unk18 <= 0.0f) {
            arg0->unk18 = 0.0f;
        } else {
            arg0->unk18 = arg0->unk18 - 5.0f;
        }
        if (arg0->unk18 <= 0.0f) {
            if (arg0->unk14 != 8) {
                arg0->unkC = 1;
            }
            arg0->unk10 = arg0->unk14;
        }
        break;
    }
    ButtonHelp_updateText(arg0);
}
