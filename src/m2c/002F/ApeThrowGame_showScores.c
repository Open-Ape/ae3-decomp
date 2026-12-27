#include "common.h"

typedef struct {
    u8 pad[0x400];
    f32 value[32], target[32];
    u8 tail[8];
} Bank;

typedef struct {
    u8 pad[0x2DC];
    s32 mode;
    u8 pad2E0[0x394];
    f32 lo[32], hi[32];
    u8 pad774[0x4DC];
    Bank a, b;
} State;

static inline void Clear(Bank *a, Bank *b, s32 i, f32 target, f32 zero)
{
    a->value[i] = zero;
    a->target[i] = target;
    b->value[i] = zero;
    b->target[i] = target;
}

/* Shows the score boards of both players with title and cursor, or moves them out of the picture while the ape flies. */
void ApeThrowGame_showScores(State *p, u8 flag)
{
    f32 target = 0.0f;
    s32 mode = 2;
    if (!flag) {
        target = 2.0f;
        mode = 4;
    }
    f32 zero = 0.0f;
    /* matching device: keep a shared floating zero for the first two banks. */
    asm("" : "+f"(zero));
    p->mode = mode;
    p->a.value[0] = zero;
    p->a.target[0] = target;
    p->b.value[0] = zero;
    p->b.target[0] = target;
    /* matching device: keep bank a in t2 through the tail stores. */
    register Bank *a asm("t2");
    Bank *b;
    s32 i, j, k;
    for (i = 0; i < 3; ++i) {
        j = 0;
        /* matching device: keep the continuation flag in t5. */
        register s32 more asm("t5");
        do {
            k = i * 8 + j;
            a = &p->a;
            b = &p->b;
            zero = 0.0f;
            /* matching device: retain separate bank bases and a floating zero. */
            asm("" : "+r"(a), "+r"(b), "+f"(zero));
            more = ++j < 5;
            Clear(a, b, k + 1, target, zero);
        } while (more);
        Clear(a, b, k + 2, target, zero);
        Clear(a, b, k + 3, target, zero);
        Clear(a, b, k + 4, target, zero);
    }
    p->lo[0] = zero;
    p->hi[0] = target;
    p->lo[1] = zero;
    p->hi[1] = target;
}
