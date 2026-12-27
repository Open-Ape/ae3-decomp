/* matching device: -Os -G0 -fno-cse-skip-blocks for instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"
#include "game/entity/ButtonEntity.h"
void Animator_setFirstTime(void *, f32);
f32 Animator_getLength(s32, s32);
f32 Timer_get(f32 *);
void Timer_advance(f32 *, f32);
M2C_UNK PathMotion_update(void *, s32, void *);
char *PathMotion_getMatrix(char *);
char *PathMotion_getStep(char *);
void ButtonEntity_updateToguru(void *);
void ButtonEntity_updateNormal(void *);
void ButtonEntity_updateKungfu(void *);
extern const f32 game_pictureTime;

/* matching device: max.s */
static inline f32 EE_fmaxx(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
/* matching device: min.s */
static inline f32 EE_fminn(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
void ButtonEntity_update(ButtonEntity *self) {
    u8 sp[0x40] __attribute__((aligned(16)));
    f32 temp_f20;
    s32 temp_a1;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s3;
    s32 var_s4;
    s32 var_t6;
    void *temp_s1;
    void *temp_t7;
    void *temp_v0;
    void *temp_v0_2;

    self->frames = (s32) (self->frames + 1);
    self->f3B0 = (f32) (self->f3B0 + game_pictureTime);
    self->f3B4 = (f32) (self->f3B4 + game_pictureTime);
    Timer_advance(&self->hitTime, 1.0f);
    temp_a1 = (s32)self->motion;
    if (temp_a1 != 0) {
        PathMotion_update(sp, temp_a1, &self->motionBase[0]);
        temp_v0 = PathMotion_getStep((char *)(s32)self->motion);
        self->motionMatrix[0] = (s128) M2C_FIELD(temp_v0, s128 *, 0);
        self->motionMatrix[1] = (s128) M2C_FIELD(temp_v0, s128 *, 0x10);
        self->motionMatrix[2] = (s128) M2C_FIELD(temp_v0, s128 *, 0x20);
        self->motionMatrix[3] = (s128) M2C_FIELD(temp_v0, s128 *, 0x30);
        temp_v0_2 = PathMotion_getMatrix((char *)(s32)self->motion);
        self->motionBase[0] = (s128) M2C_FIELD(temp_v0_2, s128 *, 0);
        self->motionBase[1] = (s128) M2C_FIELD(temp_v0_2, s128 *, 0x10);
        self->motionBase[2] = (s128) M2C_FIELD(temp_v0_2, s128 *, 0x20);
        self->motionBase[3] = (s128) M2C_FIELD(temp_v0_2, s128 *, 0x30);
    }
    var_t6 = 1;
    if (self->settings.lever == 0) {
        var_t6 = (self->settings.playerOnly == 0) ? 0 : 2;
    }
    switch (var_t6) {                               /* irregular */
    case 0:
        ButtonEntity_updateNormal(self);
        temp_s0 = M2C_FIELD(self->model, s32 *, 0xFC);
        Animator_setFirstTime((void *)temp_s0, EE_fmaxx((f32) self->animationTime, 0.0f));
        temp_f20 = self->animationTime + game_pictureTime;
        self->animationTime = EE_fminn(temp_f20, Animator_getLength(temp_s0, 0));
        break;
    case 2:
        ButtonEntity_updateKungfu(self);
        temp_t7 = self->model;
        if (temp_t7 != NULL) {
            Animator_setFirstTime((void *)M2C_FIELD(temp_t7, s32 *, 0xFC), EE_fmaxx((f32) self->animationTime, 0.0f));
        }
        break;
    case 1:
        temp_s3 = 1;
        if (self->frames == 1)
            temp_s3 = 100;
        var_s4 = 0;
        if (temp_s3 != 0) {
            do {
                temp_s1 = &self->barTime;
                ButtonEntity_updateToguru(self);
                /* matching device: keep the counter increment after the call. */
                while (0) {}
                var_s4 += 1;
                temp_s0_2 = M2C_FIELD(self->thirdModel, s32 *, 0xFC);
                Animator_setFirstTime((void *)temp_s0_2, Timer_get(temp_s1));
                temp_s0_3 = M2C_FIELD(self->model, s32 *, 0xFC);
                Animator_setFirstTime((void *)temp_s0_3, Timer_get(temp_s1));
            } while (var_s4 < temp_s3);
        }
        break;
    }
}
