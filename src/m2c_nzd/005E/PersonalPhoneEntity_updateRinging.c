/* matching device: -mno-check-zero-division omits the divide trap on the period. */
#include "common.h"
#include "game/entity/PersonalPhoneEntity.h"

typedef struct { s128 a, b; } Name;
s32 sound_playAt(const Name *, s128, s32, s32, u8, s32, u8, f32);
extern f32 game_pictureTime;
extern const s32 D_006999C8, D_006999CC, D_006999D0;
extern f32 D_006999D4;
extern const Name D_0071A490;

/* Lets the open telephone ring twice per period and shake, until the player has taken the call once. */
void PersonalPhoneEntity_updateRinging(PersonalPhoneEntity *self)
{
    if (!self->f510) {
        if (self->f511) {
            s32 count = self->f514 + 1;
            s32 pos = count % D_006999C8;
            self->f514 = count;
            if (pos == D_006999CC || pos == D_006999D0) {
                Name key;
                s128 lo = D_0071A490.a;
                s128 hi = D_0071A490.b;
                self->f520 = game_pictureTime * D_006999D4;
                /* matching device: store the timer before either half of the key. */
                __asm__("" : "+r"(lo), "+r"(hi) : "m"(self->f520));
                key.a = lo;
                key.b = hi;
                sound_playAt(&key, self->position, 64, 64, 0, 0, 0, 1.0f);
            }
            self->f511 = 0;
        } else {
            self->f514 = 0;
            self->f520 = 0.0f;
        }
    }
}
