#include "m2c_ee_packed.h"
#include "quadword_pair.h"
#include "screen_layout.h"

/* Inferred from the six handles at 0x3C and the first visible index at 0x60. */
typedef struct {
    u8 pad[0x3C];
    s32 handles[6];
    u8 pad54[0xC];
    s32 first;
} Panel;

void TextLabel_setStays(void *, s32);
u8 TextLabel_mute(void *);
void TextLabel_setInstant(void *, s32);
void TextLabel_setScale(void *, s128);
s32 text_create(const char *, const char *, QuadwordPair);
void CTask_kill(void *);
s32 SHandle_h2p(s32);
s32 SHandle_isAlive(s32);
extern char D_006C9D40[];
extern char D_00632750[][36], D_00632AF8[][36], D_00632D18[][36], D_00632E18[][36];
extern char D_00632FA8[][36], D_00633080[][36], D_00633308[][36];
extern QuadwordPair D_006CA5E0, D_006CA600, D_006CA620, D_006CA640;
extern QuadwordPair D_006CA660, D_006CA680, D_006CA6A0;

/* Fills the six visible lines of the menu with motion names of one page, starting at the scroll position; page 0 only
 * clears them. */
void MotionMenu_showPage(Panel *panel, s32 page)
{
    QuadwordPair row;

    s32 i, index, count;

    for (i = 0; i < 6; i++) {
        if (SHandle_isAlive(panel->handles[i]) & 0xFF) {
            CTask_kill((void *)SHandle_h2p(panel->handles[i]));
        }
    }
    count = 0;
    switch (page) {
    case 1: count = 26; break;
    case 2: count = 15; break;
    case 3: count = 7; break;
    case 4: count = 11; break;
    case 5: count = 6; break;
    case 6: count = 18; break;
    case 7: count = 8; break;
    }

    index = panel->first;
    count -= index;
    if (count >= 6) {
        count = 6;
    }
    for (i = 0; i < count; i++) {
        switch (page) {
        case 0:
            return;
#define LOAD_ROW(number, names, key) \
        case number: { \
            row = key; \
            s32 *dest = &panel->handles[i]; \
            *dest = text_create(D_006C9D40, names[index], row); \
            break; }
        LOAD_ROW(1, D_00632750, D_006CA5E0);
        LOAD_ROW(2, D_00632AF8, D_006CA600);
        LOAD_ROW(3, D_00632D18, D_006CA620);
        LOAD_ROW(4, D_00632E18, D_006CA640);
        LOAD_ROW(5, D_00632FA8, D_006CA660);
        LOAD_ROW(6, D_00633080, D_006CA680);
        LOAD_ROW(7, D_00633308, D_006CA6A0);
#undef LOAD_ROW
        }
        s32 *slot = &panel->handles[i];
        index++;
        TextLabel_setStays((void *)SHandle_h2p(*slot), 1);
        TextLabel_mute((void *)SHandle_h2p(*slot));
        TextLabel_setInstant((void *)SHandle_h2p(*slot), 1);
        PLACE_LABEL(SHandle_h2p(*slot), m2c_ee_vec4_bits(32.0f, i * 28 + 236, 1.0f, 1.0f));
        TextLabel_setScale((void *)SHandle_h2p(*slot), m2c_ee_vec4_bits(0.5f, 0.48f, 1.0f, 0.0f));
    }
}
