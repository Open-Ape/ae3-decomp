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
Key func_0035AB88(const char *) throw();
Key func_0020D70C(void *, int, const char *, const char *);
Key func_0020D7F4(void *, int, const char *, Key);
extern const char D_006E0AB8[], D_006E0AE0[], D_006E1350[], D_006E1360[];
extern const char D_006E1378[], D_006E1388[], D_006E1398[], D_006E13A8[];
extern const char D_006E13B8[], D_006E13C8[], D_006E13D8[], D_006E13E8[];
extern const char D_006E1560[], D_006E1570[], D_006E1580[], D_006E1590[];
}

static inline Key check_name(const Key &key)
{
    /* Stop constructing names on the first match. Every path returns the input key. */
    (void)(key == Key() ||
        key == func_0035AB88(D_006E1350) ||
        key == func_0035AB88(D_006E1360) ||
        key == func_0035AB88(D_006E1378) ||
        key == func_0035AB88(D_006E1388) ||
        key == func_0035AB88(D_006E1398) ||
        key == func_0035AB88(D_006E13A8) ||
        key == func_0035AB88(D_006E13B8) ||
#ifndef VERSION_SCPS_15096
        key == func_0035AB88(D_006E13C8) ||
#endif
        key == func_0035AB88(D_006E13D8));
    return key;
}

extern "C" {
void func_004E1504(void *);
void *func_0037802C(void *);

/* Reads the script table at stack index 2 into a creation record and passes it on. */
void func_00210E68(void *state)
{
    u8 data[0x100];
    func_004E1504(data);
    FIELD(Key, 0x00) = func_0020D70C(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x20) = func_0020D70C(state, 2, D_006E0AE0, 0);
    FIELD(Key, 0x60) = func_0020D70C(state, 2, D_006E1560, 0);
    FIELD(Key, 0x80) = func_0020D70C(state, 2, D_006E1570, 0);
    FIELD(Key, 0xa0) = func_0020D70C(state, 2, D_006E1580, 0);
    FIELD(Key, 0xc0) = func_0020D70C(state, 2, D_006E1590, 0);
    FIELD(Key, 0xe0) = func_0020D7F4(state, 2, D_006E13E8, check_name(FIELD(Key, 0xe0)));
    func_0037802C(data);
}
}
