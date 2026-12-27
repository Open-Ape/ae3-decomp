#include "common.h"
#include "m2c_macros.h"
#include "voice_line.h"

/* matching device: -fno-optimize-sibling-calls keeps both exits in the shared epilogue. */
typedef int Words __attribute__((vector_size(16)));

/* The state slot holds a function and an adjustment. Field names are inferred. */
struct Handler { void *fn; s32 delta; };
struct Self {
    u8 pad0[0x20];
    u8 *body;
    u8 pad24[0x30 - 0x24];
    Handler next;
    u8 pad38[0x50 - 0x38];
    s32 timer;
};

extern "C" {
void PlayerEffects_say(void *, s32);
void PlayerEffects_playSound(void *, const char *);
void PlayerEffects_playSmallSplash(void *);
void PlayerSwimming_move(Self *, f32);
s32 PlayerState_updateAll(Self *);
s32 PlayerSwimming_updateAir(Self *);
extern const Handler PlayerSwimming_Step_BeginSwimUnderwater;
extern const char D_0070F7B0[];
}

static inline f32 Clamp(f32 value, f32 limit)
{
    return (value >? -limit) <? limit;
}

static inline f32 GetY(Words vec)
{
    f32 y;
    Words rotated = __builtin_mips5900_prot3w(vec);
    /* matching device: extract the low word after the lane rotation. */
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(rotated));
    return y;
}

/* Step in which the player goes down until he is 12 units below his height at the surface or meets the ground, then
 * swims under water. */
extern "C" s32 PlayerSwimming_submerge(Self *self)
{
    u8 *body = self->body;
    if (--self->timer == 0) {
        PlayerEffects_say(body + 0x3D0, VOICE_LINE(40));
        PlayerEffects_playSound(body + 0x3D0, D_0070F7B0);
        PlayerEffects_playSmallSplash(self->body + 0x3D0);
    }
    M2C_FIELD(body, s32 *, 0x240) = M2C_FIELD(body, s32 *, 0x244) = 0;
    /* matching device: hold the clamped angle in f1 and defer the f12 argument load. */
    register f32 yaw asm("$f1") = M2C_FIELD(body, f32 *, 0x24C) + -1.8f;
    yaw = Clamp(yaw, 25.0f);
    __asm__("" : "+f"(yaw) : : "$f12");
    M2C_FIELD(body, f32 *, 0x250) = M2C_FIELD(body, f32 *, 0x254) = M2C_FIELD(body, f32 *, 0x24C) = yaw;
    PlayerSwimming_move(self, 42.0f);
    f32 height = M2C_FIELD(body, f32 *, 0x5C);
    if (M2C_FIELD(body, f32 *, 0x344) - 6.0f - height > 12.0f ||
        GetY(M2C_FIELD(body, Words *, 0x300)) - height > -0.5f) {
        __builtin_memcpy(&self->next, &PlayerSwimming_Step_BeginSwimUnderwater, sizeof(Handler));
        return PlayerState_updateAll(self);
    } else {
        return PlayerSwimming_updateAir(self);
    }
}
