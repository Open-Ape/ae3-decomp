#include "common.h"
#include "m2c_macros.h"

s32 func_002B5640(void *);
void func_0038C16C(void *);
void func_0038C780(void *);
void func_004D9A50(void *);
extern u8 D_006B0150[]; /* the class's function table */

/* Constructor. The parts at 0x30, 0x80 and 0x110 share one constructor, the seven at 0x230 another. The last two parts
   keep a pointer to the first. */
void func_0052DBA0(void *self, void *source, void *target, void *context) {
    void *firstPart;

    M2C_FIELD(self, s8 *, 4) = 0;
    M2C_FIELD(self, void **, 0) = D_006B0150;
    /* matching device: the table store as an asm operand keeps the retail order of the register saves. */
    __asm__("" : "+m"(M2C_FIELD(self, void **, 0)));
    M2C_FIELD(self, s8 *, 0xC) = 1;
    M2C_FIELD(self, void **, 0x10) = source;
    M2C_FIELD(self, void **, 0x14) = target;
    firstPart = self + 0x30;
    M2C_FIELD(self, void **, 0x18) = context;
    M2C_FIELD(self, s8 *, 5) = 0;
    M2C_FIELD(self, s8 *, 6) = 0;
    M2C_FIELD(self, s32 *, 8) = 0;
    M2C_FIELD(self, s32 *, 0x1C) = 0;
    M2C_FIELD(self, s8 *, 0x2C) = 0;
    func_002B5640(firstPart);

    func_002B5640(self + 0x80);
    M2C_FIELD(self, void **, 0xDC) = firstPart;
    M2C_FIELD(self, s8 *, 0xD0) = 0;
    M2C_FIELD(self, s32 *, 0xE0) = 0;
    M2C_FIELD(self, s8 *, 0xF0) = 0;

    func_002B5640(self + 0x110);
    M2C_FIELD(self, void **, 0x17C) = firstPart;
    M2C_FIELD(self, s32 *, 0x190) = -1;
    M2C_FIELD(self, void **, 0x1BC) = target;
    M2C_FIELD(self, void **, 0x1C0) = context;
    M2C_FIELD(self, s8 *, 0x1C4) = source == NULL;
    M2C_FIELD(self, s32 *, 0x160) = 0;
    M2C_FIELD(self, s32 *, 0x164) = 0;
#ifndef VERSION_SCPS_15096
    M2C_FIELD(self, s8 *, 0x168) = 0;
#endif
    M2C_FIELD(self, s32 *, 0x174) = 0;
    M2C_FIELD(self, s8 *, 0x184) = 0;
    M2C_FIELD(self, s32 *, 0x18C) = 0;
    M2C_FIELD(self, s32 *, 0x198) = 0;

    func_004D9A50(self + 0x230);
    func_004D9A50(self + 0x290);
    func_004D9A50(self + 0x2F0);
    func_004D9A50(self + 0x350);
    func_004D9A50(self + 0x3B0);
    func_004D9A50(self + 0x410);
    func_004D9A50(self + 0x470);
    func_0038C16C(self + 0x4D0);
    func_0038C780(self + 0x530);
}
