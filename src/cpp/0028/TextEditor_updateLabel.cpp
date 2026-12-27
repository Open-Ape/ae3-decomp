#include "common.h"
#include "screen_layout.h"
#include "name_entry_panel.h"

typedef int v4si __attribute__((vector_size(16)));

struct Vec {
    v4si v;
    Vec(f32 x, f32 y, f32 z, f32 w)
    {
        /* matching device: keep Z and W packed ahead of the XY constants */
#ifdef VERSION_SCPS_15096
        v4si xy;
        s128 zw;
#else
        v4si xy, zw;
#endif
        __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        v = __builtin_mips5900_ppacw((v4si)zw, xy);
    }
    ~Vec() {}
    operator v4si() const { return v; }
};
/* matching device: the place is an object with a destructor, like the size of the letters. */
#define PLACE_VECTOR(x, y) Vec(x, y, 1.0f, 1.0f).v

extern "C" {
s32 SHandle_isAlive(s32) throw();
s32 SHandle_h2p(s32) throw();
void CTask_kill(s32) throw();
const char *TextEditor_getText(Panel *) throw();
s32 text_createUtf8(const char *, const char *) throw();
void TextLabel_setLetterWidth(s32, s32, f32) throw();
void TextLabel_setScale(s32, v4si) throw();
void TextLabel_setStays(s32, s32) throw();
void TextLabel_setInstant(s32, s32) throw();
void TextLabel_setFadesIn(s32, s32) throw();
void TextLabel_setLook(s32, s32) throw();
extern char D_006EEEC0[];
extern u8 language_isEuropean;
}

#ifdef VERSION_SCPS_15096
/* Makes the label that shows the name, one line for each side. */
extern "C" void TextEditor_updateLabel(Panel *self)
{
    f32 y;
    if (SHandle_isAlive(self->label) & 0xFF)
        CTask_kill(SHandle_h2p(self->label));
    self->label = text_createUtf8(D_006EEEC0, TextEditor_getText(self));
    y = (1.0f - (f32)self->side) * 20.0f + 54.0f;
    PLACE_TEXT_WITH(PLACE_VECTOR, SHandle_h2p(self->label), 87.0f, y);
    TextLabel_setScale(SHandle_h2p(self->label), Vec(1.0f, 0.9f, 1.0f, 1.0f));
    TextLabel_setStays(SHandle_h2p(self->label), 1);
    TextLabel_setInstant(SHandle_h2p(self->label), 1);
    TextLabel_setFadesIn(SHandle_h2p(self->label), 0);
    TextLabel_setLook(SHandle_h2p(self->label), 0x69);
}
#else
/* Shows the entered text in the field of the on-screen keyboard, by replacing the label; called when the keyboard
 * opens and after every change. */
extern "C" void TextEditor_updateLabel(Panel *self)
{
    f32 x;
    if (SHandle_isAlive(self->label) & 0xFF)
        CTask_kill(SHandle_h2p(self->label));
    x = 54.0f;
    self->label = text_createUtf8(D_006EEEC0, TextEditor_getText(self));
    if (language_isEuropean)
        x = (1.0f - (f32)self->side) * 14.0f + x + 6.0f;
    else
        x = (1.0f - (f32)self->side) * 20.0f + x;
    TextLabel_setLetterWidth(SHandle_h2p(self->label), 32, 0.5f);
    PLACE_TEXT_WITH(PLACE_VECTOR, SHandle_h2p(self->label), self->offset + 87.0f, x);
    TextLabel_setScale(SHandle_h2p(self->label), self->letterSize);
    TextLabel_setStays(SHandle_h2p(self->label), 1);
    TextLabel_setInstant(SHandle_h2p(self->label), 1);
    TextLabel_setFadesIn(SHandle_h2p(self->label), 0);
    TextLabel_setLook(SHandle_h2p(self->label), 0x69);
}
#endif
