// Script function: reads two names, a pointer and a flag from its arguments and passes the request on.
// An empty first name is replaced by the default from func_00210CCC.
#include "m2c_ee_packed.h"

/* No copy constructor is declared: a by-value argument is then copied as plain data by the called function. */
struct Key {
    s128 low, high;

    Key() : low(0), high(0) {}
    Key &operator=(const Key &rhs)
    {
        low = rhs.low;
        high = rhs.high;
        return *this;
    }
};

static inline s64 isZeroLow(s128 v)
{
    u64 bits = m2c_ee_ppach(0, m2c_ee_pceqw(v, 0));
    u64 inverse;
    /* matching device: invert the packed mask in one doubleword instruction. */
    asm("nor %0,$0,%1" : "=r"(inverse) : "r"(bits));
    s64 result = 0;
    if (inverse == 0) {
        result = 1;
        bits = 0; /* matching device: a dead store delays the conversion of this branch into a compare. */
    }
    return result;
}

static inline s32 isZeroHigh(s128 v)
{
    u64 bits = m2c_ee_ppach(0, m2c_ee_pceqw(v, 0));
    u64 inverse;
    s32 result;
    /* matching device: invert the packed mask in one doubleword instruction. */
    asm("nor %0,$0,%1" : "=r"(inverse) : "r"(bits));
    /* matching device: a 32-bit result from a 64-bit compare needs no extension. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(inverse));
    return result;
}

static inline bool isEmpty(const Key &key)
{
    return isZeroLow(key.low) && isZeroHigh(key.high);
}

struct Request {
    Key first, second, third;
    void *target;
    bool flag;

    Request() : target(0), flag(0)
    {
        second = third = Key();
    }
};

extern "C" {
Key func_0020D70C(void *state, int index, const char *name, const char *fallback);
bool func_0020D8FC(void *state, int index, const char *name, bool fallback);
Key func_00210CCC();
void *lua_touserdata(void *state, int index);
void *func_00372D88(void *request);
extern char D_006E0AB8[];
extern char D_006E1210[];
extern char D_006E1558[];

void func_00210D20(void *state, int, int, int, Key)
{
    Request request;
    request.second = func_0020D70C(state, 2, D_006E0AB8, 0);
    if (isEmpty(request.second))
        request.second = func_00210CCC();
    request.third = func_0020D70C(state, 2, D_006E1210, 0);
    request.target = lua_touserdata(state, 3);
    request.flag = func_0020D8FC(state, 2, D_006E1558, 0);
    func_00372D88(&request);
}
}
