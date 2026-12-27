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
void HugeSpecterEntitySettings_construct(void *);
void *HugeSpecterEntity_create(s32);
extern char D_006E0AB8[];
extern char D_006E1430[];
extern char D_006E1440[];
extern char D_006E1450[];
extern char D_006E1468[];
extern char D_006E0AC0[];
extern char D_006E1480[];
extern char D_006E1498[];

void script_new_ent_HugeSpecter(void *state) {
    u8 data[0x100];

    HugeSpecterEntitySettings_construct(data);
    FIELD(Key, 0x0) = script_getNameOr(state, 2, D_006E0AB8, FIELD(Key, 0x0));
    FIELD(Key, 0x40) = script_getNameOr(state, 2, D_006E1430, FIELD(Key, 0x40));
    FIELD(Key, 0x60) = script_getNameOr(state, 2, D_006E1440, FIELD(Key, 0x60));
    FIELD(Key, 0x80) = script_getNameOr(state, 2, D_006E1450, FIELD(Key, 0x80));
    FIELD(Key, 0xa0) = script_getNameOr(state, 2, D_006E1468, FIELD(Key, 0xa0));
    FIELD(Key, 0x20) = script_getNameOr(state, 2, D_006E0AC0, FIELD(Key, 0x20));
    FIELD(Key, 0xc0) = script_getNameOr(state, 2, D_006E1480, FIELD(Key, 0xc0));
    FIELD(Key, 0xe0) = script_getNameOr(state, 2, D_006E1498, FIELD(Key, 0xe0));
    HugeSpecterEntity_create((s32)data);
}
}
