/* Two copies of one routine. Each picks the reward named by a stored name, or the kind or variant that a record's own
 * name maps to. Names are inferred. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* Each name is compared as two groups of four words. */
static inline s32 equalHalf(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    /* matching device: test the inverted 64-bit mask. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

struct Name {
    u128 lo, hi;
    bool operator==(const Name &other) const { return equalHalf(lo, other.lo) && equalHalf(hi, other.hi); }
    bool operator!=(const Name &other) const { return !(*this == other); }
};

struct Output {
    s32 id;
    Name name;
    bool is(s32 other) const { return id == other; }
};

/* matching device: writing the variant through a union keeps the store before the name loads. */
union Variant {
    s32 id;
    u128 quad;
};

struct Choice {
    s32 kind, variant;
    Name name;
    void setVariant(s32 id) { ((Variant *)&variant)->id = id; }
};

struct Record {
    u8 pad[0x68];
    Name *name;
};

struct Game {
    u8 pad[0x38];
    s32 mode;
};

extern "C" {
extern Name D_006E89E0, D_006E8A00, D_006E8A20, D_006E8A40;
extern Game D_00649910;
s32 *func_002716BC();
Name *func_003714A0(Name *, s32 *, const Name &);
Record *func_00290F68(const Name *);
void func_004F24E4(Output *, const char *);
void func_004F2578(Output *, const char *);
}

/* Is this a demo disc? The Japanese version compares the language number, the later versions keep the answer in a flag. */
#ifdef VERSION_SCPS_15096
extern "C" s32 D_006354CC;
static inline bool isDemo() { return D_006354CC == 1; }
#else
extern "C" u8 D_00647930;
static inline bool isDemo() { return D_00647930; }
#endif

/* matching device: always inline the shared body, so that each routine keeps its own copy. */
static inline void pickReward(Choice *, const Name *) __attribute__((always_inline));
static inline void pickReward(Choice *out, const Name *id)
{
    Name current, key, next;
    Output kind, variant;
    Game *game = &D_00649910;
    out->kind = 0;
    out->variant = 0;
    out->name.lo = 0;
    out->name.hi = 0;
    s32 *table = func_002716BC();
    func_003714A0(&current, table, key = D_006E89E0);
    if (current == (key = D_006E8A00) && game->mode == 1) {
        const Name *reward = &D_006E8A20;
        out->setVariant(7);
        u128 lo = D_006E8A20.lo;
        u128 hi = reward->hi;
        /* matching device: load the high half first, before any of the stores. */
        asm("" : "+r"(lo), "+r"(hi));
        next.lo = lo;
        next.hi = hi;
        out->name = next;
        return;
    }
    Name *name = func_00290F68(id)->name;
    if (!isDemo()) {
        if (*name != current)
            return;
        func_003714A0(&next, table, key = D_006E8A40);
        if (next == current)
            return;
    }
    func_004F24E4(&kind, (const char *)name);
    if (!kind.is(12)) {
        out->kind = kind.id;
        out->name = kind.name;
        return;
    }
    func_004F2578(&variant, (const char *)name);
    if (!variant.is(8)) {
        out->variant = variant.id;
        out->name = variant.name;
    }
}

extern "C" void func_00235324(Choice *out, const Name *id) { pickReward(out, id); }
extern "C" void func_00235560(Choice *out, const Name *id) { pickReward(out, id); }
