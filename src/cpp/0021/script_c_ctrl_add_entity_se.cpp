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

#define FIELD(type, off) (*(type *)(data + (off)))

extern "C" {
Key script_getNameOr(void *, int, const char *, Key);
u8 script_getFlag(void *, int, const char *, u8);
f32 script_getNumber(void *, int, const char *, f32);
void lua_pushlightuserdata(void *, void *);
void EntitySeSettings_construct(void *);
void *OrderAddEntitySe_create(void *);
extern char D_006E2E08[];
extern char D_006E1648[];
extern char D_006E2E18[];
extern char D_006E2BD0[];
extern char D_006E2E30[];
extern char D_006E2E38[];
extern char D_006E2E40[];

int script_c_ctrl_add_entity_se(void *state) {
    u8 data[0x80];

    EntitySeSettings_construct(data);
    FIELD(Key, 0x0) = script_getNameOr(state, 2, D_006E2E08, FIELD(Key, 0x0));
    FIELD(Key, 0x20) = script_getNameOr(state, 2, D_006E1648, FIELD(Key, 0x20));
    FIELD(Key, 0x50) = script_getNameOr(state, 2, D_006E2E18, FIELD(Key, 0x50));
    FIELD(f32, 0x70) = script_getNumber(state, 2, D_006E2BD0, FIELD(f32, 0x70));
    FIELD(f32, 0x74) = script_getNumber(state, 2, D_006E2E30, FIELD(f32, 0x74));
    FIELD(u8, 0x78) = script_getFlag(state, 2, D_006E2E38, FIELD(u8, 0x78));
    FIELD(u8, 0x79) = script_getFlag(state, 2, D_006E2E40, FIELD(u8, 0x79));
    lua_pushlightuserdata(state, OrderAddEntitySe_create(data));
    return 1;
}
}
