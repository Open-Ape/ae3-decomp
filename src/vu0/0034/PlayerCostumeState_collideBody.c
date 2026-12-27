/* Per-frame ground and contact update of the mover in arg0+0x20. */
/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the instruction schedule. */
#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 supplies zero in xyz and one in w. */
register Vec unit asm("vf0");

static inline Vec SetY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: insert the scalar into y while preserving x. */
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (Vec)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((Pair)v, (Pair)v), (Pair)lo);
}

s32 playerState_createAfterLanding();
s32 PlayerFall_create(void *, s32, f32, f32);
s32 PlayerHanging_create();
M2C_UNK PlayerBody_turnToEdge();
M2C_UNK PlayerBody_climbStep();
M2C_UNK PlayerBody_leaveGap();
M2C_UNK PlayerBody_collideWithGround();
M2C_UNK PlayerBody_collideWithWalls();
M2C_UNK PlayerBody_keepOffObjects();
M2C_UNK PlayerBody_findLedge();
void PlayerBody_returnToGround(void *, s32, f32);

s32 PlayerCostumeState_collideBody(void *arg0) {
    s32 temp_t6_2;
    s32 temp_v0;
    s32 var_s2;
    /* matching device: merge all exits into the same result register. */
    register s32 var_t7 asm("t7");
    s32 var_v0;
    u32 temp_t6;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    Vec direction = SetY(M2C_FIELD(temp_s0, s128 *, 0x210), M2C_FIELD(temp_s0, f32 *, 0x24C));
    f32 scale = M2C_FIELD(temp_s0, f32 *, 0x460);
    M2C_FIELD(temp_s0, u8 *, 0x474) = 0;
    M2C_FIELD(temp_s0, Vec *, 0x790) = __builtin_mips5900_vmulf(15, direction, scale, direction);
    PlayerBody_climbStep(temp_s0);
    PlayerBody_keepOffObjects(temp_s0);
    if (!(M2C_FIELD(temp_s0, s32 *, 0x48C) & 4)) {
        PlayerBody_collideWithWalls(temp_s0);
    }
    var_s2 = 0;
    if (!(M2C_FIELD(temp_s0, s32 *, 0x48C) & 2)) {
        if (M2C_FIELD(temp_s0, u8 *, 0x47E) == 0) {
            PlayerBody_collideWithGround(temp_s0);
            PlayerBody_leaveGap(temp_s0);
            temp_t6 = M2C_FIELD(temp_s0, u8 *, 0x474);
            if (temp_t6 & 2) {
                temp_t6_2 = M2C_FIELD(temp_s0, s32 *, 0x48C);
                if (temp_t6_2 & 0x80) {
                    PlayerBody_returnToGround(temp_s0, 0, 0.0f);
                    goto block_7;
                }
                if ((M2C_FIELD(temp_s0, s32 *, 0x840) ^ 0xF) != 0) {
                    if (!(temp_t6_2 & 0x10)) {
                        PlayerBody_turnToEdge(temp_s0);
                    }
                    var_v0 = PlayerFall_create(temp_s0, 1, 0.5f, -12.0f);
                    goto block_12;
                }
                goto block_7;
            }
            if (temp_t6 & 1) {
                var_s2 = 1;
                temp_v0 = playerState_createAfterLanding(arg0);
                var_t7 = temp_v0;
                if (temp_v0 == 0) {
                    goto block_7;
                }
            } else {
                goto block_7;
            }
        } else {
            goto block_23;
        }
    } else {
block_23: {
        /* the two masked writes below define all four lanes */
        Vec up;
        up = __builtin_mips5900_vsub(13, unit, unit, up);
        Vec p = SetY(M2C_FIELD(temp_s0, s128 *, 0x20), M2C_FIELD(temp_s0, f32 *, 0x5C));
        s128 high;
        /* matching device: set the homogeneous coordinate of the contact point. */
        __asm__("ppacw %0,%1,%2" : "=r"(high) : "r"(1.0f), "r"(p));
        high = (s128)__builtin_mips5900_prot3w((Words)high);
        M2C_FIELD(temp_s0, s32 *, 0x330) = 0;
        M2C_FIELD(temp_s0, s32 *, 0x338) = M2C_FIELD(temp_s0, s32 *, 0x334);
        M2C_FIELD(temp_s0, s32 *, 0x334) = 0;
        M2C_FIELD(temp_s0, s128 *, 0x300) = (s128)__builtin_mips5900_pcpyld((Pair)high, (Pair)p);
        M2C_FIELD(temp_s0, Vec *, 0x320) = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
        M2C_FIELD(temp_s0, s32 *, 0x33C) = 0;
    }
block_7:
        var_t7 = 0;
        if (var_s2 == 0) {
            /* matching device: use t7 for each flag and clear it on both exits. */
            var_t7 = M2C_FIELD(temp_s0, s32 *, 0x48C) & 0x10;
            if (!var_t7) {
                var_t7 = M2C_FIELD(temp_s0, u8 *, 0x47D);
                if (var_t7 == 0) {
                    PlayerBody_findLedge(temp_s0);
                    if (M2C_FIELD(temp_s0, u8 *, 0x474) & 4) {
                        var_v0 = PlayerHanging_create(temp_s0, M2C_FIELD(temp_s0, s128 *, 0x310), 0);
block_12:
                        var_t7 = var_v0;
                    } else {
                        var_t7 = 0;
                    }
                } else {
                    var_t7 = 0;
                }
            } else {
                var_t7 = 0;
            }
        }
    }
    return var_t7;
}
