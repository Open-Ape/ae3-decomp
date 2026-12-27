#include "common.h"
#include "name_compare.h"
#include "quadword_pair.h"

/* The comparison takes a copy of the two aligned halves of a name. */
struct WeightName : QuadwordPair {

    /* matching device: keep a nontrivial copy so the lookup can reuse the stack slot. */
    WeightName() {}
    WeightName(const WeightName &o)
    {
        /* matching device: load the first half in t6 before reusing t7
           for the full address of the name. */
        register const WeightName *p asm("t7") = &o;
        register s128 first asm("t6") = o.words[0];
        asm("" : "+r"(p) : "r"(first));
        s128 second;
        /* matching device: finish both loads before storing the copy. */
        asm("lq %0,%1" : "=r"(second) : "m"(p->words[1]));
        asm("" : "+r"(second), "+r"(first));
        words[0] = first;
        words[1] = second;
    }
};

/* Scale offsets are inferred from the three pointer loads and products. */
struct ScaleValue { u8 pad[8]; f32 scale; };
struct ScaleGroup { u8 pad[0x10]; ScaleValue *a, *b, *c; };
struct WeightSource { ScaleGroup *p; };

extern "C" {
extern WeightName D_00714D80;
extern char D_00714DA0[];
void *SoundConfig_getOutputMode(void *, void **);
void *getGameValues(void);
WeightName Octaword_fromText(const char *) throw();
s32 Variables_getNumber(void *, const QuadwordPair *);
}

static inline bool operator==(const WeightName &x, const WeightName &y)
{
    return sameNameAsm3(x.words[0], y.words[0]) && sameNameAsm3(x.words[1], y.words[1]);
}

static inline f32 lookup()
{
    union { s32 i; f32 f; } value;
    void *table = getGameValues();
    const WeightName &key = Octaword_fromText(D_00714DA0);
    value.i = Variables_getNumber(table, &key);
    return value.f;
}

/* Returns the volume at which music is played at the moment, with the option of the player and the fading for film
 * scenes and phone calls. */
extern "C" f32 SoundConfig_getMusicVolume(WeightSource *self, f32 factor)
{
    WeightName n;
    f32 weight = 1.0f;
    SoundConfig_getOutputMode(&n, (void **)self);
    if (n == WeightName(D_00714D80))
        weight = 0.6f;
    if (self->p->a == 0)
        return weight * lookup();

    f32 v = lookup();
    ScaleGroup *p = self->p;
    return factor * v * (p->c->scale * p->b->scale) * (p->a->scale * weight);
}
