// Stores the current name, records whether it starts with one of two prefixes, clears the name of the shared state
// object and creates the current handler: a holder around the child object that the mode selects.
#include "common.h"

typedef short Halves __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long DoubleWords __attribute__((mode(V2DI)));

struct Name {
    s128 low, high;

    Name() {}
    Name(s128 l, s128 h) : low(l), high(h) {}
};

struct State;

/* The two members are enough here. The object is polymorphic; its vtable is named by address. */
class Holder {
public:
    Holder(void *c);

private:
    void *const *vtable;
    void *child;
};

extern "C" {
extern const Name D_006DEDB0, D_006DEDD0;   // the two prefixes
extern Name D_006478F0;
extern bool D_00647910;
extern Holder *D_006478E0;
extern void *const D_006AD958[];
s32 func_0044BDD8(s128 value, s128 pattern);
void func_004D6118(State *);
void *func_00207AB4(void *owner, bool);
void *func_00207CF4(void *owner, bool);
}

inline Holder::Holder(void *c) : vtable(D_006AD958), child(c) {}

struct State {
    Name name;

    State() { func_004D6118(this); }
};

inline State &GetD_00772030()
{
    static State s;
    return s;
}

static inline Name copyName(const Name &name)
{
    return name;
}

static inline s128 zeroBytes(s128 value)
{
    s128 mask;
    /* matching device: compare each byte with the zero register. */
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(value));
    return mask;
}

/* Compares only the bytes that are set in the prefix. */
static inline s32 startsWithLow(s128 value, s128 prefix)
{
    s128 kept = (s128)__builtin_mips5900_pand((DoubleWords)value, (DoubleWords)zeroBytes(zeroBytes(prefix)));
    s128 equal;
    s32 result;
    /* matching device: as asm, the comparison leaves room for the stores of the prefix copy. */
    asm("pceqw %0,%1,%2" : "=r"(equal) : "r"(kept), "r"(prefix));
    /* matching device: reduce the packed equality lanes to one flag. */
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(equal));
    return result;
}

/* The same test. The first call needs another mix of asm and builtins to interleave three stores with it. */
static inline s32 startsWithLowFirst(s128 value, s128 prefix)
{
    s128 mask = zeroBytes(zeroBytes(prefix));
    s128 kept, equal;
    s32 result;
    /* matching device: as asm, the masking lets the first store of the prefix copy follow it. */
    asm("pand %0,%1,%2" : "=r"(kept) : "r"(value), "r"(mask));
    /* matching device: as asm, the comparison lets the second store follow it. */
    asm("pceqw %0,%1,%2" : "=r"(equal) : "r"(kept), "r"(prefix));
    s128 packed = (s128)__builtin_mips5900_ppach((Halves)(s128)0, (Halves)equal);
    /* matching device: reduce the packed equality lanes to one flag. */
    asm("not %0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(packed));
    return result;
}

static inline bool startsWithFirst(const Name &name, const Name &prefix)
{
    return startsWithLowFirst(name.low, prefix.low) && func_0044BDD8(name.high, prefix.high);
}

static inline bool startsWith(const Name &name, const Name &prefix)
{
    return startsWithLow(name.low, prefix.low) && func_0044BDD8(name.high, prefix.high);
}

extern "C" void func_00207D6C(void *owner, const Name &name, s32 mode)
{
    D_006478F0 = name;
    D_00647910 = startsWithFirst(D_006478F0, copyName(D_006DEDB0)) || startsWith(D_006478F0, copyName(D_006DEDD0));
    GetD_00772030().name = Name(0, 0);
    void *child = mode == 0 ? func_00207AB4(owner, true) : func_00207CF4(owner, mode == 1);
    D_006478E0 = new Holder(child);
}
