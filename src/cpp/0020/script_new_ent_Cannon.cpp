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
void CannonEntitySettings_construct(void *);
void *CannonEntity_create(void *);
extern char D_006E0AB8[];
extern char D_006E0AC0[];
extern char D_006E1048[];
extern char D_006E1058[];
extern char D_006E1068[];
extern char D_006E1070[];
extern char D_006E1088[];
extern char D_006E10A0[];
extern char D_006E10B8[];
extern char D_006E10D0[];
extern char D_006E10E8[];
extern char D_006E1100[];
extern char D_006E1118[];
extern char D_006E1130[];
extern char D_006E1148[];
extern char D_006E1160[];
extern char D_006E1178[];
extern char D_006E1190[];
extern char D_006E11A0[];
extern char D_006E11B0[];
extern char D_006E11C0[];
extern char D_006E11D0[];
extern char D_006E11E8[];
extern char D_006E11F8[];

void script_new_ent_Cannon(void *state) {
    u8 data[0x2a0];

    CannonEntitySettings_construct(data);
    FIELD(Key, 0x20) = script_getName(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x40) = script_getName(state, 2, D_006E0AC0, 0);
    FIELD(f32, 0x60) = script_getNumber(state, 2, D_006E1048, FIELD(f32, 0x60));
    FIELD(f32, 0x64) = script_getNumber(state, 2, D_006E1058, FIELD(f32, 0x64));
    FIELD(f32, 0x68) = script_getNumber(state, 2, D_006E1068, FIELD(f32, 0x68));
    FIELD(Key, 0x70) = script_getName(state, 2, D_006E1070, 0);
    FIELD(Key, 0x90) = script_getName(state, 2, D_006E1088, 0);
    FIELD(Key, 0xb0) = script_getName(state, 2, D_006E10A0, 0);
    FIELD(Key, 0xd0) = script_getName(state, 2, D_006E10B8, 0);
    FIELD(Key, 0xf0) = script_getName(state, 2, D_006E10D0, 0);
    FIELD(Key, 0x110) = script_getName(state, 2, D_006E10E8, 0);
    FIELD(Key, 0x130) = script_getName(state, 2, D_006E1100, 0);
    FIELD(Key, 0x150) = script_getName(state, 2, D_006E1118, 0);
    FIELD(Key, 0x170) = script_getName(state, 2, D_006E1130, 0);
    FIELD(Key, 0x190) = script_getName(state, 2, D_006E1148, 0);
    FIELD(Key, 0x1b0) = script_getName(state, 2, D_006E1160, 0);
    FIELD(Key, 0x1d0) = script_getName(state, 2, D_006E1178, 0);
    FIELD(f32, 0x1f0) = script_getNumber(state, 2, D_006E1190, FIELD(f32, 0x1f0));
    FIELD(Key, 0x200) = script_getNameOr(state, 2, D_006E11A0, FIELD(Key, 0x200));
    FIELD(Key, 0x220) = script_getNameOr(state, 2, D_006E11B0, FIELD(Key, 0x220));
    FIELD(Key, 0x240) = script_getNameOr(state, 2, D_006E11C0, FIELD(Key, 0x240));
    FIELD(Key, 0x270) = script_getNameOr(state, 2, D_006E11D0, FIELD(Key, 0x270));
    FIELD(f32, 0x260) = script_getNumber(state, 2, D_006E11E8, FIELD(f32, 0x260));
    FIELD(u8, 0x290) = script_getFlag(state, 2, D_006E11F8, FIELD(u8, 0x290));
    CannonEntity_create(data);
}
}
