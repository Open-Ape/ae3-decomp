#include "common.h"
#include "m2c_ee_packed.h"

static inline u64 difference(s128 a, s128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    return ~(u64)packed;
}

static inline s32 equalHalf(s128 a, s128 b)
{
    s32 same;
    /* matching device: reduce the four packed flags to a scalar. */
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(difference(a, b)));
    return same;
}

struct Key {
    s128 low, high;

    Key() {}
    Key(const Key &rhs) { low = rhs.low; high = rhs.high; }
    Key &operator=(const Key &rhs) {
        low = rhs.low;
        high = rhs.high;
        return *this;
    }
    bool matchesEmpty(const Key &key) {
        s128 hi = key.high;
        s128 zero = 0;
        u64 mask = difference(key.low, zero);
        s32 match;
        low = zero;
        /* matching device: preserve the high input across the low test and
           keep the second clear in the branch delay slot. */
        asm("sltiu %0,%1,1" : "=r"(match) : "r"(mask), "m"(low) : "memory");
        high = zero;
        return match && equalHalf(hi, zero);
    }
};

struct lua_State;

/* Inferred from the Lua field names and the offsets passed to the initializer. */
struct Breakable {
    u8 pad00[0x20];
    Key name, model, tag, animation, brokenAnimation;
    Key brokenEffect, brokenEffect2, event, spawn, particleModel[3];
    Key className, brokenModel, placement, breakType;
    u8 pad220[0x20];
    s32 particleCount;
    f32 deactivateTime;
    u8 save, globalSave;
    s8 savedState;
    u8 disappear;
    s32 hp;
    f32 shake;
    Key reflection, snapTarget, snapName;
    u8 tank;
    Key blut, damageBlut;
    f32 power;
    Key pieceNamespace, sound;
};

extern "C" {
Key func_0035AB88(const char *) throw();
Key func_0020D70C(lua_State *, s32, const char *, const char *);
Key func_0020D7F4(lua_State *, int, const char *, Key) throw();
extern const char D_006E0AC0[], D_006E1040[], D_006E1210[], D_006E1518[];
extern const char D_006E18B0[], D_006E18C0[], D_006E1958[], D_006E1A28[];
extern const char D_006E1A38[], D_006E1B50[], D_006E1B58[], D_006E1B70[];
extern const char D_006E1B88[], D_006E1BA0[], D_006E1BB0[], D_006E1BB8[];
extern const char D_006E1BC8[], D_006E1BE0[], D_006E1BF8[], D_006E1C10[];
extern const char D_006E1C28[], D_006E1C30[], D_006E1C40[], D_006E1C50[];
extern const char D_006E1C60[], D_006E1C70[], D_006E1C88[], D_006E1C98[];
extern const char D_006E1CA8[], D_006E1CB0[], D_006E1CC8[];

u8 func_0020D8FC(lua_State *, int, const char *, u8);
f32 func_0020D9C8(lua_State *, int, const char *, f32);
Breakable func_00443378();
void *func_00371E38(Breakable &);

void func_00212BA4(lua_State *state, const char *name, const char *model, const char *)
{
    Breakable data = func_00443378();
    data.name = func_0035AB88(name);
    data.model = func_0035AB88(model);
    data.animation = func_0020D70C(state, 2, D_006E1B50, 0);
    data.tag = func_0020D70C(state, 2, D_006E0AC0, 0);
    data.brokenAnimation = func_0020D70C(state, 2, D_006E1B58, 0);
    data.brokenEffect = func_0020D70C(state, 2, D_006E1B70, 0);
    data.brokenEffect2 = func_0020D70C(state, 2, D_006E1B88, 0);
    data.event = func_0020D70C(state, 2, D_006E1BA0, 0);
    data.spawn = func_0020D70C(state, 2, D_006E1BB0, 0);
    data.deactivateTime = func_0020D9C8(state, 2, D_006E1BB8, data.deactivateTime);
    data.particleModel[0] = func_0020D70C(state, 2, D_006E1BC8, 0);
    data.particleModel[1] = func_0020D70C(state, 2, D_006E1BE0, 0);
    data.particleModel[2] = func_0020D70C(state, 2, D_006E1BF8, 0);
    data.particleCount = (s32)func_0020D9C8(state, 2, D_006E1958, (f32)data.particleCount);
    data.brokenModel = func_0020D70C(state, 2, D_006E1C10, 0);

    data.className = func_0020D70C(state, 2, D_006E1210, 0);
    if (Key().matchesEmpty(data.className))
        data.className = func_0035AB88(D_006E1C28);

    data.placement = func_0020D70C(state, 2, D_006E1C30, 0);
    data.breakType = func_0020D70C(state, 2, D_006E1C40, 0);
    data.sound = func_0020D7F4(state, 2, D_006E1040, data.sound);
    data.save = func_0020D8FC(state, 2, D_006E18B0, 0);
    data.globalSave = func_0020D8FC(state, 2, D_006E18C0, 0);
    data.disappear = func_0020D8FC(state, 2, D_006E1C50, 0);
    data.hp = (s32)func_0020D9C8(state, 2, D_006E1518, (f32)data.hp);
    data.shake = func_0020D9C8(state, 2, D_006E1C60, data.shake);
    data.reflection = func_0020D7F4(state, 2, D_006E1C70, data.reflection);
    data.snapTarget = func_0020D70C(state, 2, D_006E1A28, 0);
    data.snapName = func_0020D70C(state, 2, D_006E1A38, 0);
    data.tank = func_0020D8FC(state, 2, D_006E1C88, 0);
    data.blut = func_0020D7F4(state, 2, D_006E1C98, data.blut);
    data.power = func_0020D9C8(state, 2, D_006E1CA8, data.power);
    data.damageBlut = func_0020D7F4(state, 2, D_006E1CB0, data.damageBlut);
    data.pieceNamespace = func_0020D7F4(state, 2, D_006E1CC8, data.pieceNamespace);
    func_00371E38(data);
}
}
