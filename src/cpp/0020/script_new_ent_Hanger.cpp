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
u8 script_getFlag(void *, int, const char *, u8);
f32 script_getNumber(void *, int, const char *, f32);
void HangerEntitySettings_construct(void *);
void *HangerEntity_create(void *);
extern char D_006E0AB8[];
extern char D_006E0AD0[];
extern char D_006E0AE0[];
extern char D_006E0AF0[];
extern char D_006E0B00[];
extern char D_006E0B18[];
extern char D_006E0B20[];
extern char D_006E0B30[];
extern char D_006E0B40[];
extern char D_006E0B50[];

void script_new_ent_Hanger(void *state) {
    u8 data[0xc0];

    HangerEntitySettings_construct(data);
    FIELD(Key, 0x20) = script_getName(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x40) = script_getName(state, 2, D_006E0AD0, 0);
    FIELD(Key, 0x60) = script_getName(state, 2, D_006E0AE0, 0);
    FIELD(f32, 0x80) = script_getNumber(state, 2, D_006E0AF0, 0);
    FIELD(u8, 0x84) = script_getFlag(state, 2, D_006E0B00, FIELD(u8, 0x84));
    FIELD(f32, 0x88) = script_getNumber(state, 2, D_006E0B18, FIELD(f32, 0x88));
    FIELD(f32, 0x8c) = script_getNumber(state, 2, D_006E0B20, FIELD(f32, 0x8c));
    FIELD(f32, 0x90) = script_getNumber(state, 2, D_006E0B30, FIELD(f32, 0x90));
    FIELD(f32, 0x94) = script_getNumber(state, 2, D_006E0B40, FIELD(f32, 0x94));
    FIELD(Key, 0xa0) = script_getNameOr(state, 2, D_006E0B50, FIELD(Key, 0xa0));
    HangerEntity_create(data);
}
}
