#include "m2c_ee_packed.h"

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
s32 *func_00271764();
void func_00371424(s32 *, void *, s32);
void func_0037A788(bool *);
Entry *func_00377304(const Name &);
s128 func_0037728C(s128);
void func_00315A0C(void *, s128, s128, s32, const Name *, const Name *, const Name *);
void func_0037A7D0(const Name &);
void Entity_kill(Self *);
}

inline Name::Name(const char *text) { Octaword_fromText(this, text); }

static inline bool equal(s128 a, s128 b)
{
    s32 same;
    /* matching device: reduce the comparison to a 32-bit flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(m2c_ee_pceqw(a, b)));
    return same;
}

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
    return equal(self->kind.a, name.a) && equal(self->kind.b, name.b);
}
static inline bool isFirstKind(Self *self, const Name &name, s128 zero)
{
    return equalZero(self->kind.a, name.a, zero) && equal(self->kind.b, name.b);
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
        empty = equal(self->first.b, 0);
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
        empty = equal(self->second.b, 0);
    return empty ? 0 : name;
}
static inline const Name *thirdName(Self *self, s128 none)
{
    const Name *name = &self->third;
    bool half = allSet(pack(m2c_ee_pceqw(self->third.a, none)));
    bool empty = false;
    if (half)
        empty = equal(self->third.b, 0);
    return empty ? 0 : name;
}

static inline bool *pendingFlag(Self *self) { return &self->pending; }

extern "C" void func_005DCB84(Self *self)
{
    func_00371424(func_00271764(), self->key, 1);
    if (!*pendingFlag(self)) {
        s128 zero = 0;
        func_0037A788(&self->pending);
        if (isFirstKind(self, Name("Monkey"), zero)) {
            Entry *entry = func_00377304(self->point);
            /* matching device: por keeps this zero in its own register. */
            s128 none = m2c_ee_por(0, 0);
            const Name *third = thirdName(self, none);
            const Name *second = secondName(self, none, zero);
            const Name *first = firstName(self, none, zero);
            func_00315A0C(self->spawn, entry->direction, func_0037728C(entry->position), self->count, first, second,
                          third);
            self->done = true;
            Entity_kill(self);
        } else if (isKind(self, Name("Enemy"))) {
        } else if (isKind(self, Name("se"))) {
            Name target = self->target;
            func_0037A7D0(target);
            Entity_kill(self);
        }
    }
}
