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

extern Score D_00649910;
extern s32 func_0029157C(void);
extern void func_0026FB24(Score *, s32);
extern void func_0029161C(s32, s32);
extern void func_0029164C(s32, s32);
extern f32 func_0026FAA0(Score *, f32);
extern void func_00291708(void *, u8, f32);
extern void func_00207650(s32, s128, s128, s32, s32, s32, f32);

/* matching device: use the EE floating-point minimum. */
static inline f32 minimum(f32 a, f32 b)
{
    f32 value;
    __asm__("min.s %0,%1,%2" : "=f"(value) : "f"(a), "f"(b));
    return value;
}

void func_00191860(State *s, s128 pos, s128 dir, s32 value, u8 apply)
{
    Score *score = &D_00649910;
    s32 current = func_0029157C();

    switch (s->kind) {
    case 0:
        if (apply) {
            s32 total = value + s->balance;
            if (score->points < total)
                total = score->points;
            func_0026FB24(score, score->points - total);
            func_0029161C(current, -total);
            if (total < value) {
                s->balance = 0;
                value = total;
            } else {
                s->balance = total - value;
            }
        }
        func_00207650(0, pos, dir, 0, value, 0, 0.5f);
        break;
    case 1:
        if (apply) {
            f32 amount = minimum(value + s->balance, score->amount);
            s32 total;
            func_00291708((void *)current, 0, func_0026FAA0(score, -amount));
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
        func_00207650(0, pos, dir, 10, value, 0, 0.5f);
        break;
    case 2:
        if (apply) {
            if (!score->count)
                return;
            --score->count;
            value = 1;
            func_0029164C(current, -1);
            s->balance = 2;
        }
        func_00207650(0, pos, dir, 9, value, 0, 0.5f);
        break;
    }
}
