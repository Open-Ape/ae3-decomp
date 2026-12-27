/* matching device: lwc1 asm, register pins, empty asm barriers */
#include "common.h"

/* Provisional layout shared with the timed actor states. Empty constraints
 * keep the name copy and the VU0 transfer in their retail order. */
typedef struct { u128 lo, hi; } Name;
typedef float Vec __attribute__((vector_size(16)));
typedef struct Actor Actor;
struct Actor {
    char pad0[0x1F0];
    Name current;
    u128 position;
    Vec direction, offset;
    char pad1[0x6D8-0x240];
    float height;
    unsigned state;
    char pad2[0x14];
    unsigned flags;
    char pad3[8];
    int mode, pad7;
    int slot;
    char pad4[0x10];
    float time;
    char pad5[12];
    float duration;
    float scale;
    char pad6[12];
    void (*next)(Actor *);
};
extern Name D_006FE740, D_006FE760;
extern const float D_006FE780[], D_006FE784[];
extern float game_pictureTime;
extern char D_006FE720[];
float MGSPlayerBody_playMotion(Actor *, Name *, float, float);
void Octaword_fromText(Name *, char *);
s32 sound_playAt(Name *, u128, int, int, int, int, int, float);
void MGSPlayerBody_stateStandOrRun(Actor *);

static inline float scalar(const float *p)
{
    float f;
    __asm__("lwc1 %0,0(%1)" : "=f"(f) : "r"(p));
    return f;
}

/* State of the player: jumps backward out of the way when a jump button is pressed with the stick pulled back;
 * pressing again repeats it. */
void MGSPlayerBody_stateDodgeBackward(Actor *p)
{
    Name name;
    if (p->time == 0) {
        u128 lo = D_006FE740.lo;
        register Name *src asm("t5") = &D_006FE740;
        __asm__("" : "+r"(lo), "+r"(src) : : "t7");
        register Name *copy asm("a1") = &name;
        __asm__("" : "+r"(copy) : : "t7");
        register const float *speed asm("t7") = D_006FE780;
        float rate = scalar(speed);
        register u128 hi asm("t7") = src->hi;
        __asm__("" : "+r"(hi), "+r"(lo));
        name.hi = hi;
        name.lo = lo;
        float scale = scalar(D_006FE784);
        float length = MGSPlayerBody_playMotion(p, copy, rate, 0);
        p->scale = scale;
        p->flags |= 0x8000000;
        p->duration = length - game_pictureTime;
        Octaword_fromText(&name, D_006FE720);
        sound_playAt(&name, p->position, 64, 64, 0, 0, 0, scale);
    }
    register float diff asm("$f1") = p->time / p->duration - scalar(D_006FE784);
    if (diff < 0) {
        register Vec factor asm("vf3");
        __asm__("qmtc2 %1,%0" : "=j"(factor) : "r"(diff));
        register Vec v asm("vf1") = p->direction;
        Vec offset = p->offset;
        __asm__("" : "+j"(factor) : "j"(offset));
        v = __builtin_mips5900_vmulbc(15, v, factor, 1, v);
        p->offset = __builtin_mips5900_vadd(15, offset, v, offset);
    }
    if (p->state & 0x6000) p->flags |= 0x20000000;
    p->time += game_pictureTime;
    p->mode = 34;
    register unsigned old asm("t5") = p->flags;
    p->flags = old | 0x20;
    if (p->time >= p->duration) {
        if (p->flags & 0x20000000) {
            p->time = 0;
            name = D_006FE760;
            p->flags &= ~0x20000000;
            p->current.hi = name.hi;
            p->current.lo = name.lo;
        } else {
            p->time = 0;
            unsigned mask = ~0x8000000;
            register unsigned flags asm("t7") = old | 0x30;
            p->flags = flags & mask;
            __asm__ volatile("" : : "m"(p->flags));
            p->next = MGSPlayerBody_stateStandOrRun;
        }
    }
}
