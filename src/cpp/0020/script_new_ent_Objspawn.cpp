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
void ObjspawnEntitySettings_construct(void *);
void *ObjspawnEntity_create(void *);
extern char D_006E0AB8[];
extern char D_006E1210[];
extern char D_006E1220[];
extern char D_006E1230[];
extern char D_006E1240[];
extern char D_006E1250[];
extern char D_006E0B40[];
extern char D_006E1260[];
extern char D_006E1270[];
extern char D_006E0AE0[];
extern char D_006E0A80[];
extern char D_006E0C60[];
extern char D_006E1280[];
extern char D_006E1290[];
extern char D_006E12A0[];
extern char D_006E12B8[];
extern char D_006E12C8[];

void script_new_ent_Objspawn(void *state) {
    u8 data[0x190];

    ObjspawnEntitySettings_construct(data);
    FIELD(Key, 0x20) = script_getName(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x40) = script_getName(state, 2, D_006E1210, 0);
    FIELD(Key, 0x60) = script_getName(state, 2, D_006E1220, 0);
    FIELD(Key, 0x80) = script_getName(state, 2, D_006E1230, 0);
    FIELD(Key, 0xa0) = script_getName(state, 2, D_006E1240, 0);
    FIELD(Key, 0xc0) = script_getName(state, 2, D_006E1250, 0);
    FIELD(f32, 0x140) = script_getNumber(state, 2, D_006E0B40, 0);
    FIELD(f32, 0x144) = script_getNumber(state, 2, D_006E1260, 0);
    FIELD(f32, 0x148) = script_getNumber(state, 2, D_006E1270, 0);
    FIELD(Key, 0xe0) = script_getNameOr(state, 2, D_006E0AE0, FIELD(Key, 0xe0));
    FIELD(Key, 0x100) = script_getNameOr(state, 2, D_006E0A80, FIELD(Key, 0x100));
    FIELD(f32, 0x14c) = script_getNumber(state, 2, D_006E0C60, FIELD(f32, 0x14c));
    FIELD(Key, 0x120) = script_getNameOr(state, 2, D_006E1280, FIELD(Key, 0x120));
    FIELD(u8, 0x150) = script_getFlag(state, 2, D_006E1290, FIELD(u8, 0x150));
    FIELD(f32, 0x154) = script_getNumber(state, 2, D_006E12A0, FIELD(f32, 0x154));
    FIELD(Key, 0x160) = script_getNameOr(state, 2, D_006E12B8, FIELD(Key, 0x160));
    FIELD(f32, 0x180) = script_getNumber(state, 2, D_006E12C8, FIELD(f32, 0x180));
    ObjspawnEntity_create(data);
}
}
