#include "m2c_ee_packed.h"
#include "quadword_pair.h"

/* Inferred from the mode tests and position updates. */
struct Display_00125F60 {
    u8 pad[0x20];
    f32 x, y, target;
    s32 mode;
    u8 pad30[4];
    f32 step;
    u8 active, enabled;
};

extern "C" {
extern s32 D_00631A70;
extern QuadwordPair D_006C6270;
extern char D_006C6290[];
s32 SHandle_isAlive(s32);
s32 SHandle_h2p(s32);
void CTask_kill(void *);
s32 text_create(const char *, const char *, QuadwordPair);
s32 text_createUtf8(const char *, s32);
void TextLabel_setStays(void *, s32);
void TextLabel_setScale(void *, m2c_ee_v4si);
void TextLabel_setScreenPlace(void *, m2c_ee_v4si);
void TextLabel_setSettleFrame(void *, s32);
void TextLabel_setLetterDelay(void *, s32);
}

/* Gives the button help a new running text, or none with mode 0; the key names a text of cinema_text unless the text
 * is given directly. */
extern "C" void ButtonHelp_setText(Display_00125F60 *self, s32 mode, const char *key, u8 simple, f32 y)
{
    self->mode = mode;
    self->y = y * 512.0f;
    self->x = 768.0f;
    self->step = 0.16f;
    /* matching device: load the handle after the position and step stores. */
    if ((u8)SHandle_isAlive(*(volatile s32 *)&D_00631A70))
        CTask_kill((void *)SHandle_h2p(D_00631A70));
    self->active = 0;
    if (mode) {
        if (simple)
            D_00631A70 = text_createUtf8(D_006C6290, (s32)key);
        else {
            QuadwordPair desc = D_006C6270;
            D_00631A70 = text_create(D_006C6290, key, desc);
        }
        TextLabel_setStays((void *)SHandle_h2p(D_00631A70), 1);
        TextLabel_setScale((void *)SHandle_h2p(D_00631A70),
                      (m2c_ee_v4si)m2c_ee_vec4_bits(0.8f, 0.7f, 1, 0));
        TextLabel_setScreenPlace((void *)SHandle_h2p(D_00631A70),
                      (m2c_ee_v4si)m2c_ee_vec4_bits(1.5f, 0, 0, 0));
        TextLabel_setSettleFrame((void *)SHandle_h2p(D_00631A70), 80);
        TextLabel_setLetterDelay((void *)SHandle_h2p(D_00631A70), 3);
        if (mode == 2) {
            if (self->enabled)
                self->active = 1;
            self->target = 32.0f;
        } else if (mode == 1) {
            self->target = 372.0f;
        }
    }
}
