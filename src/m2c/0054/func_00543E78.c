#include "common.h"
#include "m2c_macros.h"

typedef struct {
    f32 f;
    u32 *data;
    u32 n, a, b, c;
} Key;

void func_003AFC08(Key *);
void *func_003B7A00(void *, Key *);
s32 func_003B76D0(void *, void *);
u32 func_003B7740(void *, f32);

s32 func_003B7708(void *, s32);
u64 *func_003B2EA8(u64 *, const void *, u8);
extern void *D_00649434;
extern void *const D_0064943C;

u64 *func_00543E78(void *self)
{
    Key key __attribute__((aligned(16)));
    u64 *packet;
    /* matching device: test the cached pointer in a temporary. */
    register u64 *original asm("t7") = M2C_FIELD(self, u64 **, 0xC6C);
    __asm__("" : "+r"(original));
    packet = original;
    if (!original) {
        void *table = M2C_FIELD(D_00649434, void **, 0x2C);
        void *entry;
        M2C_FIELD(self, void **, 0xC64) = table;
        func_003B7708(table, M2C_FIELD(D_0064943C, s32 *, 4));
        func_003AFC08(&key);
        key.data = (u32 *)((u8 *)self + 0xC70);
        key.n = 2;
        entry = func_003B7A00(M2C_FIELD(self, void **, 0xC64), &key);
        M2C_FIELD(self, void **, 0xC68) = entry;
        func_003B76D0(M2C_FIELD(self, void **, 0xC64), entry);
        packet = (u64 *)func_003B7740(M2C_FIELD(self, void **, 0xC64), 0.0f);
        M2C_FIELD(self, u64 **, 0xC6C) = packet;
        packet = func_003B2EA8(packet, M2C_FIELD(self, void **, 0xC64), 1);
        M2C_FIELD(self, u64 **, 0xC6C) = packet;
    }
    return packet;
}
