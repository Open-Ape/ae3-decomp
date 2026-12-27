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
Key script_getName(void *, int, const char *, const char *);
Key script_getNameOr(void *, int, const char *, Key);
f32 script_getNumber(void *, int, const char *, f32);
void TieEntitySettings_construct(void *);
void *TieEntity_create(void *);
extern char D_006E0AB8[];
extern char D_006E0AC0[];
extern char D_006E0AE0[];
extern char D_006E0C20[];
extern char D_006E0C30[];
extern char D_006E0C38[];
extern char D_006E0C48[];

void script_new_ent_Tie(void *state) {
    u8 data[0xc0];

    TieEntitySettings_construct(data);
    FIELD(Key, 0x20) = script_getName(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x40) = script_getName(state, 2, D_006E0AC0, 0);
    FIELD(Key, 0x60) = script_getName(state, 2, D_006E0AE0, 0);
    FIELD(Key, 0x90) = script_getNameOr(state, 2, D_006E0C20, FIELD(Key, 0x90));
    FIELD(f32, 0xb4) = script_getNumber(state, 2, D_006E0C30, FIELD(f32, 0xb4));
    FIELD(f32, 0xb0) = script_getNumber(state, 2, D_006E0C38, FIELD(f32, 0xb0));
    FIELD(s32, 0x80) = (s32)script_getNumber(state, 2, D_006E0C48, (f32)FIELD(s32, 0x80));
    TieEntity_create(data);
}
}
