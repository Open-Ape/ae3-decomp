#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

static inline u64 EqualMask(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    return (u64)w;
}

/* matching device: nor/sltiu tail of the 128-bit compare */
static inline s32 AllSet(u64 mask)
{
    u64 inverted = ~mask;
    s32 r;
    asm("sltiu %0,%1,1" : "=r"(r) : "r"(inverted));
    return r;
}

/* matching device: the same tail with its result in t7. The t6 clobber keeps the clear of
   the && result behind the compare. */
static inline s32 AllSetFirst(u64 mask)
{
    register s32 flag asm("$15");
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(flag) : "r"(mask) : "$14");
    s32 r = flag;
    return r;
}

struct Key {
    v4si low, high;

    Key() : low((v4si)(s128)0), high((v4si)(s128)0) {}
    Key(const Key &rhs) { __builtin_memcpy(this, &rhs, sizeof(Key)); }
    Key &operator=(const Key &rhs) {
        low = rhs.low;
        high = rhs.high;
        return *this;
    }
    bool operator==(const Key &rhs) const {
        return AllSetFirst(EqualMask(low, rhs.low)) && AllSet(EqualMask(high, rhs.high));
    }
};

#define FIELD(type, off) (*(type *)(data + (off)))

extern "C" {
Key Octaword_fromText(const char *) throw();
Key script_getName(void *, int, const char *, const char *);
Key script_getNameOr(void *, int, const char *, Key);
extern const char D_006E0AB8[], D_006E0AE0[], D_006E1350[], D_006E1360[];
extern const char D_006E1378[], D_006E1388[], D_006E1398[], D_006E13A8[];
extern const char D_006E13B8[], D_006E13C8[], D_006E13D8[], D_006E13E8[];
extern const char D_006E1560[], D_006E1570[], D_006E1580[], D_006E1590[];
}

static inline Key check_name(const Key &key)
{
    /* Stop constructing names on the first match. Every path returns the input key. */
    (void)(key == Key() ||
        key == Octaword_fromText(D_006E1350) ||
        key == Octaword_fromText(D_006E1360) ||
        key == Octaword_fromText(D_006E1378) ||
        key == Octaword_fromText(D_006E1388) ||
        key == Octaword_fromText(D_006E1398) ||
        key == Octaword_fromText(D_006E13A8) ||
        key == Octaword_fromText(D_006E13B8) ||
#ifndef VERSION_SCPS_15096
        key == Octaword_fromText(D_006E13C8) ||
#endif
        key == Octaword_fromText(D_006E13D8));
    return key;
}

extern "C" {
void func_004E1504(void *);
void *InfraredRaysEntity_create(void *);

/* Reads the script table at stack index 2 into a creation record and passes it on. */
void script_new_ent_InfraredRaysEntity(void *state)
{
    u8 data[0x100];
    func_004E1504(data);
    FIELD(Key, 0x00) = script_getName(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x20) = script_getName(state, 2, D_006E0AE0, 0);
    FIELD(Key, 0x60) = script_getName(state, 2, D_006E1560, 0);
    FIELD(Key, 0x80) = script_getName(state, 2, D_006E1570, 0);
    FIELD(Key, 0xa0) = script_getName(state, 2, D_006E1580, 0);
    FIELD(Key, 0xc0) = script_getName(state, 2, D_006E1590, 0);
    FIELD(Key, 0xe0) = script_getNameOr(state, 2, D_006E13E8, check_name(FIELD(Key, 0xe0)));
    InfraredRaysEntity_create(data);
}
}
