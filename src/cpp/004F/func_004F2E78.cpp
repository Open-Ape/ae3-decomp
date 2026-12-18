#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline s32 equal(u128 a, u128 b)
{
    v4si mask = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    s32 result;
    /* matching device: reduce the four equality flags to a scalar. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

/* The two halves of a key occupy consecutive quadwords. */
struct Key {
    u128 a, b;
    bool operator==(const Key &k) const
    {
        return equal(a, k.a) && equal(b, k.b);
    }
};

extern "C" {
extern Key D_006E9B40;
extern Key D_006E9B60;
extern Key D_006E9B80;
extern Key D_006E9BA0;
extern Key D_006E9BC0;
extern Key D_006E9BE0;
}

/* The flag and key pointer are inferred from the two loads. */
struct State {
    u8 pad[0x54];
    s32 active;
    u8 gap[4];
    const Key *key;
};

extern "C" s32 func_004F2E78(void *self, State *state)
{
    if (!state->active)
        return 1;

    const Key *key = state->key;
    Key key0(D_006E9B40);
    if (*key == key0)
        return 0;
    Key key1(D_006E9B60);
    if (*key == key1)
        return 1;
    Key key2(D_006E9B80);
    if (*key == key2)
        return 2;
    Key key3(D_006E9BA0);
    if (*key == key3)
        return 3;
    Key key4(D_006E9BC0);
    if (*key == key4)
        return 4;
    Key key5(D_006E9BE0);
    return *key == key5 ? 5 : 1;
}
