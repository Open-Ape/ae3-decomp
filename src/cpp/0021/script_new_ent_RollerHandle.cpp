#include "common.h"
#include "m2c_ee_packed.h"

static inline s32 equalHalf(s128 a, s128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 same;
    /* matching device: test all four packed comparison flags at once. */
    u64 inv = ~(u64)packed;
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(inv));
    return same;
}

static inline s32 equalLow(s128 a, s128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 same;
    /* matching device: keep t1 available for the default point copy in the delay slot. */
    u64 inv = ~(u64)packed;
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(inv) : "t1");
    return same;
}

struct Key {
    s128 low, high;
    Key() : low(0), high(0) {}
    Key(const Key &other) : low(other.low), high(other.high) {}
    bool operator==(const Key &other) const {
        return equalLow(low, other.low) && equalHalf(high, other.high);
    }
    bool operator!=(const Key &other) const { return !(*this == other); }
};

/* The lookup returns two vector fields at offsets 0x20 and 0x30. */
struct Points { u8 pad[32]; s128 first, second; };

struct lua_State;
struct Entry510;

extern "C" {
Key Octaword_fromText(const char *) throw();
Key script_getName(lua_State *, s32, const char *, const char *);
s32 script_findPlacement(const Key &);
extern const char D_006E1B50[], D_006E1CE0[], D_006E1CF0[], D_006E1D00[];
extern const char D_006E1D10[], D_006E1D20[], D_006E1A28[], D_006E1A38[];
f32 script_getNumber(lua_State *, s32, const char *, f32);
Entry510 *func_003823F8(s32, s32, s32, s32, u128, u128,
                        const Key &, const Key &, f32, f32, f32, f32);

void script_new_ent_RollerHandle(lua_State *state, const char *a, const char *b, const char *c)
{
    Key first = Octaword_fromText(a);
    Key second = Octaword_fromText(b);
    Key source = Octaword_fromText(c);
    Key d = script_getName(state, 2, D_006E1B50, 0);
    f32 f1 = script_getNumber(state, 2, D_006E1CE0, 0.0f);
    f32 f0 = script_getNumber(state, 2, D_006E1CF0, 0.1f);
    Key e = script_getName(state, 2, D_006E1D00, 0);
    f32 f2 = script_getNumber(state, 2, D_006E1D10, 1.0f);
    f32 f3 = script_getNumber(state, 2, D_006E1D20, 1.0f);
    Key f = script_getName(state, 2, D_006E1A28, 0);
    Key g = script_getName(state, 2, D_006E1A38, 0);
    /* matching device: pack the two default points from scalar lanes. */
    s128 xy = m2c_ee_ppacw_bits(0.0f, 0.0f);
    s128 zw = m2c_ee_ppacw_bits(1.0f, 0.0f);
    s128 x = m2c_ee_ppacw(zw, xy);
    s128 y = x;
    if (source != Key()) {
        Points *p = (Points *)script_findPlacement(source);
        x = p->first;
        y = p->second;
    }
    func_003823F8((s32)&first, (s32)&second, (s32)&e, (s32)&d, x, y, f, g, f0, f1, f2, f3);
}
}
