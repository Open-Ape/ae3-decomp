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
    Data()
    {
        key = ZeroKey();
        ((IntFloat *)&f[0])->i = 0;
        f[1] = 20.0f;
        f[2] = -30.0f;
        f[5] = f[0];
        f[4] = f[0];
        f[3] = f[0];
        f[7] = 1.0f;
        f[6] = 1.0f;
    }
};

extern "C" {
Key script_getName(void *, int, const char *, const char *);
f32 script_getNumber(void *, int, const char *, f32);
void BehindCameraEntity_create(Data *);
extern char D_006E0AB8[];
extern char D_006E0CB8[];
extern char D_006E0CC8[];
extern char D_006E0CD8[];
extern char D_006E0CE8[];
extern char D_006E0CF8[];
extern char D_006E0D08[];
extern char D_006E0D18[];
extern char D_006E0D28[];

void script_new_ent_BehindCamera(void *state)
{
    Data d;

    d.key = script_getName(state, 2, D_006E0AB8, 0);
    d.f[0] = script_getNumber(state, 2, D_006E0CB8, d.f[0]);
    d.f[1] = script_getNumber(state, 2, D_006E0CC8, d.f[1]);
    d.f[2] = script_getNumber(state, 2, D_006E0CD8, d.f[2]);
    d.f[3] = script_getNumber(state, 2, D_006E0CE8, d.f[3]);
    d.f[4] = script_getNumber(state, 2, D_006E0CF8, d.f[4]);
    d.f[5] = script_getNumber(state, 2, D_006E0D08, d.f[5]);
    d.f[6] = script_getNumber(state, 2, D_006E0D18, d.f[6]);
    d.f[7] = script_getNumber(state, 2, D_006E0D28, d.f[7]);
    BehindCameraEntity_create(&d);
}
}
