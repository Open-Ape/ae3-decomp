#include "common.h"
#include "m2c_macros.h"
#include "game/entity/ButtonEntity.h"

f64 fptodp(f32);
void drawDebugTextAt(s128, const char *, ...);
f32 Timer_get(f32 *);
char *PathMotion_getPosition(char *);
extern const char D_00716C00[];
extern const char D_00716C08[];
extern const char D_00716C98[];

void ButtonEntity_draw(ButtonEntity *arg0)
{
    const char *label;
    s128 position;
    char *text;
    void *self = arg0;
    void *first = &arg0->name.lo;
    void *fourth = self + 0x290;
    void *second;
    void *third;
    f64 value;
    f64 frames;

    __asm__("" : "+r"(self)); /* matching device: separate the two object bases. */
    second = &arg0->settings.model;
    third = &arg0->animationOn;
    text = (char *)arg0->motion;
    __asm__("" : "+r"(text)); /* matching device: stage the pointer before the null test. */
    if (text != NULL) {
        PathMotion_getPosition(text);
    }
    position = M2C_FIELD(self, s128 *, 0x30);
    if (M2C_FIELD(self, u8 *, 0x254) == 0) {
        label = D_00716C00;
    } else {
        label = D_00716C98;
    }
    value = fptodp(Timer_get(self + 0x468));
    frames = fptodp(Timer_get(self + 0x464) * 30.0f);
    drawDebugTextAt(position, D_00716C08, first, second, third, fourth, label,
                  fptodp(M2C_FIELD(self, f32 *, 0x2B4)), (s32)M2C_FIELD(self, u8 *, 0x128), value, frames);
}
