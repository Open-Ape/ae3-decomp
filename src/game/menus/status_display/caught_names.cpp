/*
 * The names of the monkeys that were just caught: showing, moving and drawing them. The rest of the class is in
 * status_display.cpp. These functions match only with the option -fforce-addr.
 */
#include "game/menus/status_display_internal.h"

/* A monkey was caught: shows its name for 180 frames in the first free line. Without a free line nothing happens. `monkey` is the
 * number of the text "ape_name..." in "monkeytext". */
void CaughtNames_show(CaughtNames *self, s32 monkey)
{
    char key[32];
    s32 line = -1;
    for (s32 i = 0; i < CaughtNames::LINES; ++i) {
        if (!(u8)SHandle_isAlive(caughtNames_texts[i])) {
            line = i;
            break;
        }
    }
    if (line != -1) {
        sprintf(key, "ape_name%d", monkey);
        if (!preference_hide_cockpit) {
            simd::Octaword style;
            style = STYLE("getU");
            caughtNames_texts[line] = text_create("monkeytext", key, style);
            style = STYLE("none");
            TextLabel_setListener(SHandle_h2p(caughtNames_texts[line]), style);
            TextLabel_setStays(SHandle_h2p(caughtNames_texts[line]), 1);
            TextLabel_setScreenPlace(SHandle_h2p(caughtNames_texts[line]), m2c_ee_vec4_bits(0.1f, line * 0.08f + 0.516f, 0, 0));
            TextLabel_setScale(SHandle_h2p(caughtNames_texts[line]), m2c_ee_vec4_bits(0.8f, 0.8f, 1, 1));
        }
        self->framesLeft[line] = 180.0f;
    }
}

/* Every frame: removes the names whose time is over and moves the backgrounds of the others. */
void CaughtNames_update(CaughtNames *self)
{
    for (s32 i = 0; i < CaughtNames::LINES; ++i) {
        if ((u8)SHandle_isAlive(caughtNames_texts[i])) {
            if (self->framesLeft[i]-- <= 0.0f)
                CTask_kill(SHandle_h2p(caughtNames_texts[i]));
            if (self->time[i] >= self->length[i])
                self->time[i] = 0.0f;
            else
                self->time[i] += 1.0f;
        }
    }
}

/* Every frame: draws the background of each line that has a name. The texts draw themselves; they only get the opacity. */
void CaughtNames_draw(CaughtNames *self)
{
    for (s32 i = 0; i < CaughtNames::LINES; i++) {
        if ((u8)SHandle_isAlive(caughtNames_texts[i])) {
            Layout_setFlags(self->layouts[i], SPRITE_DRAWN);
            Layout_setFrame(self->layouts[i], self->time[i]);
            Layout_setOffset(self->layouts[i], 0, (f32)i * 0.08f);
            Layout_setOpacity(self->layouts[i], StatusEnergy_opacity(D_006A3318), 0);
            f32 opacity = StatusEnergy_opacity(D_006A3318);
            TextLabel_setOpacity(SHandle_h2p(caughtNames_texts[i]), opacity);
        }
    }
}
