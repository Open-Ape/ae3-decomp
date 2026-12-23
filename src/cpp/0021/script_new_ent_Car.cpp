#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    /* matching device: reduce all four packed equalities to a scalar test. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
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
    void assign_before_float(const Key &rhs) {
        /* matching device: load the first key half before the next f12 argument. */
        v4si first = rhs.low;
        asm("" : "+r"(first) : : "$f12");
        low = first;
        high = rhs.high;
    }
    bool operator==(const Key &rhs) const {
        return Eq128(low, rhs.low) && Eq128(high, rhs.high);
    }
};

#define FIELD(type, off) (*(type *)(data + (off)))

extern "C" {
Key Octaword_fromText(const char *) throw();
Key script_getName(void *, int, const char *, const char *);
Key script_getNameOr(void *, int, const char *, Key);
extern const char D_006E0A80[], D_006E0AB8[], D_006E0AD0[], D_006E0AE0[];
extern const char D_006E0AF0[], D_006E0B40[], D_006E12F0[], D_006E1350[];
extern const char D_006E1360[], D_006E1378[], D_006E1388[], D_006E1398[];
extern const char D_006E13A8[], D_006E13B8[], D_006E13C8[], D_006E13D8[];
extern const char D_006E13E8[], D_006E14E8[], D_006E14F8[], D_006E1508[];
extern const char D_006E1518[], D_006E1520[], D_006E1530[];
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
void func_004E0D88(void *);
u8 script_getFlag(void *, int, const char *, u8);
f32 script_getNumber(void *, int, const char *, f32);
void *SaruCar2Entity_create(void *);
void *CarEntity_create(void *);

void script_new_ent_Car(void *state)
{
    /* The initializer and subsequent accesses suggest a 16-byte aligned record. */
    u8 data[0x140] __attribute__((aligned(16)));
    func_004E0D88(data);
    FIELD(Key, 0x20) = script_getName(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x40) = script_getName(state, 2, D_006E0AE0, 0);
    FIELD(Key, 0x60) = script_getName(state, 2, D_006E0A80, 0);
    FIELD(Key, 0x80) = script_getName(state, 2, D_006E0AD0, 0);
    FIELD(Key, 0xa0) = script_getName(state, 2, D_006E12F0, 0);
    FIELD(f32, 0xc0) = script_getNumber(state, 2, D_006E0AF0, 0);
    FIELD(f32, 0xc4) = script_getNumber(state, 2, D_006E0B40, FIELD(f32, 0xc4));
    FIELD(u8, 0xc8) = script_getFlag(state, 2, D_006E14E8, FIELD(u8, 0xc8));
    FIELD(Key, 0x120).assign_before_float(script_getNameOr(state, 2, D_006E13E8, check_name(FIELD(Key, 0x120))));

    const char *name = D_006E14F8;
    f32 v = FIELD(f32, 0x110);
    /* matching device: form the field name before setting the state argument. */
    asm("" : "+r"(state) : "r"(name));
    FIELD(f32, 0x110) = script_getNumber(state, 2, name, v);
    FIELD(f32, 0x114) = script_getNumber(state, 2, D_006E1508, FIELD(f32, 0x114));
    FIELD(s32, 0x118) = (s32)script_getNumber(state, 2, D_006E1518, (f32)FIELD(s32, 0x118));
    FIELD(Key, 0xd0) = script_getNameOr(state, 2, D_006E1520, FIELD(Key, 0xd0));
    FIELD(Key, 0xf0) = script_getNameOr(state, 2, D_006E1530, FIELD(Key, 0xf0));
    if (FIELD(u8, 0xc8))
        SaruCar2Entity_create(data);
    else
        CarEntity_create(data);
}
}
