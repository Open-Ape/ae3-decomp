#include "common.h"

typedef struct { u128 a, b; } Key;
typedef struct { u8 pad[0x130]; Key keys[4]; } Owner;
extern s32 isTriggerOn(const Key *);

/* Tells whether one of the four triggers from the settings that make the object fall is on. */
s32 DropableEntity_isAnyTriggerOn(Owner *self)
{
    Key key;
    key = self->keys[0];
    if (isTriggerOn(&key)) return 1;
    key = self->keys[1];
    if (isTriggerOn(&key)) return 1;
    key = self->keys[2];
    if (isTriggerOn(&key)) return 1;
    key = self->keys[3];
    return isTriggerOn(&key) != 0;
}
