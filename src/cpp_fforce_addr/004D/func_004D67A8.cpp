/* Runs one step of an event until it is done or a scene-changing message arrives. */
/* matching device: -fforce-addr gives the message halves their registers. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* Low 64 bits of the packed equality mask: all ones when the four words are equal. */
static inline u64 equalMask(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    s128 packed = (s128)__builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    return packed;
}

/* Each name is compared as two groups of four words. */
static inline bool equalHalf(u128 a, u128 b)
{
    s32 result;
    /* matching device: test the inverted 64-bit mask. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~equalMask(a, b)));
    return result;
}

struct Name {
    u128 lo, hi;
    Name(const Name &o) { *this = o; }

    bool operator==(Name o) const { return equalHalf(lo, o.lo) && equalHalf(hi, o.hi); }

    /* The first test of a chain. It schedules the result clear after the flag test. */
    bool matches(Name o) const
    {
        u128 b = o.lo, d = o.hi;
        u64 bits = equalMask(lo, b);
        s64 first = ~bits == 0;
        bool same = false;
        if (first) {
            /* matching device: keep the flag live so that its test stays apart from the branch. */
            asm("" : : "r"(first));
            same = equalHalf(hi, d);
        }
        return same;
    }
};

struct Step {
    virtual void unused0();
    virtual void unused1();
    virtual void start();
    /* matching device: returns s32, so that the caller masks the result to a byte. */
    virtual s32 done();
};

/* Field roles are inferred from the calls. */
struct Handler {
    void *vtable;
    void *owner;
    Step *step;
    bool started;
};

extern "C" {
extern s8 D_0072D3C8;
extern Name D_00772030;
extern Name D_006DF110;
extern Name D_006DF130;
extern Name D_006DF150;
extern Name D_006DF170;
extern Name D_006DF190;
extern Name D_006DF1B0;
void func_004D6118(Name *);
void *func_00207A34(void *);
/* matching device: the matched definition takes the first argument as a word and returns another pointer type. */
void *func_00207AB4(void *, s32);
}

/* The current event name is cleared on first use. */
static inline Name &currentEvent()
{
    if (!D_0072D3C8) {
        func_004D6118(&D_00772030);
        D_0072D3C8 = 1;
    }
    return D_00772030;
}

static inline bool endsStep(const Name &event)
{
    return event.matches(D_006DF110) || event == D_006DF130 || event == D_006DF150 || event == D_006DF170 ||
           event == D_006DF190 || event == D_006DF1B0;
}

extern "C" void *func_004D67A8(Handler *self)
{
    if (endsStep(currentEvent()))
        return func_00207A34(self->owner);
    if (!self->started) {
        self->step->start();
        self->started = true;
    }
    void *next;
    if ((u8)self->step->done())
        next = 0;
    else
        next = func_00207AB4(self->owner, 0);
    return next;
}
