#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

static inline s32 isZero(s128 v)
{
    Words mask = __builtin_mips5900_pceqw((Words)v, (Words)(s128)0);
    s128 packed = (s128)__builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    u64 bits = packed;
    s32 result;
    /* matching device: test the inverted 64-bit mask. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

/* Names occupy two quadwords. */
struct Name {
    s128 lo, hi;
    bool empty() const { return isZero(lo) && isZero(hi); }
};

struct Effect;
struct Collector;
struct Visitor;
struct VisitorTable { void *slot0, *slot4; Collector *(*query)(Visitor *, s128); };
struct Visitor { VisitorTable *table; };
struct CollectorTable { void (*collect)(Collector *, s32); };
struct Collector { CollectorTable *table; };

/* Pickup record, inferred from its update and movement functions. */
struct Pickup {
    Name flag;
    s32 pad20[3];
    s32 kind;
    u8 pad30[0x68];
    s32 delay;
    s32 pad9C;
    s128 position;
};

/* Labels are chosen through a byte table with one entry per pickup kind. */
struct EffectLabels { const char *text[5]; };
struct SoundLabels { const char *text[6]; };
struct KindTable { u8 label[12]; };

extern "C" {
extern s128 D_006DEB80; /* item_chatcher */
extern const EffectLabels D_006DEBF8;
extern const KindTable D_006DEC10;
extern const SoundLabels D_006DECB8;
extern const KindTable D_006DECD0;
Name Octaword_fromText(const char *);
void func_00165578(Effect *, const Name &, s128);
void func_002078D8(const char *);
s32 func_00271764();
void func_00371424(s32, Name *, s32);
s32 func_004D4CAC(Pickup *self, Visitor *visitor);
}

/* Handle of a started effect. */
struct Effect {
    s32 id;
    Effect(const Name &name, s128 position) { func_00165578(this, name, position); }
} __attribute__((aligned(16)));

static inline Name toName(const char *text) { return Octaword_fromText(text); }

static inline const char *effectLabel(s32 kind)
{
    EffectLabels labels = D_006DEBF8;
    KindTable table = D_006DEC10;
    return labels.text[table.label[kind]];
}

static inline const char *soundLabel(s32 kind)
{
    KindTable table = D_006DECD0;
    SoundLabels labels = D_006DECB8;
    return labels.text[table.label[kind]];
}

static inline void playEffect(const char *label, s128 position)
{
    Effect effect(toName(label), position);
}

/* Gives the pickup to the visitor. Returns 0 when it was collected. */
s32 func_004D4CAC(Pickup *self, Visitor *visitor)
{
    if (self->delay > 0)
        return 1;
    Collector *collector = visitor->table->query(visitor, D_006DEB80);
    if (!collector)
        return 1;
    playEffect(effectLabel(self->kind), self->position);
    func_002078D8(soundLabel(self->kind));
    collector->table->collect(collector, self->kind);
    if (!self->flag.empty())
        func_00371424(func_00271764(), &self->flag, 1);
    return 0;
}
