/* matching device: -fno-sched-interblock for instruction scheduling and register allocation. */
#include "common.h"
#include "game/entity/ButtonEntity.h"

void shortShake_getOffset(void *, f32, f32);
extern f32 game_pictureTime;

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: max.s */
static inline f32 EE_fmaxx(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
/* Counts the pause after a change in seconds; when it is over the button takes hits again, but only once if it may
 * change only once. */
void ButtonEntity_updateProhibitTime(ButtonEntity *self) {
    f32 temp_f0;
    s32 var_t4;

    temp_f0 = EE_fmaxx((f32) (self->f2C0 - game_pictureTime), 0.0f);
    self->f2C0 = temp_f0;
    if (temp_f0 == 0.0f) {
        var_t4 = 0;
        if (self->settings.once == 1) {
            if (self->f2C4 == 0) {
                goto block_3;
            }
        } else {
block_3:
            var_t4 = 1;
        }
        if (var_t4 != 0) {
            self->f2BC = 3;
            self->f2C4 = (s32) (self->f2C4 + 1);
        }
    }
    shortShake_getOffset(&self->local.position, self->f3B4, 0.0f);
}
