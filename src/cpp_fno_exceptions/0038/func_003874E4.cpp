// func_003874E4: builds the effect emitter (or, for one name, the plain effect object) selected by a 32-byte name.
// The name is compared with fourteen constant names in turn. Returns 0 when none matches.
// Field and type names are inferred from their use here.
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

// Packs the four word masks of a == b into 64 bits.
static inline u64 EqualMask(u128 a, u128 b)
{
    v4si mask = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi packed = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)mask);
    __int128_t wide = (__int128_t)packed;
    return wide;
}

static inline bool Equal(u128 a, u128 b)
{
    s32 result;
    u64 different = ~EqualMask(a, b);
    /* matching device: keep the zero test as a value instead of folding it into the branch. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(different));
    return result;
}

static inline bool EqualFirst(u128 a, u128 b)
{
    s32 result;
    /* matching device: the same test with nor and sltiu kept together, which frees the first branch's delay slot. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(EqualMask(a, b)));
    return result;
}

struct Name {
    u128 q[2];
    Name() {}
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
    bool isFirst(const Name &o) const { return EqualFirst(q[0], o.q[0]) && EqualFirst(q[1], o.q[1]); }
    bool operator==(const Name &o) const { return Equal(q[0], o.q[0]) && Equal(q[1], o.q[1]); }
};

extern "C" {
void *_Znwj(u32);
void ScreenLauncherEntity_construct(void *, const Name *, const Name *, void *, const char *, const Name *);
void TravelDemoManagerEntity_006B7198_construct(void *, const Name *);
void *func_002A7C5C(const char *, const char *, void (*)(), s32);
void func_003895F0();
void func_0038962C();
void *func_00228230(s32);
void *func_0029C2D8();
void *func_0029BAD4(s32);
void *func_0029BE0C();
void Octaword_fromText(Name *, const char *);
s32 func_0038864C(const char *);
extern char D_0071D288[], D_0071D590[], D_0071D5A0[], D_0071D5B8[], D_0071D5C8[], D_0071D5D8[], D_0071D220[];
extern char D_0071D5F0[];
extern const Name D_0071D3D0, D_0071D3F0, D_0071D410, D_0071D430, D_0071D450, D_0071D470, D_0071D490;
extern const Name D_0071D4B0, D_0071D4D0, D_0071D4F0, D_0071D510, D_0071D530, D_0071D550, D_0071D570;
}

struct Emitter {
    u8 data[0x120];
    Emitter(const Name *a, const Name *b, void *f, const char *n, const Name *d)
    {
        ScreenLauncherEntity_construct(this, a, b, f, n, d);
    }
};
struct Plain {
    u8 data[0xB0];
};

extern "C" void *func_003874E4(const Name *a, const Name *b, const Name *kind, const Name *d)
{
    Name key0(D_0071D3D0);
    if (kind->isFirst(key0)) {
        return new Emitter(a, b, func_002A7C5C(D_0071D288, D_0071D590, func_003895F0, 0), D_0071D5A0, d);
    }
    Name key1(D_0071D3F0);
    if (*kind == key1) {
        return new Emitter(a, b, func_002A7C5C(D_0071D288, D_0071D5B8, func_0038962C, 0), D_0071D5C8, d);
    }
    Name key2(D_0071D410);
    if (*kind == key2) {
        return new Emitter(a, b, func_00228230(0), 0, d);
    }
    Name key3(D_0071D430);
    if (*kind == key3) {
        return new Emitter(a, b, func_00228230(1), 0, d);
    }
    Name key4(D_0071D450);
    if (*kind == key4) {
        return new Emitter(a, b, func_00228230(2), 0, d);
    }
    Name key5(D_0071D470);
    if (*kind == key5) {
        return new Emitter(a, b, func_00228230(3), 0, d);
    }
    Name key6(D_0071D490);
    if (*kind == key6) {
        return new Emitter(a, b, func_0029C2D8(), 0, d);
    }
    Name key7(D_0071D4B0);
    if (*kind == key7) {
        return new Emitter(a, b, func_0029BAD4(0), 0, d);
    }
    Name key8(D_0071D4D0);
    if (*kind == key8) {
        return new Emitter(a, b, func_0029BAD4(1), 0, d);
    }
    Name key9(D_0071D4F0);
    if (*kind == key9) {
        return new Emitter(a, b, func_0029BAD4(2), 0, d);
    }
    Name key10(D_0071D510);
    if (*kind == key10) {
        return new Emitter(a, b, func_0029BAD4(3), 0, d);
    }
    Name key11(D_0071D530);
    if (*kind == key11) {
        return new Emitter(a, b, func_0029BE0C(), D_0071D5D8, d);
    }
    Name key12(D_0071D550);
    if (*kind == key12) {
        Plain *p = (Plain *)_Znwj(0xB0);
        Name name;
        Octaword_fromText(&name, D_0071D220);
        TravelDemoManagerEntity_006B7198_construct(p, &name);
        return p;
    }
    Name key13(D_0071D570);
    if (*kind == key13) {
        if (func_0038864C(D_0071D5F0))
            return new Emitter(a, b, 0, D_0071D5F0, d);
    }
    return 0;
}
