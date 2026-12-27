#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"
#include "screen_layout.h"

typedef struct { s128 a, b; } Name;

void TextLabel_setEffect();
void TextLabel_setShowsNextPage();
void TextLabel_followVoice();
void TextLabel_setListener();
s32 TextLabel_hasEnded();
u8 TextLabel_mute();
s32 text_create();
void CTask_kill();
s32 screenFade_isBusy();
void screenFade_toBlack(f32);
void screenFade_fromBlack(f32);
void softenScreen();
void Puppet_show();
M2C_UNK Puppet_applyMotions();
s32 Puppet_setMotion(void *, void *, s32, s32, f32);
f32 Puppet_getMotionLength();
void mgsCodecScreen_placePuppet();
s32 mgsCodecScreen_playStartMotion();
s32 mgsCodecScreen_playEndMotion();
M2C_UNK mgsCodecScreen_playTalkMotion();
void mgsCodecScreen_drawCall();
void mgsCodecScreen_resetTalkCrop();
s32 mgsCodecScreen_openTalkCrop();
s32 mgsCodecScreen_closeTalkCrop();
void mgsCodecScreen_drawTalkCrop();
void mgsCodecScreen_resetFrequency();
s32 mgsCodecScreen_openFrequency();
s32 mgsCodecScreen_closeFrequency();
void mgsCodecScreen_drawFrequency();
void mgsCodecScreen_resetMain();
s32 mgsCodecScreen_openMain();
s32 mgsCodecScreen_closeMain();
void mgsCodecScreen_drawMain();
M2C_UNK mgsCodecScreen_updatePeakMeter();
void mgsCodecScreen_drawSnakeFace();
void mgsCodecScreen_drawDocFace();
void mgsCodecScreen_drawCampbellFace();
void Octaword_fromText(void *, const void *);
s32 sound_play(const Name *);
M2C_UNK sound_stop();
s32 SHandle_h2p(s32);
s32 SHandle_isAlive(s32);
void *MenuKeys_get(void *, s32);
void Layout_setFlags();

extern f32 game_pictureTime;
extern s128 menuKeys;
extern Name D_006FBF60;
extern Name D_006FBF80;
extern Name D_006FBFA0;
extern Name D_006FBFC0;
extern Name D_006FBFE0;
extern M2C_UNK D_006FC000;
extern M2C_UNK D_006FC010;
extern M2C_UNK D_006FC020;
extern M2C_UNK D_006FC038;
extern M2C_UNK D_006FC048;

/* Runs a radio call in each frame: ringing, opening, spoken text, closing and fade-out; the start button probably
 * skips it. */
void mgsCodecScreen_update(void *arg)
{
    Name names[2];
    Name *first;
    f32 remaining;
    f32 timer;
    void *panel;
    void *name;
    void *pad;
    s32 frame;
    s32 handle;
    u16 initial;
    u16 step;
    s32 count, obj;
    s128 v, hi, lo;
    void *key1;
    void *key2;
    void *self;

    initial = M2C_FIELD(arg, u16 *, 0x29C);
    self = arg;
    if ((s16) initial >= 0) {
        pad = &menuKeys;
        if ((u32) (initial - 6) >= 2U) {
            if (MenuKeys_get(pad, 0) == (void *)9) {
                screenFade_toBlack(0.3f);
                M2C_FIELD(self, u16 *, 0x29C) = 6U;
                if (SHandle_isAlive(M2C_FIELD(self, s32 *, 0x2C8)) & 0xFF) {
                    sound_stop(M2C_FIELD(self, s32 *, 0x2C8), 1);
                }
                if (SHandle_isAlive(M2C_FIELD(self, s32 *, 0x60)) & 0xFF) {
                    CTask_kill(SHandle_h2p(M2C_FIELD(self, s32 *, 0x60)));
                }
                Octaword_fromText(&names[0], &D_006FC000);
                sound_play(&names[0]);
            }
        }
        step = M2C_FIELD(self, u16 *, 0x29C);
        switch (step) {
        case 0:
            screenFade_fromBlack(0.3f);
            Layout_setFlags(M2C_FIELD(self, s32 *, 0x268), 8);
            Layout_setFlags(M2C_FIELD(self, s32 *, 0x26C), 8);
            first = &names[0];
            *first = D_006FBF60;
            panel = M2C_FIELD(self, s128 **, 0x298);
            if (Puppet_setMotion(panel, first, 0, 0, 0.0f) != 0) {
                Puppet_applyMotions(panel);
            }
            Puppet_getMotionLength(panel, 0, 0);
            if (!(M2C_FIELD(self, s32 *, 0x2A4) & 4)) {
                Puppet_show(M2C_FIELD(self, s128 **, 0x298), 1);
            }
            mgsCodecScreen_resetMain(M2C_FIELD(self, s32 *, 0x270), self + 0x84);
            mgsCodecScreen_resetFrequency(M2C_FIELD(self, s32 *, 0x274), self + 0x174);
            mgsCodecScreen_resetTalkCrop(M2C_FIELD(self, s32 *, 0x278), self + 0x194);
            M2C_FIELD(self, s16 *, 0x2B2) = 0x34;
            M2C_FIELD(self, s16 *, 0x2B0) = 0x34;
            M2C_FIELD(self, u16 *, 0x29C) += 1;
            break;
        case 1:
            Layout_setFlags(M2C_FIELD(self, s32 *, 0x268), 8);
            Layout_setFlags(M2C_FIELD(self, s32 *, 0x26C), 8);
            if (screenFade_isBusy() == 0) {
                if (M2C_FIELD(self, s32 *, 0x2A4) & 2) {
                    M2C_FIELD(self, u16 *, 0x29C) += 1;
                    M2C_FIELD(self, f32 *, 0x2C0) = 7.0f;
                } else {
                    M2C_FIELD(self, s32 *, 0x2B4) = 0;
                    M2C_FIELD(self, u16 *, 0x29C) = 3;
                }
            }
            break;
        case 2:
            Layout_setFlags(M2C_FIELD(self, s32 *, 0x268), 8);
            Layout_setFlags(M2C_FIELD(self, s32 *, 0x26C), 8);
            timer = M2C_FIELD(self, f32 *, 0x2BC) - game_pictureTime;
            remaining = M2C_FIELD(self, f32 *, 0x2C0) - game_pictureTime;
            M2C_FIELD(self, f32 *, 0x2BC) = timer;
            M2C_FIELD(self, f32 *, 0x2C0) = remaining;
            if (timer < 0.0f) {
                Octaword_fromText(&names[1], &D_006FC010);
                M2C_FIELD(self, s32 *, 0x2C8) = sound_play(&names[1]);
                M2C_FIELD(self, f32 *, 0x2BC) = 4.0f;
            }
            frame = M2C_FIELD(self, s32 *, 0x2A0) + 1;
            M2C_FIELD(self, s32 *, 0x2A0) = frame;
            if (frame & 8) {
                mgsCodecScreen_drawCall(M2C_FIELD(self, s32 *, 0x264), self + 0x64, 0);
            }
            if (M2C_FIELD(self, f32 *, 0x2C0) < 0.0f ||
                MenuKeys_get(pad, 0) == (void *)5 ||
                MenuKeys_get(pad, 0) == (void *)6) {
                M2C_FIELD(self, s32 *, 0x2B4) = 0;
                M2C_FIELD(self, u16 *, 0x29C) += 1;
                if (M2C_FIELD(self, s32 *, 0x2A4) & 4) {
                    M2C_FIELD(self, u16 *, 0x29C) = 8U;
                }
                if (SHandle_isAlive(M2C_FIELD(self, s32 *, 0x2C8)) & 0xFF) {
                    sound_stop(M2C_FIELD(self, s32 *, 0x2C8), 1);
                }
                Octaword_fromText(&names[1], &D_006FC020);
                sound_play(&names[1]);
            }
            break;
        case 3:
            Layout_setFlags(M2C_FIELD(self, s32 *, 0x268), 8);
            Layout_setFlags(M2C_FIELD(self, s32 *, 0x26C), 8);
            mgsCodecScreen_openFrequency(M2C_FIELD(self, s32 *, 0x274), self + 0x174);
            mgsCodecScreen_openTalkCrop(M2C_FIELD(self, s32 *, 0x278), self + 0x194);
            count = mgsCodecScreen_playStartMotion(self);
            count += mgsCodecScreen_openMain(M2C_FIELD(self, s32 *, 0x270), self + 0x84);
            if (count == 2) {
                name = &names[1];
                key2 = self + 0x40;
                M2C_FIELD(self, u16 *, 0x29C) += 1;
                key1 = self + 0x20;
                __builtin_memcpy(&names[1], &D_006FBF80, sizeof(Name));
create_item:
                M2C_FIELD(self, s32 *, 0x2B4) = 0;
                handle = text_create(key1, key2, name);
                M2C_FIELD(self, s32 *, 0x60) = handle;
                if (SHandle_isAlive(handle) & 0xFF) {
                    obj = SHandle_h2p(M2C_FIELD(self, s32 *, 0x60));
                    Octaword_fromText(name, &D_006FC048);
                    TextLabel_setListener(obj, name);
                    TextLabel_setShowsNextPage(SHandle_h2p(M2C_FIELD(self, s32 *, 0x60)), 0);
                    /* matching device: reuse t7 for the packed 280.0f and 1.0f lanes. */
                    register s32 x asm("t7") = 0x438C0000;
                    s32 y = 0x42800000;
                    lo = m2c_ee_ppacw_bits(x, y);
                    /* matching device: reload t7 after packing the lower pair. */
                    register s32 one asm("t7") = 0x3F800000;
                    hi = m2c_ee_ppacw_bits(one, one);
                    v = m2c_ee_ppacw(hi, lo);
                    PLACE_LABEL(SHandle_h2p(M2C_FIELD(self, s32 *, 0x60)), v);
                    TextLabel_followVoice(SHandle_h2p(M2C_FIELD(self, s32 *, 0x60)));
                    TextLabel_mute(SHandle_h2p(M2C_FIELD(self, s32 *, 0x60)));
                    TextLabel_setEffect(SHandle_h2p(M2C_FIELD(self, s32 *, 0x60)), 0);
                }
                Octaword_fromText(name, &D_006FC038);
                sound_play(name);
            }
            break;
        case 4:
            mgsCodecScreen_updatePeakMeter(self);
            if (M2C_FIELD(self, s32 *, 0x2A4) & 4) {
                mgsCodecScreen_drawDocFace(self);
                mgsCodecScreen_drawCampbellFace(self);
            } else {
                mgsCodecScreen_drawSnakeFace(self);
            }
            mgsCodecScreen_drawMain(M2C_FIELD(self, s32 *, 0x270), self + 0x84);
            mgsCodecScreen_drawFrequency(M2C_FIELD(self, s32 *, 0x274), self + 0x174);
            mgsCodecScreen_drawTalkCrop(M2C_FIELD(self, s32 *, 0x278), self + 0x194);
            Layout_setFlags(M2C_FIELD(self, s32 *, 0x268), 8);
            Layout_setFlags(M2C_FIELD(self, s32 *, 0x26C), 8);
            mgsCodecScreen_playTalkMotion(self);
            if (TextLabel_hasEnded(SHandle_h2p(M2C_FIELD(self, s32 *, 0x60))) != 0) {
                M2C_FIELD(self, s32 *, 0x2B4) = 0;
                M2C_FIELD(self, u16 *, 0x29C) += 1;
                CTask_kill(SHandle_h2p(M2C_FIELD(self, s32 *, 0x60)));
                if (M2C_FIELD(self, s32 *, 0x2A4) & 4) {
                    M2C_FIELD(self, u16 *, 0x29C) = 9U;
                }
                Octaword_fromText(&names[1], &D_006FC000);
                sound_play(&names[1]);
            }
            break;
        case 5:
            Layout_setFlags(M2C_FIELD(self, s32 *, 0x268), 8);
            Layout_setFlags(M2C_FIELD(self, s32 *, 0x26C), 8);
            mgsCodecScreen_closeFrequency(M2C_FIELD(self, s32 *, 0x274), self + 0x174);
            mgsCodecScreen_closeTalkCrop(M2C_FIELD(self, s32 *, 0x278), self + 0x194);
            count = mgsCodecScreen_playEndMotion(self);
            count += mgsCodecScreen_closeMain(M2C_FIELD(self, s32 *, 0x270), self + 0x84);
            if (count == 2) {
                screenFade_toBlack(0.3f);
                panel = M2C_FIELD(self, s128 **, 0x298);
                __builtin_memcpy(&names[1], &D_006FBFA0, sizeof(Name));
                if (Puppet_setMotion(panel, &names[1], 0, 0, 0.0f) != 0) {
                    Puppet_applyMotions(panel);
                }
                Puppet_getMotionLength(panel, 0, 0);
                M2C_FIELD(self, u16 *, 0x29C) += 1;
            }
            break;
        case 6:
            Layout_setFlags(M2C_FIELD(self, s32 *, 0x268), 8);
            Layout_setFlags(M2C_FIELD(self, s32 *, 0x26C), 8);
            if (screenFade_isBusy() == 0) {
                M2C_FIELD(self, s32 *, 0x2A4) = (s32) (M2C_FIELD(self, s32 *, 0x2A4) | 1);
                M2C_FIELD(self, u16 *, 0x29C) += 1;
            }
            break;
        case 8:
            Layout_setFlags(M2C_FIELD(self, s32 *, 0x268), 8);
            Layout_setFlags(M2C_FIELD(self, s32 *, 0x26C), 8);
            mgsCodecScreen_openFrequency(M2C_FIELD(self, s32 *, 0x274), self + 0x174);
            mgsCodecScreen_openTalkCrop(M2C_FIELD(self, s32 *, 0x278), self + 0x194);
            if (mgsCodecScreen_openMain(M2C_FIELD(self, s32 *, 0x270), self + 0x84) == 1) {
                name = &names[1];
                key2 = self + 0x40;
                key1 = self + 0x20;
                M2C_FIELD(self, u16 *, 0x29C) = 4U;
                __builtin_memcpy(&names[1], &D_006FBFC0, sizeof(Name));
                goto create_item;
            }
            break;
        case 9:
            Layout_setFlags(M2C_FIELD(self, s32 *, 0x268), 8);
            Layout_setFlags(M2C_FIELD(self, s32 *, 0x26C), 8);
            mgsCodecScreen_closeFrequency(M2C_FIELD(self, s32 *, 0x274), self + 0x174);
            mgsCodecScreen_closeTalkCrop(M2C_FIELD(self, s32 *, 0x278), self + 0x194);
            if (mgsCodecScreen_closeMain(M2C_FIELD(self, s32 *, 0x270), self + 0x84) == 1) {
                screenFade_toBlack(0.3f);
                panel = M2C_FIELD(self, s128 **, 0x298);
                __builtin_memcpy(&names[1], &D_006FBFE0, sizeof(Name));
                if (Puppet_setMotion(panel, &names[1], 0, 0, 0.0f) != 0) {
                    Puppet_applyMotions(panel);
                }
                Puppet_getMotionLength(panel, 0, 0);
                M2C_FIELD(self, u16 *, 0x29C) = 6;
            }
            break;
        }
        mgsCodecScreen_placePuppet(M2C_FIELD(self, s128 **, 0x298));
        softenScreen(0x80);
    }
}
