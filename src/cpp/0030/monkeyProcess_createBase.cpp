#include "common.h"
#include "name_compare.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: keep the first half comparison separate from the flag clear. */
static inline bool firstHalf(u128 a, u128 b)
{
    u64 lo = equalWords(a, b);
    s32 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    /* matching device: release the comparison register before clearing the result. */
    __asm__ volatile ("" : "+r"(r));
    return r;
}

struct Name {
    u128 a, b;
    Name() {}
    Name(const Name &o) { __builtin_memcpy(this, &o, sizeof(Name)); }
    const char *suffix() const { return (const char *)this + 8; }
    bool matches(Name o) const
    {
        /* matching device: keep the byte test at the short-circuit join. */
        s32 same;
        bool first = firstHalf(a, o.a);
        same = 0;
        if (first) same = sameName(b, o.b) != 0;
        __asm__("" : "+r"(same));
        return (u8)same;
    }
    bool operator==(Name o) const { return sameName(a, o.a) && sameName(b, o.b); }
    bool empty() const { return emptyName(a) && emptyName(b); }
};

/* The object keeps its default behaviour name at 0x40. */
struct Source { u8 pad[0x40]; Name name; };

extern "C" {
extern Name D_007058B0, D_007058D0, D_007058F0, D_00705910, D_00705930, D_00705950;
extern Name D_00705970, D_00705990, D_007059B0, D_007059D0, D_007059F0, D_00705A10;
extern Name D_00705A30, D_00705A50, D_00705A70, D_00705A90, D_00705AB0, D_00705AD0;
extern Name D_00705AF0, D_00705B10, D_00705B30, D_00705B50, D_00705B70, D_00705B90;
extern Name D_00705BB0, D_00705BD0, D_00705BF0, D_00705C10, D_00705C30, D_00705C50;
extern Name D_00705C70, D_00705C90;
Name Octaword_fromText(const char *);
s32 simd_matchesPattern(u128, u128);
void *monkeyProcess_createNormal(void *, s32, s32, s32, s32);
void *monkeyProcess_createAirborne(void *, s32);
void *monkeyProcess_createBailout(void *, s32, s32, s32, u8);
void *monkeyProcess_createBlowup(void *, s32, s32, s32);
void *monkeyProcess_createCaptain(void *);
void *monkeyProcess_createCity(void *, s32, s32, s32);
void *monkeyProcess_createCovered(void *, const Name &, s32, s32, s32);
void *monkeyProcess_createCursed(void *, s32);
void *monkeyProcess_createDanceWait(void *, s32, s32);
void *monkeyProcess_createFlying(void *, s32, s32, s32);
void *monkeyProcess_createHanger(void *, s32, s32);
void *monkeyProcess_createMgs(void *, s32);
void *monkeyProcess_createMgsBlowup(void *, s32);
void *monkeyProcess_createMgsOcelot(void *, s32);
void *monkeyProcess_createMgsRider(void *, s32, s32);
void *monkeyProcess_createMgsSupport(void *);
void *monkeyProcess_createMonster(void *, s32);
void *monkeyProcess_createOutlaw(void *, s32, s32);
void *monkeyProcess_createPathSequence(void *, s32, u8, s32, s32, s32);
void *monkeyProcess_createRope(void *, u8, s32, s32, s32);
void *monkeyProcess_createSanta(void *, s32, s32, s32);
void *monkeyProcess_createShovel(void *, s32, s32);
void *monkeyProcess_createSticker(void *, s32, s32);
void *monkeyProcess_createTrigger(void *, s32, s32, s32);
void *monkeyProcess_createNothing(void *);
}

typedef char v16qi __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));

/* 0xFF in each byte that is zero in the value. */
static inline u128 zeroBytes(u128 value)
{
    /* matching device: name the hardware zero register so both byte tests share it without a copy. */
    register v16qi zero asm("$0");
    return (u128)__builtin_mips5900_pceqb((v16qi)value, zero);
}

/* Compares only the bytes that the pattern sets. */
static inline bool headMatches(u128 value, u128 pattern)
{
    u128 mask = zeroBytes(zeroBytes(pattern));
    u128 head;
    v4si eq;
    s32 same;
    /* matching device: an asm input costs no latency, which places the pattern load after its address. */
    asm("pand %0,%1,%2" : "=r"(head) : "r"(value), "r"(mask));
    /* matching device: as above. */
    asm("pceqw %0,%1,%2" : "=r"(eq) : "r"(head), "r"(pattern));
    /* matching device: reduce the packed words with the inverted halfword mask. */
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(eq));
    return same;
}

/* True when the key begins with the pattern. */
static inline bool startsWith(const Name &key, Name pattern)
{
    return headMatches(key.a, pattern.a) && simd_matchesPattern(key.b, pattern.b);
}

/* Creates the behaviour named by the key, or by the source object when no key is given. */
extern "C" void *monkeyProcess_createBase(const Name &name, const Source *source, void *owner, s32 a, s32 b, s32 c)
{
    Name key = name.empty() ? source->name : name;
    if (key.empty() || key == D_007058B0)
        return monkeyProcess_createNormal(owner, a, b, c, 0);
    if (key == D_007058D0)
        return monkeyProcess_createAirborne(owner, a);
    if (key == D_007058F0)
        return monkeyProcess_createBailout(owner, a, b, c, 0);
    if (key == D_00705910)
        return monkeyProcess_createBailout(owner, a, b, c, 1);
    if (key == D_00705930)
        return monkeyProcess_createBlowup(owner, b, c, 0);
    if (key.matches(D_00705950))
        return monkeyProcess_createBlowup(owner, b, c, 1);
    if (key == D_00705970)
        return monkeyProcess_createCaptain(owner);
    if (key == D_00705990)
        return monkeyProcess_createCity(owner, a, b, c);
    if (startsWith(key, D_007059B0)) {
        Name part = Octaword_fromText(key.suffix());
        return monkeyProcess_createCovered(owner, part, a, b, c);
    }
    if (key.matches(D_007059D0))
        return monkeyProcess_createCursed(owner, a);
    if (key == D_007059F0)
        return monkeyProcess_createNormal(owner, a, b, c, 4);
    if (key == D_00705A10)
        return monkeyProcess_createDanceWait(owner, a, c);
    if (key == D_00705A30)
        return monkeyProcess_createFlying(owner, a, b, c);
    if (key == D_00705A50)
        return monkeyProcess_createHanger(owner, a, c);
    if (key == D_00705A70)
        return monkeyProcess_createMgs(owner, b);
    if (key == D_00705A90)
        return monkeyProcess_createMgsBlowup(owner, b);
    if (key == D_00705AB0)
        return monkeyProcess_createMgsOcelot(owner, a);
    if (key == D_00705AD0)
        return monkeyProcess_createMgsRider(owner, b, c);
    if (key == D_00705AF0)
        return monkeyProcess_createMgsSupport(owner);
    if (key == D_00705B10)
        return monkeyProcess_createMonster(owner, b);
    if (key == D_00705B30)
        return monkeyProcess_createOutlaw(owner, a, b);
    if (key == D_00705B50)
        return monkeyProcess_createPathSequence(owner, 0, 0, a, b, c);
    if (key == D_00705B70)
        return monkeyProcess_createPathSequence(owner, 0, 1, a, b, c);
    if (key == D_00705B90)
        return monkeyProcess_createPathSequence(owner, 1, 0, a, b, c);
    if (key == D_00705BB0)
        return monkeyProcess_createPathSequence(owner, 1, 1, a, b, c);
    if (key == D_00705BD0)
        return monkeyProcess_createRope(owner, 0, a, b, c);
    if (key == D_00705BF0)
        return monkeyProcess_createRope(owner, 1, a, b, c);
    if (key == D_00705C10)
        return monkeyProcess_createSanta(owner, a, b, c);
    if (key == D_00705C30)
        return monkeyProcess_createShovel(owner, b, c);
    if (key == D_00705C50)
        return monkeyProcess_createSticker(owner, a, c);
    if (key == D_00705C70)
        return monkeyProcess_createNormal(owner, a, b, c, 3);
    if (key == D_00705C90)
        return monkeyProcess_createTrigger(owner, a, b, c);
    return monkeyProcess_createNothing(owner);
}
