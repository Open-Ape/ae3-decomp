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

    bool empty() const { return equalHalf(lo, 0) && equalHalf(hi, 0); }

    bool operator==(const Name &other) const
    {
        return equalHalf(lo, other.lo) && equalHalf(hi, other.hi);
    }
};

/* State and stage fields are inferred from the branch and lookup offsets. */
struct State {
    s32 active;
    u8 pad04[0x44];
    s32 field48;
    u8 pad4C[0x1C];
    s32 field68;
    u8 pad6C[0x44];
    s32 fieldB0;
};
struct Stage { Name key; Name *name; };
struct StatusMarshaler { void apply(); };

extern "C" {
extern State D_00649910;
extern const Name D_006E97C0, D_006E97E0, D_006E9800, D_006E9820;
extern const Name D_006E9840, D_006E9860, D_006E9880, D_006E98A0;
extern const Name D_006E98C0, D_006E98E0, D_006E9900, D_006E9920;
extern const Name D_006E9940, D_006E9960, D_006E9980, D_006E99A0;
extern const Name D_006E99C0, D_006E99E0;
void *func_002716BC();
void *func_00271668();
StatusMarshaler *func_0029BDFC();
void func_00237C64(StatusMarshaler *);
void _ZdlPv(void *);
void func_00236B78();
void func_00283EA8();
void func_00363A68();
void func_00363AA0();
void func_001EAB00(s32);
void func_0036825C(s32);
s64 GetTimerSystemTime();
void TimerBusClock2USec(s64, s32 *, s32 *);
void func_00371424(void *, const Name &, s32);
Name *func_003714A0(Name *, void *, const Name &);
s32 func_0025C8D0(const Name &, s32);
s32 func_003713F8(void *, const Name &);
void *func_0021AEC0(const Name &, s32, s32);
void func_002707C8();
void func_0023736C();
void func_003714F4(void *, const Name &, const Name &);
Stage *func_00290E3C(const Name *);
void *func_0022051C(Name *, s32);
void *func_0020C2F4(Name *, s32);
}

/* matching device: retain the low-byte flag inversion before testing it. */
static inline bool unset(void *table, const Name &name)
{
    return (u8)func_003713F8(table, name) ^ 1;
}

static inline void enable(void *table, const Name &name)
{
    /* matching device: prepare the third argument during the name copy. */
    register s32 on asm("a2") = 1;
    func_00371424(table, name, on);
}

extern "C" void *func_00237FC0()
{
    Name current, key, next, value, last;
    s32 seconds, micros;
    State *state = &D_00649910;
    void *table = func_002716BC();
    void *flags = func_00271668();
    StatusMarshaler *status = func_0029BDFC();
    if (status) {
        status->apply();
        func_00237C64(status);
        _ZdlPv(status);
    }

    func_00236B78();
    func_00283EA8();
    if (!state->active) {
        func_00363A68();
        func_001EAB00(0);
    } else {
        func_00363AA0();
        func_001EAB00(1);
    }

    func_0036825C(state->fieldB0);
    TimerBusClock2USec(GetTimerSystemTime(), &seconds, &micros);
    void *dest = func_00271668();
    func_00371424(dest, current = D_006E97C0, seconds);
    dest = func_00271668();
    enable(dest, current = D_006E97E0);
    func_003714A0(&current, table, key = D_006E9800);
    if (func_0025C8D0(key = D_006E9820, 0))
        enable(flags, next = D_006E9840);

    if (current == (next = D_006E9860) && unset(table, key = D_006E9880)) {
        func_00371424(table, value = D_006E98A0, 1);
        return func_0021AEC0(value = D_006E98C0, 0, 0);
    }
    if (current == (value = D_006E98E0)) {
        func_003714A0(&next, table, key = D_006E9900);
        s32 count = func_003713F8(table, key = D_006E9920);
        enable(flags, key = D_006E9940);
        if (next.empty() || count > 0)
            enable(flags, key = D_006E9960);
        if (next.empty()) {
            func_003714A0(&key, table, last = D_006E9980);
            func_002707C8();
            func_0023736C();
            func_003714F4(table, last = D_006E99A0, key);
            func_00371424(table, last = D_006E99C0, count + 1);
            return func_00237FC0();
        }
        return func_0022051C(func_00290E3C(&next)->name, 0);
    }
    last = D_006E99E0;
    return func_0020C2F4(&last, 0);
}
