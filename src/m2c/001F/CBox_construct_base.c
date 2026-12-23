#include "common.h"
#include "m2c_macros.h"
extern s32 CBox_vtable, D_006DC4D0;
void *_Znwj(unsigned);
void *func_0044E420(u32);
void func_004CF090(void *);

void CBox_construct_base(void *self, s32 arg1) {
    /* matching device: preserve the unused 16-byte stack slot. */
    u8 scratch[0x10];
    s32 *list;
    void **node;

    M2C_FIELD(self, s32 **, 0) = &CBox_vtable;
    M2C_FIELD(self, s32 *, 0x10) = 0;
    M2C_FIELD(self, s32 *, 0x14) = 0;
    M2C_FIELD(self, s32 *, 0x18) = 0x64;
    M2C_FIELD(self, s32 *, 0x1C) = 0x64;
    M2C_FIELD(self, s32 *, 0x20) = 0;
    M2C_FIELD(self, s32 *, 0x24) = 0;
    M2C_FIELD(self, s32 *, 0x28) = 0x64;
    M2C_FIELD(self, s32 *, 0x2C) = 0x64;
    M2C_FIELD(self, s32 *, 0x30) = 0;
    list = _Znwj(4);
    node = func_0044E420(0xC);

    /* matching device: store the list head as a 32-bit address so the node links can move independently. */
    *list = (s32)node;
    node[0] = node;
    node[1] = node;
    M2C_FIELD(self, s32 **, 4) = list;
    M2C_FIELD(self, s32 **, 0x38) = &D_006DC4D0;
    func_004CF090(list);
    M2C_FIELD(self, s32 *, 0x30) = arg1;
    M2C_FIELD(self, s32 *, 8) = 0x80;
    M2C_FIELD(self, s32 *, 0x34) = 0;
    M2C_FIELD(self, s8 *, 0xC) = 0;
}
