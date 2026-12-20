#include "common.h"

struct Key {
    s128 low, high;

    Key() {}
    explicit Key(s128 value) : low(value), high(value) {}
    Key(const Key &rhs) { low = rhs.low; high = rhs.high; }
    Key &operator=(const Key &rhs) {
        low = rhs.low;
        high = rhs.high;
        return *this;
    }
};

typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

static inline f32 low(Words v)
{
    f32 r;
    /* matching device: read the low lane as an EE scalar. */
    asm("sll %0,%1,0" : "=r"(r) : "r"(v));
    return r;
}

static inline Words replaceX(Words v, f32 x)
{
    f32 z = low((Words)__builtin_mips5900_pcpyud((Pair)v, (Pair)(u128)0));
    f32 y = low(__builtin_mips5900_prot3w(v));
    Words xy, zw;
    /* matching device: join scalar pairs before the final vector pack. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.0f), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

/* Inferred from the 96-byte element copied by func_0037D024. */
struct Record {
    Key name;
    f32 first, second;
    Words a, b;
    u8 flag;
};
struct Owner;
struct Manager {
    virtual void slot0();
    virtual void slot1();
    virtual Owner *get(u128);
};
struct lua_State;

extern "C" {
Key func_0020D70C(lua_State *, int, const char *, const char *);
s32 func_0020D8FC(lua_State *, int, const char *, s32);
f32 func_0020D9C8(lua_State *, int, const char *, f32);
Manager *func_0037D348();
void func_0037D024(Owner *, const Record &);
void func_0037AE24(Record *);
extern const char D_006E0AB8[], D_006E3010[], D_006E3020[], D_006E3028[], D_006E3030[], D_006E3038[];
extern const u128 D_006E3000;
}

extern "C" s32 func_0021A02C(lua_State *state)
{
    Record data;
    func_0037AE24(&data);
    data.name = func_0020D70C(state, 1, D_006E0AB8, 0);
    data.first = func_0020D9C8(state, 1, D_006E3010, data.first);
    data.second = func_0020D9C8(state, 1, D_006E3020, data.second);
    /* matching device: keep the low lane in t7 before the first scalar read. */
    register f32 x0 asm("t7");
    asm("sll %0,%1,0" : "=r"(x0) : "r"(data.a));
    f32 xa = func_0020D9C8(state, 1, D_006E3028, x0);

    /* matching device: keep the first vector in t6. Read its replacement X
       into t4 before moving the second vector's X from t5 to f12. */
    register Words v asm("t6") = data.a;
    Words hi = (Words)__builtin_mips5900_pcpyud((Pair)v, (Pair)(u128)0);
    register f32 x asm("t4");
    register f32 next asm("$f12");
    register f32 bx asm("t5") = low(data.b);
    asm("mfc1 %0,%3\n\tmtc1 %4,%1"
        : "=&r"(x), "=f"(next), "+r"(v)
        : "f"(xa), "r"(bx), "r"(hi));
    f32 y = low(__builtin_mips5900_prot3w(v));
    f32 z = low(hi);
    Words xy;
    /* matching device: keep the high pair in t5 for the final pack. */
    register Words zw asm("t5");
    /* matching device: join scalar pairs before the final vector pack. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.0f), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    data.a = __builtin_mips5900_ppacw(zw, xy);
    f32 xb = func_0020D9C8(state, 1, D_006E3030, next);
    data.b = replaceX(data.b, xb);
    data.flag = func_0020D8FC(state, 1, D_006E3038, data.flag);
    func_0037D024(func_0037D348()->get(D_006E3000), data);
    return 0;
}
