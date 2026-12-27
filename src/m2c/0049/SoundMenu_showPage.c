#include "m2c_ee_packed.h"
#include "quadword_pair.h"
#include "screen_layout.h"

/* Inferred from the eight handles at 0x18 and the 33-byte name tables. */
typedef struct {
    u8 pad[8];
    s32 page;
    u8 padC[8];
    s32 first;
    s32 handles[8];
} Panel;

s32 FilmList_isSetUnlocked(void *, s32);
void TextLabel_setStays(void *, s32);
u8 TextLabel_mute(void *);
void TextLabel_setInstant(void *, s32);
void TextLabel_setScale(void *, m2c_ee_v4si);
s32 text_create(const char *, const char *, QuadwordPair);
void CTask_kill(void *);
s32 SHandle_h2p(s32);
s32 SHandle_isAlive(s32);
extern void *D_006A5AAC;
extern char D_006CB608[], D_006CBA90[];
extern char D_00633458[][33], D_00633648[][33], D_00633838[][33];
extern QuadwordPair D_006CB9F0, D_006CBA10, D_006CBA30, D_006CBA50, D_006CBA70;

/* Writes the visible eight lines of the current page anew after paging or scrolling, or only removes them when the
 * list closes. */
void SoundMenu_showPage(Panel *panel, u8 clear)
{
    QuadwordPair row;
    s32 i, index, count;

    for (i = 0; i < 8; i++) {
        if (SHandle_isAlive(panel->handles[i]) & 0xFF) {
            CTask_kill((void *)SHandle_h2p(panel->handles[i]));
        }
    }
    if (clear)
        return;

    /* matching device: keep the two 15-entry page cases separate. */
    switch (panel->page) {
    case 1: count = 15; break;
    case 2: count = 15; break;
    case 3: count = 30; break;
    default: count = 0; break;
    }
    index = panel->first;
    count -= index;
    if (count >= 8)
        count = 8;

    for (i = 0; i < count; i++) {
        s32 *slot = &panel->handles[i];
        switch (panel->page) {
        case 0:
            return;
        case 1:
            row = D_006CB9F0;
            *slot = text_create(D_006CB608, D_00633458[index], row);
            break;
        case 2:
            row = D_006CBA10;
            *slot = text_create(D_006CB608, D_00633648[index], row);
            break;
        case 3:
            if (panel->first + i >= 25) {
                if (FilmList_isSetUnlocked(D_006A5AAC, 20)) {
                    row = D_006CBA30;
                    *slot = text_create(D_006CB608, D_00633838[index], row);
                } else {
                    row = D_006CBA50;
                    *slot = text_create(D_006CB608, D_006CBA90, row);
                }
            } else {
                row = D_006CBA70;
                *slot = text_create(D_006CB608, D_00633838[index], row);
            }
            break;
        }
        index++;
        TextLabel_setStays((void *)SHandle_h2p(*slot), 1);
        TextLabel_mute((void *)SHandle_h2p(*slot));
        TextLabel_setInstant((void *)SHandle_h2p(*slot), 1);
        PLACE_LABEL(SHandle_h2p(*slot), m2c_ee_vec4_bits(48.0f, i * 28 + 164, 1.0f, 1.0f));
        TextLabel_setScale((void *)SHandle_h2p(*slot),
                      (m2c_ee_v4si)m2c_ee_vec4_bits(0.5f, 0.48f, 1.0f, 0.0f));
    }
}
