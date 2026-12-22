#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

/* matching device: nor/sltiu tail of the 128-bit compare */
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
    v4si low, high;

    Key() : low((v4si)(s128)0), high((v4si)(s128)0) {}
    Key(const Key &rhs) { low = rhs.low; high = rhs.high; }
    Key &operator=(const Key &rhs) {
        low = rhs.low;
        high = rhs.high;
        return *this;
    }
    bool operator==(const Key &rhs) const {
        return Eq128((v4si)low, (v4si)rhs.low) && Eq128((v4si)high, (v4si)rhs.high);
    }
};

#define FIELD(type, off) (*(type *)(data + (off)))

extern "C" {
Key func_0035AB88(const char *) throw();
Key func_0020D70C(void *, int, const char *, const char *);
Key func_0020D7F4(void *, int, const char *, Key) throw();
extern const char D_006E0A80[], D_006E0A90[], D_006E0AB8[], D_006E0AD0[];
extern const char D_006E0AE0[], D_006E0AF0[], D_006E0B40[], D_006E0B50[];
extern const char D_006E12B8[], D_006E12F0[], D_006E1300[], D_006E1310[];
extern const char D_006E1320[], D_006E1330[], D_006E1340[], D_006E1350[];
extern const char D_006E1360[], D_006E1378[], D_006E1388[], D_006E1398[];
extern const char D_006E13A8[], D_006E13B8[], D_006E13C8[], D_006E13D8[];
extern const char D_006E13E8[], D_006E1400[], D_006E1418[];
}

static inline Key check_name(const Key &key)
{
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
    Key copy;
    __builtin_memcpy(&copy, &key, sizeof(copy));
    return copy;
}

extern "C" {
void func_004E0C78(void *);
u8 func_0020D8FC(void *, int, const char *, u8);
f32 func_0020D9C8(void *, int, const char *, f32);
void *lua_touserdata(void *, int);
void *func_00381598(void *);

void func_0020FAC4(void *state)
{
    u8 data[0x240];
    func_004E0C78(data);
    FIELD(Key, 0x20) = func_0020D70C(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x40) = func_0020D70C(state, 2, D_006E0AE0, 0);
    FIELD(Key, 0x60) = func_0020D70C(state, 2, D_006E0A80, 0);
    FIELD(Key, 0xb0) = func_0020D70C(state, 2, D_006E0AD0, 0);
    FIELD(void *, 0x80) = lua_touserdata(state, 3);
    FIELD(f32, 0xd0) = func_0020D9C8(state, 2, D_006E0AF0, 0);
    FIELD(Key, 0x90) = func_0020D70C(state, 2, D_006E12F0, 0);
    FIELD(Key, 0xe0) = func_0020D70C(state, 2, D_006E1300, 0);
    FIELD(Key, 0x100) = func_0020D70C(state, 2, D_006E1310, 0);
    FIELD(Key, 0x120) = func_0020D70C(state, 2, D_006E1320, 0);
    FIELD(Key, 0x150) = func_0020D70C(state, 2, D_006E1330, 0);
    FIELD(Key, 0x170) = func_0020D70C(state, 2, D_006E1340, 0);
    FIELD(f32, 0x140) = func_0020D9C8(state, 2, D_006E0B40, FIELD(f32, 0x140));
    FIELD(Key, 0x190) = func_0020D7F4(state, 2, D_006E13E8, check_name(FIELD(Key, 0x190)));
    FIELD(Key, 0x1b0) = func_0020D7F4(state, 2, D_006E0A90, FIELD(Key, 0x1b0));
    FIELD(Key, 0x1d0) = func_0020D7F4(state, 2, D_006E0B50, FIELD(Key, 0x1d0));
    FIELD(Key, 0x1f0) = func_0020D7F4(state, 2, D_006E1400, FIELD(Key, 0x1f0));
    FIELD(u8, 0x210) = func_0020D8FC(state, 2, D_006E1418, FIELD(u8, 0x210));
    FIELD(Key, 0x220) = func_0020D7F4(state, 2, D_006E12B8, FIELD(Key, 0x220));
    func_00381598(data);
}
}
