#include "common.h"
#include "m2c_macros.h"

extern f32 game_pictureTime;
extern u8 D_006999A0;
extern f32 D_006999A4;

/* Fades all guide signs out while something hides them and in again otherwise, half a second for each; called once a
 * frame. */
void guide_updateOpacity(void) {
    f32 temp_f1;
    f32 temp_f1_2;

    if (D_006999A0 != 0) {
        temp_f1 = D_006999A4 - (2.0f * game_pictureTime);
        D_006999A4 = temp_f1;
        if (temp_f1 < 0.0f) {
            D_006999A4 = 0.0f;
        }
        D_006999A0 = 0;
        return;
    }
    temp_f1_2 = D_006999A4 + (2.0f * game_pictureTime);
    D_006999A4 = temp_f1_2;
    if (temp_f1_2 > 1.0f) {
        D_006999A4 = 1.0f;
    }
}
