#include "common.h"
#include "m2c_macros.h"
void Layout_setFlags();
void Layout_setOpacity(void **, f32, u8);
void Layout_setFrame(void **, f32);
extern f32 filmEffect_frame;

void FilmEffect_draw(void *arg0) {
    void *temp_s1;

    temp_s1 = arg0 + 0xC;
    if (M2C_FIELD(arg0, u8 *, 0) != 0) {
        Layout_setFlags(*(void ***)((M2C_FIELD(arg0, s32 *, 4) * 4) + temp_s1), 0xC);
        Layout_setOpacity(*(void ***)((M2C_FIELD(arg0, s32 *, 4) * 4) + temp_s1), M2C_FIELD(arg0, f32 *, 8), 0);
        Layout_setFrame(*(void ***)((M2C_FIELD(arg0, s32 *, 4) * 4) + temp_s1), filmEffect_frame);
        if ((M2C_FIELD(**(void ***)((M2C_FIELD(arg0, s32 *, 4) * 4) + temp_s1), f32 *, 8) - 1.0f) <= filmEffect_frame) {
            filmEffect_frame = 0.0f;
        } else {
            filmEffect_frame += 1.0f;
        }
    }
}
