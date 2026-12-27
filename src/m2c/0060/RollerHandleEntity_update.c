#include "common.h"
#include "m2c_macros.h"
#include "game/entity/RollerHandleEntity.h"
void Animator_setMotionByName();
void Animator_setFirstTime(s32, f32);
f32 Animator_getLength();
void SoundEffect_setPitch();
M2C_UNK sound_stop();
s32 sound_playAt(M2C_UNK *, s128, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32);
f32 SoundConfig_getNumber();
s32 SHandle_h2p();
s32 SHandle_isAlive();
void EntityStateMachine_update();
void Timer_advance(void *, f32);
void * TrapConfig_getName();
f32 TrapConfig_getNumber();
extern f32 game_pictureTime;
extern s32 D_006981A8;
extern s32 D_00699A00;
extern M2C_UNK D_0071BFB8;
extern M2C_UNK D_0071BFD0;
extern M2C_UNK D_0071BFE8;
extern M2C_UNK D_0071C000;
extern M2C_UNK D_0071C010;
extern M2C_UNK D_0071C020;
extern M2C_UNK D_0071C030;

/* matching device: max.s */
static inline f32 EE_fmaxx(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
/* matching device: min.s */
static inline f32 EE_fminn(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
void RollerHandleEntity_update(RollerHandleEntity *self) {
    u8 sp[0x50] __attribute__((aligned(16)));
    f32 *threshold;
    f32 *var_t7;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 limit;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f21;
    f32 fraction;
    /* matching device: keep the previous fraction live through the threshold loop. */
    register f32 previous asm("$f3");
    f32 var_f0;
    /* matching device: retain the two threshold operands. */
    register f32 lower asm("$f0");
    register f32 upper asm("$f1");
    f32 offset;
    /* matching device: keep the sound position across the name lookup. */
    register s128 soundPosition asm("s0");
    s32 temp_s3;
    s32 temp_t7;
    s32 handle;
    s32 index;
    s32 count;

    EntityStateMachine_update((s32)self->states);
    Timer_advance(&self->hitTime, 1.0f);
    temp_t7 = self->stopFrames;
    if (temp_t7 > 0) {
        self->stopFrames = (s32) (temp_t7 - 1);
    }
    temp_s3 = M2C_FIELD(self->model, s32 *, 0xFC);
    self->speed = (f32) (self->speed - (self->friction * game_pictureTime));
    temp_f0 = TrapConfig_getNumber(D_00699A00, &D_0071BFB8);
    if (self->speed < temp_f0) {
        self->speed = temp_f0;
    }
    temp_f0_2 = TrapConfig_getNumber(D_00699A00, &D_0071BFD0) * game_pictureTime;
    if (temp_f0_2 < self->speed) {
        self->speed = temp_f0_2;
    }
    temp_f1 = self->boostTime;
    temp_f21 = self->angle;
    if (temp_f1 > 0.0f) {
        self->boostTime = (f32) (temp_f1 - game_pictureTime);
        temp_f0_3 = TrapConfig_getNumber(D_00699A00, &D_0071BFE8) * game_pictureTime * self->boostTime;
        var_t7 = (f32 *)(sp + 0x40);
        temp_f1_2 = self->speed * game_pictureTime;
        M2C_FIELD(sp, f32 *, 0x40) = temp_f1_2;
        M2C_FIELD(sp, f32 *, 0x44) = temp_f0_3;
        if (!(temp_f0_3 <= temp_f1_2)) {
            var_t7 = (f32 *)(sp + 0x44);
        }
        var_f0 = self->angle + *var_t7;
    } else {
        var_f0 = temp_f21 + (self->speed * game_pictureTime);
    }
    self->angle = var_f0;
    temp_f0_4 = TrapConfig_getNumber(D_00699A00, &D_0071C000);
    if (temp_f0_4 < self->angle) {
        self->angle = temp_f0_4;
        self->speed = 0.0f;
        (*M2C_FIELD(self, void (***)(void *, M2C_UNK), 0x5C))((u8 *)self + 0x5C, 1);
    }
    if (self->angle < 0.0f) {
        self->angle = 0.0f;
        self->speed = (f32) (self->speed * -0.33f);
    }
    if (self->stopFrames > 0) {
        self->angle = temp_f21;
    }
    previous = M2C_FIELD(self, f32 *, 0x6C);
    /* matching device: load the previous fraction before the division. */
    __asm__("" : "+f"(previous));
    fraction = self->angle / temp_f0_4;
    M2C_FIELD(self, f32 *, 0x6C) = EE_fminn(EE_fmaxx(fraction, 0.0f), 1.0f);
    offset = 0.01f;
    if (!((fraction - previous) > 0.0f)) {
        offset = -0.01f;
    }
    if (previous != fraction) {
        index = 0;
        if (self->soundCount == 0) {
            count = 1;
            upper = fraction + offset;
            lower = fraction - offset;
            goto block_21;
        }
        threshold = &self->soundAngles[0];
loop_24:
        limit = *threshold;
        threshold++;
        if (((limit - previous) * (limit - fraction)) < 0.0f) {
            if (SHandle_isAlive(self->sound) & 0xFF) {
                sound_stop(self->sound, 1);
            }
            soundPosition = self->position;
            /* matching device: preserve the full position across the call. */
            __asm__("" : "+r"(soundPosition));
            TrapConfig_getName((sp + 0x20), D_00699A00, &D_0071C010);
            /* matching device: stage the sound arguments across the vector transfer. */
            register M2C_UNK *id asm("a0") = (M2C_UNK *)(sp + 0x20);
            register int left asm("a2") = 0x40;
            register s128 position asm("a1") = soundPosition;
            register f32 volume asm("$f12") = 1.0f;
            __asm__("" : : "r"(id), "r"(left), "r"(position), "f"(volume));
            handle = sound_playAt(id, position, left, 0x40, 0, 0, 0, volume);
            self->sound = handle;
            if (SHandle_isAlive(handle) & 0xFF) {
                temp_f20 = SoundConfig_getNumber(D_006981A8, &D_0071C020);
                temp_f20_2 = temp_f20 + (fraction * SoundConfig_getNumber(D_006981A8, &D_0071C030));
                SoundEffect_setPitch(SHandle_h2p(self->sound), (s32) temp_f20_2);
            }
            count = self->soundCount + 1;
            upper = fraction + offset;
            lower = fraction - offset;
block_21:
            self->soundCount = count;
            self->soundAngles[1] = lower;
            self->soundAngles[0] = upper;
        } else {
            index += 1;
            if (index < 2) {
                goto loop_24;
            }
        }
    }
    Animator_setMotionByName(temp_s3, &self->animation);
    Animator_setFirstTime(temp_s3, self->animationTime);
    temp_f20_3 = self->animationTime + game_pictureTime;
    self->animationTime = EE_fminn(temp_f20_3, Animator_getLength(temp_s3, 0));
}
