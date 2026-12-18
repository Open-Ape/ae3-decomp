#include "common.h"
#include "mmi.h"

struct Key {
    u128 low, high;

    bool empty() const { return EQ128_ZERO(low) && EQ128_ZERO(high); }
    Key() {}
    Key(const Key &rhs) { low = rhs.low; high = rhs.high; }
    Key &operator=(const Key &rhs) {
        low = rhs.low;
        high = rhs.high;
        return *this;
    }
};

/* Layout inferred from the aligned name copies and the initialization in func_004E059C. */
struct Record {
    u8 base[0x70];
    Key first, second, third, field, related;
    void *value;
    u8 pad[12];
    Key fallback;
};

struct lua_State;

extern "C" {
Key func_0020D70C(lua_State *, int, const char *, const char *);
/* matching device: pass the hidden result buffer explicitly so the fallback can use a separate slot. */
void func_0020D7F4(Key *, lua_State *, int, const char *, const Key *);
Key func_0035AB88(const char *);
void func_004E059C(void *);
void *lua_touserdata(lua_State *, int);
s32 func_0020D514(const Key &);
s32 *func_00372D34(s32);
extern char D_006E0A80[];
extern char D_006E0A90[];

void func_0020DC00(lua_State *state, const char *a, const char *b, const char *c)
{
    Record data;
    func_004E059C(&data);
    data.first = func_0035AB88(a);
    data.second = func_0035AB88(b);
    data.third = func_0035AB88(c);

    /* matching device: form the field name before the other arguments. */
    register const char *one asm("a3") = D_006E0A80;
    lua_State *ctx = state;
    /* matching device: prepare the state together with the outgoing field name. */
    asm("" : "+r"(ctx) : "r"(one));
    Key result = func_0020D70C(ctx, 2, one, 0);
    data.field = result;

    /* matching device: prepare the next field name in a3. */
    register const char *two asm("a3") = D_006E0A90;
    /* matching device: keep the state in the second argument register. */
    register lua_State *ctx2 asm("a1") = state;
    Key pair;
    /* matching device: form the fallback address in t0 before setting up the result. */
    register Key *copy asm("t0") = &pair;
    /* matching device: keep both addresses live while preparing the state. */
    asm("" : "+r"(ctx2) : "r"(two), "r"(copy));
    *copy = data.fallback;
    func_0020D7F4(&result, ctx2, 2, two, copy);
    data.fallback = result;

    void *value = lua_touserdata(state, 3);

    const Key &k = data.third;
    /* matching device: keep the name address in the argument register. */
    register const Key *slot asm("a0") = &k;
    /* matching device: load the low half before storing the Lua value. */
    __asm__("" : "+r"(slot) : "r"(k.low));
    data.value = value;
    if (!k.empty()) {
        Key *p = (Key *)func_0020D514(*slot);
        data.related = p[1];
    }
    func_00372D34((s32)&data);
}
}
