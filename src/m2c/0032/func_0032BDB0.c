#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 lo, hi; } Name;
/* matching device: packed handle for the unaligned four-byte transfer. */
typedef struct { s32 id; } __attribute__((packed)) Handle;
void *func_0016533C(u16 *);
Handle *func_00165578(Handle *, const Name *, u128);
void func_00168838(f32, f32);
void func_0032A458(void *, const char *, s32, s32, f32);
Name Octaword_fromText(const char *);
u128 func_0047DACC(u128, f32);
extern const s32 D_006499C0;
extern const char D_0070C850[], D_0070C858[], D_0070C860[], D_0070C868[];

void func_0032BDB0(void *self)
{
    Handle handle;
    Name name;
    const char *key;
    void *obj;
    void *ref;
    s32 state = M2C_FIELD(self, s32 *, 0x3AC);
    if (state == 3) {
        key = D_0070C850;
        M2C_FIELD(self, s32 *, 0x3AC) = 4;
        if (D_006499C0 != 2 && D_006499C0 != state) {
            if (D_006499C0 == 1) key = D_0070C860;
            else key = D_0070C858;
        }
        ref = self + 0x3D8;
        func_0032A458(self, key, 6, 0, 1.2999998f);
        name = Octaword_fromText(D_0070C868);
        func_00165578(&handle, &name, func_0047DACC(M2C_FIELD(self, u128 *, 0x80), M2C_FIELD(self, f32 *, 0xBC)));
        *(Handle *)ref = handle;
        obj = func_0016533C(ref);
        M2C_FIELD(obj, s32 *, 4) = 0;
        M2C_FIELD(obj, s32 *, 0) = -1;
        M2C_FIELD(func_0016533C(ref), void **, 8) = self + 0x3F0;
        func_00168838(10.0f, 0.2f);
        M2C_FIELD(self, s32 *, 0x5C) = 0;
    }
}
