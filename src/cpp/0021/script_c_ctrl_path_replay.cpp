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

extern "C" {
extern const char D_006E2C38[], D_006E2C48[], D_006E2C60[], D_006E2CD8[], D_006E2CF0[];
extern const char D_006E2C78[], D_006E2C88[], D_006E2C98[], D_006E2CA8[], D_006E2CC0[], D_006E0F90[];
extern f32 D_00635488;
Key Octaword_fromText(const char *) throw();
Key script_getName(void *, s32, const char *, const char *);
f32 script_getNumber(void *, s32, const char *, f32);
u8 script_getFlag(void *, s32, const char *, u8);
void lua_pushlightuserdata(void *, void *);

/* Fields inferred from the key comparisons and scalar lookups. */
struct Config {
    s32 mode;
    f32 first, second;
    s32 type;
    u8 flag;
};

void *func_00373050(const Config &);

s32 script_c_ctrl_path_replay(void *state)
{
    Key name;
    Config cfg;
    cfg.mode = 0;
    cfg.type = 0;
    cfg.second = D_00635488;
    cfg.first = 0.0f;
    cfg.flag = 1;

    name = script_getName(state, 2, D_006E2C38, 0);
    if (name == Octaword_fromText(D_006E2C48))
        cfg.mode = 0;
    else if (name == Octaword_fromText(D_006E2C60))
        cfg.mode = 1;
    else if (name == Octaword_fromText(D_006E2CD8))
        cfg.mode = 2;
    else if (name == Octaword_fromText(D_006E2CF0))
        cfg.mode = 3;

    cfg.first = script_getNumber(state, 2, D_006E2C78, cfg.first);
    cfg.second = script_getNumber(state, 2, D_006E2C88, cfg.second);
    name = script_getName(state, 2, D_006E2C98, 0);
    if (name == Octaword_fromText(D_006E2CA8))
        cfg.type = 0;
    else if (name == Octaword_fromText(D_006E2CC0))
        cfg.type = 1;

    cfg.flag = script_getFlag(state, 2, D_006E0F90, cfg.flag);
    lua_pushlightuserdata(state, func_00373050(cfg));
    return 1;
}
}
