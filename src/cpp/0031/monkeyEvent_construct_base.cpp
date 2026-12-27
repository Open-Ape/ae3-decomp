#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

static inline v8hi compareWords(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(u128)0, (v8hi)t);
    return p;
}

static inline s32 equalHalf(u128 a, u128 b)
{
    v8hi p = compareWords(a, b);
    u128 bits = (u128)p;
    s32 r;
    u64 n = ~(u64)bits;
    /* matching device: test all packed comparisons without branching. */
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(n));
    return r;
}

static inline s32 compareAndCopyLow(u128 a, u128 b, u128 &copy)
{
    v8hi p = compareWords(a, b);
    u128 bits = (u128)p;
    /* matching device: reduce the second low half in t6. */
    register s32 r asm("t6");
    u64 n = ~(u64)bits;
    /* matching device: keep the low half live through the pack before saving it. */
    asm("" : "+r"(b) : "r"(p));
    copy = b;
    /* matching device: test all packed comparisons without branching. */
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(n));
    return r;
}

/* Each lookup key spans two consecutive quadwords. */
struct Name {
    u128 a, b;
};

struct Item {
    u8 pad[0x40];
    Name name;
};

static inline bool compareSecond(const Item *item, Name &copy, const Name &in)
{
    /* matching device: hold the second key in t5 during the low comparison. */
    register u128 low asm("t5") = in.a;
    u128 high = in.b;
    s32 eq = compareAndCopyLow(item->name.a, low, copy.a);
    /* matching device: defer the copy until the first comparison. */
    asm("" : "+r"(high) : "r"(eq));
    copy.b = high;
    return eq && equalHalf(item->name.b, high);
}

static inline bool compareFirst(const Item *item, Name &copy, const Name &in)
{
    u128 low = in.a;
    u128 high = in.b;
    u128 p;
    /* matching device: keep the first compare and pack together before the low copy. */
    asm("pceqw %0,%1,%2\n\tppach %0,$0,%0" : "=r"(p) : "r"(item->name.a), "r"(low));
    copy.a = low;
    s32 eq;
    /* matching device: postpone the inversion until the low copy is stored. */
    asm("" : "+r"(p) : "m"(copy.a));
    u64 n = ~(u64)p;
    /* matching device: test all packed comparisons without branching. */
    asm("sltiu %0,%1,1" : "=r"(eq) : "r"(n));
    /* matching device: keep the last write in the branch delay slot. */
    asm("" : "+r"(high) : "r"(eq));
    copy.b = high;
    return eq && equalHalf(item->name.b, high);
}

/* Field roles inferred from the initial stores and the update in monkeyEvent_restart. */
struct Entry {
    Item *item;
    u8 matched;
    u8 pad5[3];
    s32 type;
    u8 flag;
    u8 padD[3];
    f32 value;
    f32 offset;
    bool active;
    u8 pad19[3];
};

extern const Name D_00706EC0, D_00706EE0;
extern "C" s32 stage_isSnakeGame(void);
extern "C" void monkeyEvent_restart(u8 *, u8);

extern "C" void monkeyEvent_construct_base(Entry *self, Item *item, s32 type, s32 flag)
{
    self->type = type;
    self->flag = flag;
    self->active = true;
    self->item = item;
    self->value = 0.0f;
    /* matching device: take the flag address before the key comparisons. */
    u8 *matched = &self->matched;
    Name first, second;
    bool yes = false;
    if (stage_isSnakeGame() ||
        compareFirst(item, first, D_00706EC0) || compareSecond(item, second, D_00706EE0))
        yes = true;
    *matched = yes;
    monkeyEvent_restart((u8 *)self, 0);
}
