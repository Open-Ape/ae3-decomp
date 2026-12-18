#include "common.h"
#include "m2c_macros.h"

/* The two name lookups reuse a 32-byte return slot. The virtual methods are inferred from slots 0 and 2. */
typedef struct { s128 a, b; } Name;
typedef struct Item Item;
struct Item { s32 (**vt)(Item *); };
typedef Item *(*Lookup)(void **, s128);

s32 func_00221668(s32);
Name func_0035AB88(const char *);
f32 func_0037A6E4(f32 *);
void func_0037D820(void *, const Name *);
extern const char D_00718A50[];
extern s128 D_00718AB0;
extern const char D_00718AC0[];

s32 func_005DF9C8(void *self, void **other)
{
    Name name;
    Item *item;
    s32 matches;
    void *dest;

    matches = 0;
    if (func_00221668((s32)other)) {
        item = M2C_FIELD(*other, Lookup *, 8)(other, D_00718AB0);
        if (item)
            matches = item->vt[0](item) == 0x27;
    }

    if (!matches)
        return 0;
    if (!(func_0037A6E4(self + 0x124) > 0.5f))
        return 0;

    M2C_FIELD(self, s32 *, 0x124) = 0;
    M2C_FIELD(self, _Bool *, 0x128) = 1;
    dest = self + 0xEC;
    name = func_0035AB88(D_00718AC0);
    func_0037D820(dest, &name);
    name = func_0035AB88(D_00718A50);
    func_0037D820(dest, &name);
    return 1;
}
