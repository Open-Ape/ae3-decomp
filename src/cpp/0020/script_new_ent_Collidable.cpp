#include "common.h"
#include "name_compare.h"

struct Key {
    u128 low, high;

    bool empty() const { return emptyNameAsm4(low) && emptyNameAsm4(high); }
    Key() {}
    Key(const Key &rhs) { low = rhs.low; high = rhs.high; }
    Key &operator=(const Key &rhs) {
        low = rhs.low;
        high = rhs.high;
        return *this;
    }
};

/* Layout inferred from the aligned name copies and the initialization in CollidableEntitySettings_construct. */
struct Record {
    u8 base[0x70];
    Key first, second, third, field, related;
    void *value;
    u8 pad[12];
    Key fallback;
};

struct lua_State;

extern "C" {
Key script_getName(lua_State *, int, const char *, const char *);
/* matching device: pass the hidden result buffer explicitly so the fallback can use a separate slot. */
void script_getNameOr(Key *, lua_State *, int, const char *, const Key *);
Key Octaword_fromText(const char *);
void CollidableEntitySettings_construct(void *);
void *lua_touserdata(lua_State *, int);
s32 script_findPlacement(const Key &);
s32 *CollidableEntity_create(s32);
extern char D_006E0A80[];
extern char D_006E0A90[];

void script_new_ent_Collidable(lua_State *state, const char *a, const char *b, const char *c)
{
    Record data;
    CollidableEntitySettings_construct(&data);
    data.first = Octaword_fromText(a);
    data.second = Octaword_fromText(b);
    data.third = Octaword_fromText(c);

    /* matching device: form the field name before the other arguments. */
    register const char *one asm("a3") = D_006E0A80;
    lua_State *ctx = state;
    /* matching device: prepare the state together with the outgoing field name. */
    asm("" : "+r"(ctx) : "r"(one));
    Key result = script_getName(ctx, 2, one, 0);
    data.field = result;

    /* matching device: prepare the next field name in a3. */
    register const char *two asm("a3") = D_006E0A90;
    /* matching device: keep the state in the second argument register. */
    register lua_State *ctx2 asm("a1") = state;
    Key pair;
    /* matching device: form the fallback address in t0 before setting up the result. */
    register Key *copy asm("t0") = &pair;
    /* matching device: keep both addresses live while preparing the state. */
    asm("" : "+r"(ctx2) : "r"(two), "r"(copy));
    *copy = data.fallback;
    script_getNameOr(&result, ctx2, 2, two, copy);
    data.fallback = result;

    void *value = lua_touserdata(state, 3);

    const Key &k = data.third;
    /* matching device: keep the name address in the argument register. */
    register const Key *slot asm("a0") = &k;
    /* matching device: load the low half before storing the Lua value. */
    __asm__("" : "+r"(slot) : "r"(k.low));
    data.value = value;
    if (!k.empty()) {
        Key *p = (Key *)script_findPlacement(*slot);
        data.related = p[1];
    }
    CollidableEntity_create((s32)&data);
}
}
