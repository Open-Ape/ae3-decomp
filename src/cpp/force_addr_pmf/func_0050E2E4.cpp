// func_0050E2E4: dispatches a message to the first of two handlers (a function-local static table built on first
// use) whose mask bit is set in the object's flags at +8 and whose key equals *key.
typedef unsigned int u128 __attribute__((mode(TI)));
typedef int s32;
typedef unsigned long long u64;
typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

static inline s32 Eq128(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}

struct X;
typedef void (X::*Fn)(const u128 *, int);
struct X {
    int unk0;
    int unk4;
    int flags;
};
struct Entry {
    u128 key;
    int mask;
    Fn fn;
};
extern const u128 D_006EBE80, D_006EBEA0;
extern const Fn D_006EBE90, D_006EBEB0;
extern "C" void func_0050E2E4(X *self, const u128 *key, int arg)
{
    static Entry table[2] = {
        { D_006EBE80, 1, D_006EBE90 },
        { D_006EBEA0, 2, D_006EBEB0 },
    };
    for (int i = 0; i < 2; i++) {
        if ((table[i].mask & self->flags) && Eq128(table[i].key, *key)) {
            (self->*table[i].fn)(key, arg);
            return;
        }
    }
}
