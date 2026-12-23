#include "common.h"
#include "m2c_ee_packed.h"

static inline s32 equalHalf(s128 a, s128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 inv = ~(u64)packed;
    s32 same;
    /* matching device: test all four packed comparison flags at once. */
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(inv));
    return same;
}

/* The packed key consists of two 128-bit halves. */
struct Key {
    s128 low, high;
    Key() {}
    Key(const Key &other) : low(other.low), high(other.high) {}
    bool operator==(const Key &other) const {
        return equalHalf(low, other.low) && equalHalf(high, other.high);
    }
    Key &operator=(const Key &rhs) {
        low = rhs.low;
        high = rhs.high;
        return *this;
    }
};

static inline s128 packX(f32 zero, f32 x)
{
    /* matching device: take the float bits through t7 before packing the low pair. */
    register f32 v asm("t7") = x;
    return m2c_ee_ppacw_bits(zero, v);
}

static inline s128 join(s128 upper, s128 lower)
{
    /* matching device: keep the second vector in a temporary register. */
    return m2c_ee_ppacw_bits(upper, lower);
}

struct lua_State;

/* Layout inferred from the Lua field names and the final byte store. */
struct Config {
    Key entity, function, parameter;
    s128 argument0, argument1;
    Key event;
    f32 atWhen;
    Key targetEntity, effect, rollerEntity;
    u8 invokeMask;
};

extern "C" {
extern const char D_006E1648[], D_006E2B60[], D_006E2B70[], D_006E2B78[], D_006E2B80[];
extern const char D_006E2B88[], D_006E2B90[], D_006E2B98[], D_006E2BA8[], D_006E2BB0[];
extern const char D_006E2BC0[], D_006E2BD0[], D_006E2BD8[], D_006E2BF0[], D_006E2C00[];
extern const char D_006E2C10[], D_006E2C20[];
extern const Key D_006E2B40;

Key Octaword_fromText(const char *) throw();
Key script_getNameOr(lua_State *, int, const char *, Key);
f32 script_getNumber(lua_State *, int, const char *, f32);
void *func_00373764(const Config &);
void lua_pushlightuserdata(lua_State *, void *);
void func_004E0548(Config *);

s32 script_c_ctrl_value(lua_State *state)
{
    Config data;
    func_004E0548(&data);
    /* The initializer leaves the first key untouched. The lookup still uses it as its default. */
    data.entity = script_getNameOr(state, 2, D_006E1648, data.entity);
    data.function = script_getNameOr(state, 2, D_006E2B60, data.function);

    /* matching device: reuse one integer register for all zero lanes and defaults. */
    f32 zero = 0.0f;
    asm("" : "+r"(zero));
    const char *x = D_006E2B70;
    f32 first = script_getNumber(state, 2, x, zero);
    /* matching device: form the shared upper lanes after the first lookup. */
    register s128 initial asm("t7");
    asm("ppacw %0,%1,%1" : "=r"(initial) : "r"(zero));
    s128 upper = initial;
    /* matching device: save the upper pair before using t7 for the lower pair. */
    s128 low;
    asm("ppacw %0,%1,%2" : "=r"(low) : "r"(zero), "r"(first), "r"(upper));
    data.argument0 = m2c_ee_ppacw(upper, low);
    const char *y = D_006E2B78;
    data.argument1 = join(upper, packX(zero, script_getNumber(state, 2, y, zero)));
    data.parameter = script_getNameOr(state, 2, D_006E2B80, data.parameter);

    if (data.function == Octaword_fromText(D_006E2B88))
        goto readFirst;
    else if (data.function == Octaword_fromText(D_006E2B90))
        goto readBoth;
    else if (data.function == Octaword_fromText(D_006E2B98)) {
readFirst:
        data.argument0 = m2c_ee_ppacw(upper, packX(zero, script_getNumber(state, 2, x, zero)));
    } else if (data.function == Octaword_fromText(D_006E2BA8)) {
readBoth:
        data.argument0 = m2c_ee_ppacw(upper, packX(zero, script_getNumber(state, 2, x, zero)));
        data.argument1 = join(upper, packX(zero, script_getNumber(state, 2, y, zero)));
    } else if (data.function == Octaword_fromText(D_006E2BB0)) {
        u8 mask = 0;
        data.event = script_getNameOr(state, 2, D_006E2BC0, data.event);
        data.atWhen = script_getNumber(state, 2, D_006E2BD0, data.atWhen);
        data.targetEntity = script_getNameOr(state, 2, D_006E2BD8, data.targetEntity);
        data.effect = script_getNameOr(state, 2, D_006E2BF0, data.effect);
        Key options = script_getNameOr(state, 2, D_006E2C00, D_006E2B40);
        const char *text = (const char *)&options;
        while (*text) {
            if (*text == '+') {
                int bit = (u8)*++text - '1';
                if ((u8)bit < 6)
                    mask |= 1 << bit;
            } else if (*text == '-') {
                int bit = (u8)*++text - '1';
                if ((u8)bit < 6)
                    mask &= ~(1 << bit);
            }
            ++text;
        }
        data.invokeMask = mask;
    } else if (data.function == Octaword_fromText(D_006E2C10)) {
        data.rollerEntity = script_getNameOr(state, 2, D_006E2C20, data.rollerEntity);
    }
    lua_pushlightuserdata(state, func_00373764(data));
    return 1;
}
}
