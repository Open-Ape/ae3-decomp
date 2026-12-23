#include "common.h"
#include "quadword_pair.h"

typedef int v4si __attribute__((vector_size(16)));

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
void *func_00367988(void *, void **);
void *func_002716BC(void);
WeightName Octaword_fromText(const char *) throw();
s32 func_003713F8(void *, const QuadwordPair *);
}

static inline s32 Eq128(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    s32 r;
    /* matching device: reduce the four word comparisons to one boolean. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

static inline bool operator==(const WeightName &x, const WeightName &y)
{
    return Eq128(x.words[0], y.words[0]) && Eq128(x.words[1], y.words[1]);
}

static inline f32 lookup()
{
    union { s32 i; f32 f; } value;
    void *table = func_002716BC();
    const WeightName &key = Octaword_fromText(D_00714DA0);
    value.i = func_003713F8(table, &key);
    return value.f;
}

extern "C" f32 func_003679A4(WeightSource *self, f32 factor)
{
    WeightName n;
    f32 weight = 1.0f;
    func_00367988(&n, (void **)self);
    if (n == WeightName(D_00714D80))
        weight = 0.6f;
    if (self->p->a == 0)
        return weight * lookup();

    f32 v = lookup();
    ScaleGroup *p = self->p;
    return factor * v * (p->c->scale * p->b->scale) * (p->a->scale * weight);
}
