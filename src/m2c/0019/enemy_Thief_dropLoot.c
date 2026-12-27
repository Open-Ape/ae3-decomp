#include "common.h"

/* Fields inferred from the three resource limits and the balance carried to the next call. */
typedef struct {
    u8 pad[0x738];
    s32 kind;
    u8 gap[0x1C];
    s32 balance;
} State;

typedef struct {
    u8 pad[4];
    s32 count;
    u8 gap[12];
    f32 amount;
    u8 rest[0xAC];
    s32 points;
} Score;

extern Score playerStatus;
extern s32 statusValues_get(void);
extern void PlayerStatus_setChips(Score *, s32);
extern void StatusValues_addChips(s32, s32);
extern void StatusValues_setRestPlayer(s32, s32);
extern f32 PlayerStatus_addCostumeEnergy(Score *, f32);
extern void StatusValues_setFormEnergy(void *, u8, f32);
extern void chipItems_drop(s32, s128, s128, s32, s32, s32, f32);

/* matching device: use the EE floating-point minimum. */
static inline f32 minimum(f32 a, f32 b)
{
    f32 value;
    __asm__("min.s %0,%1,%2" : "=f"(value) : "f"(a), "f"(b));
    return value;
}

/* Drops chips, costume energy or lives, deducting available resources and updating the balance on theft or returning
 * loot without a deduction on defeat. */
void enemy_Thief_dropLoot(State *s, s128 pos, s128 dir, s32 value, u8 apply)
{
    Score *score = &playerStatus;
    s32 current = statusValues_get();

    switch (s->kind) {
    case 0:
        if (apply) {
            s32 total = value + s->balance;
            if (score->points < total)
                total = score->points;
            PlayerStatus_setChips(score, score->points - total);
            StatusValues_addChips(current, -total);
            if (total < value) {
                s->balance = 0;
                value = total;
            } else {
                s->balance = total - value;
            }
        }
        chipItems_drop(0, pos, dir, 0, value, 0, 0.5f);
        break;
    case 1:
        if (apply) {
            f32 amount = minimum(value + s->balance, score->amount);
            s32 total;
            StatusValues_setFormEnergy((void *)current, 0, PlayerStatus_addCostumeEnergy(score, -amount));
            total = (s32)amount;
            /* matching device: keep the truncated value out of the next call argument. */
            __asm__("" : "+r"(total) :: "a0");
            if (total < value) {
                s->balance = 0;
                value = total;
            } else {
                s->balance = total - value;
            }
        }
        chipItems_drop(0, pos, dir, 10, value, 0, 0.5f);
        break;
    case 2:
        if (apply) {
            if (!score->count)
                return;
            --score->count;
            value = 1;
            StatusValues_setRestPlayer(current, -1);
            s->balance = 2;
        }
        chipItems_drop(0, pos, dir, 9, value, 0, 0.5f);
        break;
    }
}
