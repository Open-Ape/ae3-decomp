#include "common.h"
#include "m2c_macros.h"
void studioKeeper_playSound();
s32 sound_play();
void *MenuKeys_get(void *, s32);
s32 Layout_findPictureOrFirst();
void Layout_setPictureFrame(s32, s32, f32);
void SoundMenu_showPage();
s32 SoundMenu_getSound();
extern s32 D_006496FC;
extern M2C_UNK menuKeys;
extern s32 D_006A5AA8;
typedef struct { s128 a,b; } Name;
extern Name D_006CBAA0;
extern Name D_006CBAC0;
extern Name D_006CBAE0;
extern Name D_006CBB00;
extern Name D_006CBB20;
extern Name D_006CBB40;
extern M2C_UNK D_006CBB60;
extern M2C_UNK D_006CBB70;

/* Reads the buttons for the list of sound effects: pages, lines and the preview of the selected sound. */
void SoundMenu_update(void *arg0) {
    void *pad = &menuKeys;
    Name key;
    f32 frame;

    s32 temp_s0;
    s32 row;
    s32 column;
    s32 temp_t6;
    s32 mode;
    s32 temp_t7;
    s32 action;
    s32 limit;

    /* matching device: put the first pad argument in a0. */
    register void *first asm("a0") = pad;
    /* matching device: load the direction after forming the pad address. */
    __asm__("" : "+r"(first));
    if ((s32)MenuKeys_get(first, 0) == 3) {
        temp_t6 = M2C_FIELD(arg0, s32 *, 8);
        if (temp_t6 != 1) {
            M2C_FIELD(arg0, s32 *, 0x10) = 0;
            M2C_FIELD(arg0, s32 *, 8) = (s32) (temp_t6 - 1);
            M2C_FIELD(arg0, s32 *, 0x14) = 0;
            SoundMenu_showPage(arg0, 0);
            key = D_006CBAA0;
            sound_play(&key);
        }
    } else if ((s32)MenuKeys_get(pad, 0) == 4) {
        temp_t7 = M2C_FIELD(arg0, s32 *, 8);
        if (temp_t7 != 3) {
            M2C_FIELD(arg0, s32 *, 0x10) = 0;
            M2C_FIELD(arg0, s32 *, 8) = (s32) (temp_t7 + 1);
            M2C_FIELD(arg0, s32 *, 0x14) = 0;
            SoundMenu_showPage(arg0, 0);
            key = D_006CBAC0;
            sound_play(&key);
        }
    } else if ((s32)MenuKeys_get(pad, 4) == 1) {
        if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
            if (M2C_FIELD(arg0, s32 *, 0x14) != 0) {
                key = D_006CBAE0;
                sound_play(&key);
                M2C_FIELD(arg0, s32 *, 0x14) = (s32) (M2C_FIELD(arg0, s32 *, 0x14) - 1);
                SoundMenu_showPage(arg0, 0);
            }
        } else {
            key = D_006CBB00;
            sound_play(&key);
            M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) - 1);
        }
    } else {
        action = (s32)MenuKeys_get(pad, 4);
        if (action == 2) {
            mode = M2C_FIELD(arg0, s32 *, 8);
            limit = 0;
            switch (mode) {
            case 1:
                /* matching device: retain the first case before fallthrough. */
                while (0) {}
            case 2: limit = 15; break;
            case 3: limit = 30; break;
            }
            column = M2C_FIELD(arg0, s32 *, 0x10);
            if (column >= 7) {
                row = M2C_FIELD(arg0, s32 *, 0x14);
                if ((row + column) >= (limit - 1)) {
                    M2C_FIELD(arg0, s32 *, 0x14) = (s32) ((limit - column) - 1);
                } else {
                    M2C_FIELD(arg0, s32 *, 0x14) = (s32) (row + 1);
                    SoundMenu_showPage(arg0, 0);
                    key = D_006CBB20;
                    sound_play(&key);
                }
            } else if (column >= limit) {
                M2C_FIELD(arg0, s32 *, 0x10) = limit;
            } else {
                M2C_FIELD(arg0, s32 *, 0x10) = (s32) (column + 1);
                key = D_006CBB40;
                sound_play(&key);
            }
        }
    }
    Layout_setPictureFrame(M2C_FIELD(arg0, s32 *, 0), Layout_findPictureOrFirst(M2C_FIELD(arg0, s32 *, 0), &D_006CBB60), M2C_FIELD(arg0, f32 *, 0xC));
    Layout_setPictureFrame(M2C_FIELD(arg0, s32 *, 0), Layout_findPictureOrFirst(M2C_FIELD(arg0, s32 *, 0), &D_006CBB70), M2C_FIELD(arg0, f32 *, 0xC));
    frame = M2C_FIELD(arg0, f32 *, 0xC);
    if (frame >= 24.0f) {
        M2C_FIELD(arg0, f32 *, 0xC) = 0.0f;
    } else {
        M2C_FIELD(arg0, f32 *, 0xC) = (f32) (frame + 1.0f);
    }
    if (D_006496FC & 2) {
        temp_s0 = D_006A5AA8;
        studioKeeper_playSound(temp_s0, SoundMenu_getSound(arg0));
    }
}
