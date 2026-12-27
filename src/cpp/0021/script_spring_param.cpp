#include "common.h"
#include "game/entity/parts.h"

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

/* Inferred from the 96-byte element copied by SpringHolder_add. */
struct Record {
    Key name;
    f32 first, second;
    Words a, b;
    u8 flag;
};
struct SpringHolderPart;
struct lua_State;

extern "C" {
Key script_getName(lua_State *, int, const char *, const char *);
u8 script_getFlag(lua_State *, int, const char *, u8);
f32 script_getNumber(lua_State *, int, const char *, f32);
Entity *getTrapSingle();
void SpringHolder_add(SpringHolderPart *, const Record &);
void SpringParam_construct(Record *);
extern const char D_006E0AB8[], D_006E3010[], D_006E3020[], D_006E3028[], D_006E3030[], D_006E3038[];
extern const u128 D_006E3000; /* "iSpring" */
}

extern "C" s32 script_spring_param(lua_State *state)
{
    Record data;
    SpringParam_construct(&data);
    data.name = script_getName(state, 1, D_006E0AB8, 0);
    data.first = script_getNumber(state, 1, D_006E3010, data.first);
    data.second = script_getNumber(state, 1, D_006E3020, data.second);
    /* matching device: keep the low lane in t7 before the first scalar read. */
    register f32 x0 asm("t7");
    asm("sll %0,%1,0" : "=r"(x0) : "r"(data.a));
    f32 xa = script_getNumber(state, 1, D_006E3028, x0);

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
    f32 xb = script_getNumber(state, 1, D_006E3030, next);
    data.b = replaceX(data.b, xb);
    data.flag = script_getFlag(state, 1, D_006E3038, data.flag);
    SpringHolder_add((SpringHolderPart *)getTrapSingle()->query(D_006E3000), data);
    return 0;
}
