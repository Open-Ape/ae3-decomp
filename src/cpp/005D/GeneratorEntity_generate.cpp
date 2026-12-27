#include "m2c_ee_packed.h"
#include "name_compare.h"

struct Name {
    s128 a, b;
    Name() {}
    Name(const char *text);
};
struct Entry { u8 pad[0x20]; s128 direction, position; };
/* Names are inferred from the name tests and the spawn call. */
struct Self {
    u8 pad[0x74];
    bool pending;
    u8 pad75[0xB];
    u8 key[0x40];
    Name kind;
    u8 padE0[0x10];
    Name target;
    u8 pad110[0x10];
    u8 spawn[0x20];
    Name point;
    s32 count;
    u8 pad164[0xC];
    Name first, second, third;
    u8 pad1D0[0x20];
    bool done;
};

extern "C" {
void Octaword_fromText(Name *, const char *);
s32 *getAreaValues();
void Variables_setNumber(s32 *, void *, s32);
void RequestFlag_raise(bool *);
Entry *generator_findPlace(const Name &);
s128 generator_directionFromQuaternion(s128);
void MonkeyEntity_create(void *, s128, s128, s32, const Name *, const Name *, const Name *);
void playSoundIfNamed(const Name &);
void Entity_kill(Self *);
}

inline Name::Name(const char *text) { Octaword_fromText(this, text); }

/* matching device: the same reduction with the zero operand held in a register. */
static inline bool equalZero(s128 a, s128 b, s128 zero)
{
    s32 same;
    asm("ppach %0,%2,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(m2c_ee_pceqw(a, b)), "r"(zero));
    return same;
}

/* matching device: pack the comparison against a zero that is held in a register, or against $0. */
static inline u64 packZero(s128 eq, s128 zero)
{
    u64 packed;
    asm("ppach %0,%1,%2" : "=r"(packed) : "r"(zero), "r"(eq));
    return packed;
}
static inline u64 pack(s128 eq)
{
    u64 packed;
    asm("ppach %0,$0,%1" : "=r"(packed) : "r"(eq));
    return packed;
}

/* matching device: volatile keeps the instruction that follows the test in the branch delay slot. */
static inline bool allSet(u64 packed)
{
    s32 same;
    asm volatile("sltiu %0,%1,1" : "=r"(same) : "r"(~packed));
    return same;
}

static inline bool isKind(Self *self, const Name &name)
{
    return sameName(self->kind.a, name.a) && sameName(self->kind.b, name.b);
}
static inline bool isFirstKind(Self *self, const Name &name, s128 zero)
{
    return equalZero(self->kind.a, name.a, zero) && sameName(self->kind.b, name.b);
}

/* The next three return a name of the object, or null when that name is empty. */
static inline const Name *firstName(Self *self, s128 none, s128 zero)
{
    const Name *name = &self->first;
    s32 same;
    /* matching device: allSet again, with t5 reserved so that the name's address goes to t4. */
    asm volatile("sltiu %0,%1,1" : "=r"(same) : "r"(~packZero(m2c_ee_pceqw(self->first.a, none), zero)) : "$13");
    bool half = same;
    bool empty = false;
    if (half) {
        empty = emptyName(self->first.b);
        /* matching device: keep the flag out of t6. */
        asm("" : "+r"(empty) :: "$14");
    }
    return empty ? 0 : name;
}
static inline const Name *secondName(Self *self, s128 none, s128 zero)
{
    bool empty = false;
    bool half = allSet(packZero(m2c_ee_pceqw(self->second.a, none), zero));
    /* matching device: hold the address in t5. */
    register const Name *name asm("t5") = &self->second;
    if (half)
        empty = emptyName(self->second.b);
    return empty ? 0 : name;
}
static inline const Name *thirdName(Self *self, s128 none)
{
    const Name *name = &self->third;
    bool half = allSet(pack(m2c_ee_pceqw(self->third.a, none)));
    bool empty = false;
    if (half)
        empty = emptyName(self->third.b);
    return empty ? 0 : name;
}

static inline bool *pendingFlag(Self *self) { return &self->pending; }

/* Once: makes the monkey or plays the sound and removes the generator; for the kind Enemy nothing appears. Called at
 * once or when the trigger of the settings is on. */
extern "C" void GeneratorEntity_generate(Self *self)
{
    Variables_setNumber(getAreaValues(), self->key, 1);
    if (!*pendingFlag(self)) {
        s128 zero = 0;
        RequestFlag_raise(&self->pending);
        if (isFirstKind(self, Name("Monkey"), zero)) {
            Entry *entry = generator_findPlace(self->point);
            /* matching device: por keeps this zero in its own register. */
            s128 none = m2c_ee_por(0, 0);
            const Name *third = thirdName(self, none);
            const Name *second = secondName(self, none, zero);
            const Name *first = firstName(self, none, zero);
            MonkeyEntity_create(self->spawn, entry->direction, generator_directionFromQuaternion(entry->position), self->count, first, second,
                          third);
            self->done = true;
            Entity_kill(self);
        } else if (isKind(self, Name("Enemy"))) {
        } else if (isKind(self, Name("se"))) {
            Name target = self->target;
            playSoundIfNamed(target);
            Entity_kill(self);
        }
    }
}
