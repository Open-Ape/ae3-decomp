// Hash-table lookup: returns the value stored under a 32-byte key (two u128 halves), or 0 if the key is not in
// the table. The bucket is (func_0036CFD0(k.a) + func_0036CFD0(k.b)) & 0x7F, as in the insert func_0036D610 and
// the remove func_005B9CDC of the same table; the chain is walked through node->next and keys are compared by
// value with the pceqw / ppach / nor / sltiu 128-bit equality test.
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

extern "C" u8 func_0036CFD0(u128);

/* First half of the key compare, written like the bucket-head compare of func_005B9CDC: nor is the recipe asm,
 * the == 0 test is plain C. The dead store to lo keeps the then-block two insns long through the early
 * if-conversion passes; flow deletes it, so only the if-conversion after combine turns the branch into
 * "sltiu", which is then neither folded into the beqz nor kept from pairing with the "sq" in its delay slot. */
static inline s64 EqLo(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    u64 n;
    __asm__("nor %0,$0,%1" : "=r"(n) : "r"(lo));
    s64 r = 0;
    if (n == 0) {
        r = 1;
        lo = 0;
    }
    return r;
}

/* Second half: nor and sltiu as two separate recipe asm statements; the result lives in t7. */
static inline s32 Eq128(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    u64 n;
    register s32 r asm("$15");
    __asm__("nor %0,$0,%1" : "=r"(n) : "r"(lo));
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(n));
    return r;
}

struct Key {
    u128 a;
    u128 b;
};

static inline s32 operator==(Key x, Key y)
{
    return EqLo(x.a, y.a) && Eq128(x.b, y.b);
}

static inline u32 Hash2(Key k)
{
    return func_0036CFD0(k.a) + func_0036CFD0(k.b);
}

static inline u32 Hash(Key k)
{
    return Hash2(k) & 0x7F;
}

struct Node {
    Key key;
    s32 value;
    Node *next;
};

struct Table {
    Node *buckets[128];
};

static inline s32 Find(Table *t, Key k)
{
    Node *n;
    for (n = t->buckets[Hash(k)]; n != 0; n = n->next) {
        if (n->key == k)
            return n->value;
    }
    return 0;
}

extern "C" s32 func_0036D6F4(Table **pt, const Key *key)
{
    return Find(*pt, *key);
}
