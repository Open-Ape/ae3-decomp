/* matching device: -ffixed-$f12 through -ffixed-$f15 keep the bounds in temporaries until the call. */
#include "common.h"

/* Slot stride and both sample layouts are inferred from the two update paths. */
typedef struct { u8 pad[0x4C]; f32 x, y, z; } Item;
typedef struct { Item *item; u8 gap[20]; } Slot;
typedef struct { u8 pad[8]; Slot *slots; } Owner;
typedef struct { f32 time, x, y; } Key;
typedef struct { s16 time, x, y, z; } PackedKey;
typedef struct {
    u8 pad[0x60];
    f32 left, top, right, bottom, x, y;
    u8 gap[0x20];
    Key *keys;
    u8 gap9C[12];
    PackedKey *packed;
} Track;

Track *Layout_getPicture(Owner *, s32);
Key *Layout_getPlaceKey(Owner *, s32, f32);
PackedKey *Layout_getPackedPlaceKey(Owner *, s32, f32);
void Sprite_setRect(Item *, f32, f32, f32, f32);

static inline void Update(Owner *owner, s32 i, Track *t, f32 x, f32 y)
{
    /* matching device: use f2 for the left edge in the packed path. */
    register f32 left asm("$f2") = t->left;
    t->x = x;
    t->y = y;
    Sprite_setRect(owner->slots[i].item, left + x, t->top + y, t->right + x, t->bottom + y);
}

void Layout_setPicturePlaceFrame(Owner *owner, s32 i, f32 time)
{
    Track *t = Layout_getPicture(owner, i);
    if (t->keys) {
        Key *key = Layout_getPlaceKey(owner, i, time);
        /* Both pairs of key loads and stores occur in the floating-point path. */
        t->x = key->x;
        t->y = key->y;
        t->x = key->x;
        t->y = key->y;
        Sprite_setRect(owner->slots[i].item, t->left + t->x, t->top + t->y, t->right + t->x, t->bottom + t->y);
    } else if (t->packed) {
        PackedKey *key = Layout_getPackedPlaceKey(owner, i, time);
        f32 scale = 0.0009999999f;
        Update(owner, i, t, key->x * scale, key->y * scale);
        Item *item = owner->slots[i].item;
        /* matching device: share the zero in f1 between both stores. */
        register f32 zero asm("$f1") = 0.0f;
        asm("" : "+f"(zero));
        item->y = item->x = zero;
        item->z = key->z * scale;
    }
}
