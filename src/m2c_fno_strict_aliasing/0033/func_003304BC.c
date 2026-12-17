#include "common.h"
#include "m2c_macros.h"

s32 func_00268B34(void *, s32);
void func_003235D4(void *, s32, u32);
M2C_UNK **func_003244CC(void *, void *);
M2C_UNK func_003307D4();
M2C_UNK func_003309C8();
void *func_00333B48(s32);
void *func_003345B4(s32);
void *func_00334868(s32);
void *func_0033556C(s32);
void *func_003362F8(s32);
void *func_00337B4C(s32);
void *func_003390F4(s32);
M2C_UNK **func_00339748(s32);
s128 *func_00339CD8(s32);
void func_00344534(void *, s32);
s32 func_00350970(void);
s32 func_00350D00(s32, s32, s32);
extern M2C_UNK D_006B2A40;
extern const s128 D_0070D610[2];

/* matching device: -fno-strict-aliasing maintains load order across the key copy. */
void func_003304BC(void *self, s32 arg1)
{
    s128 keys[6];
    s32 *slot;
    s32 i;
    void *value;

    func_003235D4(self, arg1, 12);
    i = 0;
    slot = self + 0x30;
    M2C_FIELD(self, M2C_UNK **, 0) = &D_006B2A40;
    /* matching device: preserve the one-element initialization loop. */
    do {
        *slot = 0;
        i++;
        slot++;
    } while (i == 0);
    M2C_FIELD(self, s32 *, 0x34) = -1;
    func_00350D00((s32)keys, 0, 0);
    keys[2] = keys[0];
    keys[3] = keys[1];
    M2C_FIELD(self, void **, 0x30) = func_003244CC(self, &keys[2]);
    if (func_00350970() == 1) {
        keys[4] = D_0070D610[0];
        keys[5] = D_0070D610[1];
        void *entry = M2C_FIELD(self, void **, 0x30);
        func_00268B34(*M2C_FIELD(entry, void ***, 4), (s32)&keys[4]);
    }
    func_00344534((void *)arg1, 0);
    if (func_00350970() == 0)
        func_003307D4(self);
    else
        func_003309C8(self);

    value = func_00334868(arg1);
    M2C_FIELD(M2C_FIELD(self, void **, 0xC), void **, 0) = value;
    value = func_00333B48(arg1);
    M2C_FIELD(M2C_FIELD(self, void **, 0xC), void **, 4) = value;
    value = func_003362F8(arg1);
    M2C_FIELD(M2C_FIELD(self, void **, 0xC), void **, 8) = value;
    value = func_00337B4C(arg1);
    M2C_FIELD(M2C_FIELD(self, void **, 0xC), void **, 0xC) = value;
    value = func_0033556C(arg1);
    M2C_FIELD(M2C_FIELD(self, void **, 0xC), void **, 0x10) = value;
    value = func_00339748(arg1);
    M2C_FIELD(M2C_FIELD(self, void **, 0xC), void **, 0x14) = value;
    value = func_003390F4(arg1);
    M2C_FIELD(M2C_FIELD(self, void **, 0xC), void **, 0x18) = value;
    value = func_003345B4(arg1);
    M2C_FIELD(M2C_FIELD(self, void **, 0xC), void **, 0x1C) = value;
    value = func_00339CD8(arg1);
    M2C_FIELD(M2C_FIELD(self, void **, 0xC), void **, 0x2C) = value;
}
