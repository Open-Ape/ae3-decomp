#include "common.h"
#include "game/entity/parts.h"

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

struct FogParamHolderPart;

extern "C" {
Key script_getName(void *, int, const char *, const char *);
f32 script_getNumber(void *, int, const char *, f32);
Entity *getTrapSingle(void);
void FogParamHolder_add(FogParamHolderPart *, const Data &);
extern u128 D_006E3040; /* "iFogParamHolder" */
extern char D_006E0AB8[];
extern char D_006E3050[];
extern char D_006E3058[];
extern char D_006E3060[];
extern char D_006E3068[];
extern char D_006E3070[];
extern char D_006E3078[];
extern char D_006E3088[];

s32 script_fog_param(void *state)
{
    Data d;

    d.key = script_getName(state, 1, D_006E0AB8, 0);
    d.f[0] = script_getNumber(state, 1, D_006E3050, 0);
    d.f[1] = script_getNumber(state, 1, D_006E3058, 0);
    d.f[2] = script_getNumber(state, 1, D_006E3060, 0);
    d.f[3] = script_getNumber(state, 1, D_006E3068, 0);
    d.f[4] = script_getNumber(state, 1, D_006E3070, 0);
    d.f[5] = script_getNumber(state, 1, D_006E3078, 0);
    d.f[6] = script_getNumber(state, 1, D_006E3088, 0);
    FogParamHolder_add((FogParamHolderPart *)getTrapSingle()->query(D_006E3040), d);
    return 0;
}
}
