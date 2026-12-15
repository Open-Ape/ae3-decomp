#include "common.h"

struct Key {
    s128 low, high;

    Key() {}
    Key(const Key &rhs) { low = rhs.low; high = rhs.high; }
    Key &operator=(const Key &rhs) {
        low = rhs.low;
        high = rhs.high;
        return *this;
    }
};

static inline Key ZeroKey()
{
    Key k;
    k.low = 0;
    k.high = 0;
    return k;
}

struct Data {
    Key key;
    f32 f[7];
    Data()
    {
        key = ZeroKey();
        f[2] = 0.5f;
        f[1] = 0.5f;
        f[0] = 0.5f;
        f[3] = 36.0f;
        f[4] = 150.0f;
        f[5] = 0.3f;
        f[6] = 1.0f;
    }
};

struct Sink;
struct Manager {
    virtual void v0();
    virtual void v1();
    virtual Sink *Find(u128 id);
};

extern "C" {
Key func_0020D70C(void *, int, const char *, const char *);
f32 func_0020D9C8(void *, int, const char *, f32);
Manager *func_0037D348(void);
void func_0037CAAC(Sink *, const Data &);
extern u128 D_006E3040;
extern char D_006E0AB8[];
extern char D_006E3050[];
extern char D_006E3058[];
extern char D_006E3060[];
extern char D_006E3068[];
extern char D_006E3070[];
extern char D_006E3078[];
extern char D_006E3088[];

s32 func_0021A1A8(void *state)
{
    Data d;

    d.key = func_0020D70C(state, 1, D_006E0AB8, 0);
    d.f[0] = func_0020D9C8(state, 1, D_006E3050, 0);
    d.f[1] = func_0020D9C8(state, 1, D_006E3058, 0);
    d.f[2] = func_0020D9C8(state, 1, D_006E3060, 0);
    d.f[3] = func_0020D9C8(state, 1, D_006E3068, 0);
    d.f[4] = func_0020D9C8(state, 1, D_006E3070, 0);
    d.f[5] = func_0020D9C8(state, 1, D_006E3078, 0);
    d.f[6] = func_0020D9C8(state, 1, D_006E3088, 0);
    func_0037CAAC(func_0037D348()->Find(D_006E3040), d);
    return 0;
}
}
