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
void PunchingEntitySettings_construct(void *);
int PunchingEntity_create(void *);
extern char D_006E0AB8[];
extern char D_006E0AC0[];
extern char D_006E0C48[];
extern char D_006E0F80[];
extern char D_006E0F90[];
extern char D_006E0FA0[];
extern char D_006E0FB0[];
extern char D_006E0FC8[];
extern char D_006E0FD8[];
extern char D_006E0FE0[];

void script_new_ent_Punching(void *state)
{
    u8 data[0x80];
    PunchingEntitySettings_construct(data);
    FIELD(Key, 0x20) = script_getName(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x40) = script_getName(state, 2, D_006E0AC0, 0);
    FIELD(s32, 0x60) = script_getNumber(state, 2, D_006E0C48, 0);
    FIELD(f32, 0x64) = script_getNumber(state, 2, D_006E0F80, FIELD(f32, 0x64));
    FIELD(u8, 0x68) = script_getFlag(state, 2, D_006E0F90, FIELD(u8, 0x68));
    FIELD(f32, 0x6C) = script_getNumber(state, 2, D_006E0FA0, FIELD(f32, 0x6C));
    FIELD(f32, 0x70) = script_getNumber(state, 2, D_006E0FB0, FIELD(f32, 0x70));
    FIELD(f32, 0x74) = script_getNumber(state, 2, D_006E0FC8, FIELD(f32, 0x74));
    FIELD(f32, 0x78) = script_getNumber(state, 2, D_006E0FD8, FIELD(f32, 0x78));
    FIELD(f32, 0x7C) = script_getNumber(state, 2, D_006E0FE0, FIELD(f32, 0x7C));
    PunchingEntity_create(data);
}
}
