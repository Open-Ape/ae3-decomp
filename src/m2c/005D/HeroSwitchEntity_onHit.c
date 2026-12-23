#include "common.h"
#include "m2c_macros.h"

/* The two name lookups reuse a 32-byte return slot. The virtual methods are inferred from slots 0 and 2. */
typedef struct { s128 a, b; } Name;
typedef struct Item Item;
struct Item { s32 (**vt)(Item *); };
typedef Item *(*Lookup)(void **, s128);

s32 isPlayer(s32);
Name Octaword_fromText(const char *);
f32 Timer_get(f32 *);
void MessagePipe_send(void *, const Name *);
extern const char D_00718A50[];
extern s128 D_00718AB0;
extern const char D_00718AC0[];

s32 HeroSwitchEntity_onHit(void *self, void **other)
{
    Name name;
    Item *item;
    s32 matches;
    void *dest;

    matches = 0;
    if (isPlayer((s32)other)) {
        item = M2C_FIELD(*other, Lookup *, 8)(other, D_00718AB0);
        if (item)
            matches = item->vt[0](item) == 0x27;
    }

    if (!matches)
        return 0;
    if (!(Timer_get(self + 0x124) > 0.5f))
        return 0;

    M2C_FIELD(self, s32 *, 0x124) = 0;
    M2C_FIELD(self, _Bool *, 0x128) = 1;
    dest = self + 0xEC;
    name = Octaword_fromText(D_00718AC0);
    MessagePipe_send(dest, &name);
    name = Octaword_fromText(D_00718A50);
    MessagePipe_send(dest, &name);
    return 1;
}
