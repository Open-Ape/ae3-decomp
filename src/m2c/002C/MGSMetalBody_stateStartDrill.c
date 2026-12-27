#include "common.h"
#include "m2c_macros.h"
M2C_UNK MGSMetalBody_cameraLevel();
void MGSMetalBody_shakeRandomly(void *, s32, f32);
void Octaword_fromText(void *, const char *);
M2C_UNK sound_stop();
s32 sound_playAt(M2C_UNK *, s128, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32);
extern const char D_006FB0A0[];

/* Begins the drill attack: the drills turn backwards. */
void MGSMetalBody_stateStartDrill(void *arg0) {
    s128 buf[4]; /* matching device: reserve the first 32 bytes before the name. */
    M2C_UNK *var_s1;

    var_s1 = (s32 *)&buf[2];
    MGSMetalBody_shakeRandomly(arg0, 0x03030303, 0.3f);
    /* matching device: keep the operand in a register here. */
    __asm__("" : "+r"(var_s1));
    M2C_FIELD(arg0, f32 *, 0x22C) = 0.05f;
    MGSMetalBody_cameraLevel(arg0);

    M2C_FIELD(arg0, s32 *, 0x288) = 0x21;
    M2C_FIELD(arg0, s32 *, 0x23C) = 0;
    M2C_FIELD(arg0, f32 *, 0x210) = -0.8726646f;
    M2C_FIELD(arg0, f32 *, 0x214) = 0.005f;
    sound_stop(M2C_FIELD(arg0, s32 *, 0x29C), 1);
    Octaword_fromText(var_s1, D_006FB0A0);
    M2C_FIELD(arg0, s32 *, 0x29C) = sound_playAt(var_s1, M2C_FIELD(arg0, s128 *, 0), 0x40, 0x40, 0, 0, 0, 1.0f);
    M2C_FIELD(arg0, s32 *, 0x298) = 0;
}
