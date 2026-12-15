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

/* matching device: union store keeps the reload of f[0] */
union IntFloat {
    s32 i;
    f32 f;
};

struct Data {
    Key key;
    f32 f[8];
    Key key2;
    f32 g;
    Data() { Init(ZeroKey()); }
    void Init(const Key &a)
    {
        key = a;
        ((IntFloat *)&f[0])->i = 0;
        f[1] = 0;
        f[2] = 0;
        f[5] = f[0];
        f[4] = f[0];
        f[3] = f[0];
        f[7] = 1.0f;
        f[6] = 1.0f;
        key2 = ZeroKey();
        g = f[0];
    }
};

extern "C" {
Key func_0020D70C(void *, int, const char *, const char *);
Key func_0020D7F4(void *, int, const char *, Key);
f32 func_0020D9C8(void *, int, const char *, f32);
void func_00372B40(Data *);
extern char D_006E0AB8[];
extern char D_006E0CB8[];
extern char D_006E0CC8[];
extern char D_006E0CD8[];
extern char D_006E0CE8[];
extern char D_006E0CF8[];
extern char D_006E0D08[];
extern char D_006E0D18[];
extern char D_006E0D28[];
extern char D_006E0D38[];
extern char D_006E0D48[];

void func_0020E5D8(void *state)
{
    Data d;

    d.key = func_0020D70C(state, 2, D_006E0AB8, 0);
    d.f[0] = func_0020D9C8(state, 2, D_006E0CB8, d.f[0]);
    d.f[1] = func_0020D9C8(state, 2, D_006E0CC8, d.f[1]);
    d.f[2] = func_0020D9C8(state, 2, D_006E0CD8, d.f[2]);
    d.f[3] = func_0020D9C8(state, 2, D_006E0CE8, d.f[3]);
    d.f[4] = func_0020D9C8(state, 2, D_006E0CF8, d.f[4]);
    d.f[5] = func_0020D9C8(state, 2, D_006E0D08, d.f[5]);
    d.f[6] = func_0020D9C8(state, 2, D_006E0D18, d.f[6]);
    d.f[7] = func_0020D9C8(state, 2, D_006E0D28, d.f[7]);
    d.key2 = func_0020D7F4(state, 2, D_006E0D38, d.key2);
    d.g = func_0020D9C8(state, 2, D_006E0D48, d.g);
    func_00372B40(&d);
}
}
