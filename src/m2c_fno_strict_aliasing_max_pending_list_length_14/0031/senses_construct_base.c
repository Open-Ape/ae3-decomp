#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
s32 player_isGirlInStory(void);
extern s32 playerStatus;

typedef float Vec __attribute__((vector_size(16)));

void senses_construct_base(void ***out, void *owner, u8 checkMode) {
    /* matching device: keep the scale address in s4 across the call. */
    register f32 *scale asm("s4");
    f32 factor;
    s32 mode;
    s8 enabled;
    void **obj;

    enabled = 0;
    mode = playerStatus;
    obj = _Znwj(0x50);
    scale = (f32 *)obj + 1;
    if (checkMode) {
        enabled = mode == 1;
    }
    M2C_FIELD(obj, void **, 0) = owner;
    factor = player_isGirlInStory() ? 0.875f : 1.0f;
    /* matching device: vf0 supplies the homogeneous origin. */
    register Vec axis asm("vf0");

    /* matching device: load the enable flag in t7 before storing the scale. */
    register s32 on asm("t7");
    asm("li %0,1" : "=r"(on), "+f"(factor));
    *scale = factor;

    M2C_FIELD(obj, s8 *, 8) = enabled;
    *out = obj;
    M2C_FIELD(obj, s8 *, 9) = on;
    M2C_FIELD(obj, s32 *, 0x48) = 0;
    M2C_FIELD(obj, s32 *, 0xC) = 0;
    M2C_FIELD(obj, s32 *, 0x14) = 0;
    /* matching device: keep the vector store after the word resets with
     * -fno-strict-aliasing and a pending list length of 14. */
    asm("" : "+r"(obj));
    M2C_FIELD(obj, Vec *, 0x20) = axis;
    M2C_FIELD(obj, s8 *, 0x30) = 0;
    M2C_FIELD(obj, s32 *, 0x40) = 0;
    M2C_FIELD(obj, s32 *, 0x10) = 0;
    M2C_FIELD(obj, s8 *, 0x31) = 0;
    M2C_FIELD(obj, s32 *, 0x34) = 0;
    M2C_FIELD(obj, s32 *, 0x38) = 0;
    M2C_FIELD(obj, s8 *, 0x3C) = 0;
    M2C_FIELD(obj, s8 *, 0x44) = 0;
    M2C_FIELD(obj, s8 *, 0x45) = 0;
}
