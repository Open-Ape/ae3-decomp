#include "common.h"
#include "m2c_macros.h"

/* Inferred from the two name copies and the shared base constructor. */
struct CtorName { u128 a, b; };

extern "C" {
void func_0020AE70(void *, const void *, s32, const CtorName *, s32);
void func_0035AB88(void *, const char *);
void func_003885BC(void *);
extern M2C_UNK D_006B71E8;
extern M2C_UNK D_006B7220;
extern M2C_UNK D_006B7238;
extern M2C_UNK D_0071D9A0;

void func_0061798C(u8 *self, const CtorName *key, const CtorName *first, s32 id, const char *text, const CtorName *second)
{
    func_0020AE70(self, &D_0071D9A0, 0x120, key, 5);
    M2C_FIELD(self, M2C_UNK **, 0) = &D_006B71E8;
    M2C_FIELD(self, M2C_UNK **, 0x60) = &D_006B7220;
    M2C_FIELD(self, void **, 0x64) = self;
    M2C_FIELD(self, s32 *, 0x68) = id;
    M2C_FIELD(self, bool *, 0x6C) = false;
    M2C_FIELD(self, bool *, 0x6D) = false;
    func_0035AB88(self + 0x80, text);
    func_003885BC(self + 0xA0);
    u128 start = first->a;
    M2C_FIELD(self, void **, 0xF0) = 0;
    M2C_FIELD(self, u128 *, 0xB0) = start;
    M2C_FIELD(self, u128 *, 0xC0) = first->b;
    M2C_FIELD(self, u128 *, 0xD0) = second->a;
    M2C_FIELD(self, bool *, 0xF8) = false;
    M2C_FIELD(self, u128 *, 0xE0) = second->b;
    M2C_FIELD(self, bool *, 0x100) = false;
    M2C_FIELD(self, s32 *, 0x104) = M2C_FIELD(self, s32 *, 0x108) = 9;
    M2C_FIELD(self, M2C_UNK **, 0xFC) = &D_006B7238;
    M2C_FIELD(self, s32 *, 0x10C) = 0;
    M2C_FIELD(self, bool *, 0x110) = false;
}
}
