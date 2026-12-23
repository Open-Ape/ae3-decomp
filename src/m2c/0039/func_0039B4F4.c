#include "common.h"
#include "m2c_macros.h"

typedef struct {
    s32 mode;
    void *data;
    s32 count;
    u8 pad[20];
} Key;

void func_003AFC08();
s32 func_003B76D0();
u32 func_003B7740(void *, f32);
void func_003B7798();
void *func_003B7A00();
extern void *D_00649434;

typedef struct { s128 lo, hi; } Name;
extern Name D_0071EDA0;
s32 func_0028A31C();
s32 func_0028A53C();
s32 func_003AFB68();
void *func_003AFE00(s32, s32);
u64 *func_003AFE58(u64 *, u64, u64);
u64 *func_003B0AA8(u64 *, u64, u64, u64, u64, u64);

void func_0039B4F4(void)
{
    Name name = D_0071EDA0;
    Key key;
    s32 id;
    void *table;
    void *entry;
    u64 *packet;

    id = func_0028A53C(func_0028A31C(), &name);
    if (id >= 0) {
        table = M2C_FIELD(D_00649434, void **, 0x34);
        func_003AFC08(&key);
        key.mode = 0;
        key.data = &id;
        key.count = 1;
        entry = func_003B7A00(table, &key);
        func_003B76D0(table, entry);
        packet = (u64 *)func_003B7740(table, 0.0f);
        packet = func_003AFE58(packet, 0x42, 0x8000000048ULL);
        packet = func_003AFE58(packet, 8, 0);
        packet = func_003AFE58(packet, 0x47, 0x30002);
        packet = func_003AFE00((s32)packet, func_003AFB68(entry, 0));
        packet = func_003B0AA8(packet, 0x76007800, 0x7E008800, 0, 0x10001000, 0x80808080ULL);
        func_003B7798(table, packet);
    }
}
