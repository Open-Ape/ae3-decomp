typedef int v4si __attribute__((vector_size(16)));
typedef int s32;
typedef short v8hi __attribute__((vector_size(16)));
typedef unsigned long u64;
static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}

struct Key {
    v4si q0;
    v4si q1;
    bool IsZero() { return Eq128(q0, (v4si)(__int128_t)0) && Eq128(q1, (v4si)(__int128_t)0); }
};

struct Entry {
    s32 v[7];
    Entry() {}
};

struct Source {
    Key pad000[3];
    Key k060;
    Key pad080;
    Key k0A0;
    Key k0C0;
    Key k0E0;
    Key k100;
    Key pad120[3];
    Key k180;
    Key k1A0;
    Key k1C0;
    Key pad1E0[10];
    Key k320;
};

struct List {
    Entry *entries;
    s32 count;
};

static inline bool IsZero(const v4si &a, const v4si &b) { return Eq128(a, (v4si)(__int128_t)0) && Eq128(b, (v4si)(__int128_t)0); }
extern "C" void *func_00317944(const Key *);
extern "C" Entry func_00311184(void *, s32, s32);

extern "C" void func_00311B8C(List *list, Source *src)
{
    Entry tmp[9];
    s32 i;

    list->count = 0;
    if (!IsZero(src->k100.q0, src->k100.q1)) tmp[list->count++] = func_00311184(func_00317944(&src->k100), 4, 0);
    if (!IsZero(src->k1C0.q0, src->k1C0.q1)) tmp[list->count++] = func_00311184(func_00317944(&src->k1C0), 2, 0);
    if (!IsZero(src->k060.q0, src->k060.q1)) tmp[list->count++] = func_00311184(func_00317944(&src->k060), 3, 0);
    if (!IsZero(src->k180.q0, src->k180.q1)) tmp[list->count++] = func_00311184(func_00317944(&src->k180), 1, 0);
    if (!IsZero(src->k1A0.q0, src->k1A0.q1)) tmp[list->count++] = func_00311184(func_00317944(&src->k1A0), 1, 0);
    if (!IsZero(src->k320.q0, src->k320.q1)) tmp[list->count++] = func_00311184(func_00317944(&src->k320), 0, 1);
    if (!IsZero(src->k0A0.q0, src->k0A0.q1)) tmp[list->count++] = func_00311184(func_00317944(&src->k0A0), 0, 0);
    if (!IsZero(src->k0C0.q0, src->k0C0.q1)) tmp[list->count++] = func_00311184(func_00317944(&src->k0C0), 0, 0);
    if (!IsZero(src->k0E0.q0, src->k0E0.q1)) tmp[list->count++] = func_00311184(func_00317944(&src->k0E0), 0, 0);
    Entry *entries = new Entry[list->count];
    list->entries = entries;
    s32 n = list->count;
    for (i = 0; i < n; i++) entries[i] = tmp[i];
}
