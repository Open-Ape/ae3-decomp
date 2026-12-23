#include "common.h"

struct Key {
    s128 low, high;

    Key() : low(0), high(0) {}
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
f32 script_getNumber(void *, int, const char *, f32);
s32 **AntLionEntity_create(void *);
extern char D_006E0AB8[];
extern char D_006E0C50[];
extern char D_006E0C60[];
extern char D_006E0C68[];
extern char D_006E0C70[];

void script_new_ent_Antlion(void *state)
{
    /* matching device: give the keys 16-byte alignment for quadword stores. */
    u8 data[0x70] __attribute__((aligned(16)));
    FIELD(Key, 0x0).low = 0;
    FIELD(Key, 0x0).high = 0;
    /* matching device: the temporary shares the return slot of the next key lookup. */
    { Key temp; }
    FIELD(Key, 0x20).low = 0;
    FIELD(Key, 0x20).high = 0;
    FIELD(Key, 0x40).low = 0;
    FIELD(Key, 0x40).high = 0;
    FIELD(f32, 0x60) = 1000.0f;
    FIELD(f32, 0x64) = 500.0f;
    FIELD(f32, 0x68) = 1.0f;
    FIELD(Key, 0x20) = script_getName(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x40) = script_getName(state, 2, D_006E0C50, 0);
    FIELD(f32, 0x60) = script_getNumber(state, 2, D_006E0C60, 0);
    FIELD(f32, 0x64) = script_getNumber(state, 2, D_006E0C68, 0);
    FIELD(f32, 0x68) = script_getNumber(state, 2, D_006E0C70, FIELD(f32, 0x68));
    AntLionEntity_create(data);
}
}
