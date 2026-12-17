#include "common.h"

typedef struct { u128 a, b; } Key;
typedef struct { u8 pad[0x130]; Key keys[4]; } Owner;
extern s32 func_0037AB94(const Key *);

s32 func_005D6F78(Owner *self)
{
    Key key;
    key = self->keys[0];
    if (func_0037AB94(&key)) return 1;
    key = self->keys[1];
    if (func_0037AB94(&key)) return 1;
    key = self->keys[2];
    if (func_0037AB94(&key)) return 1;
    key = self->keys[3];
    return func_0037AB94(&key) != 0;
}
