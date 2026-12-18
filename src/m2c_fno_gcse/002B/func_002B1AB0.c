/* matching device: folder disables global common subexpression elimination to preserve slot addressing. */
#include "common.h"
#include "m2c_macros.h"

s32 func_002A1988(void);
f32 func_002ABCB4(u8 *);
void func_0038D9CC(void **, s32);
void func_0038DBF8(void **, f32, u8);
void func_0038DE20(void **, f32, f32, f32);
void func_0038EBB8(void **, f32, f32);
void func_0038F10C(void **, f32);
void func_0038F3CC(void **, f32);
void func_0038F560(void **, f32);
void func_0038F5D4(void **, s32, f32);
void func_0038F858(void **, f32, f32, f32);
extern u8 *D_006A3318;

void func_002B1AB0(u8 *self)
{
    f32 x;
    f32 y;
    void *groupBase;
    s32 offset;
    u32 i;
    void **group;
    void **firstGroup;
    void **secondGroup;
    void **thirdGroup;
    void **scaleGroup;
    void **positionGroup;
    void **lastGroup;
    void *digitSlot;
    void *frameValue;
    void *colorValue;
    void *scaleSlot;
    void *otherValue;
    void *frameSlot;
    void *colorSlot;
    void *otherSlot;
    void *flag;

    if (func_002A1988() == 0) {
        i = 0;
        do {
            flag = (void *)(i + (u32)self);
            groupBase = self + 4;
            if (M2C_FIELD(flag, u8 *, 0x64) != 0) {
                offset = i * 4;
                group = M2C_FIELD((void *)(offset + (s32)groupBase), void ***, 0x40);
                if (group != NULL) {
                    func_0038D9CC(group, 0xC);
                    switch (i) {
                    case 0:
                        digitSlot = (void *)(offset + (s32)groupBase);
                        func_0038F5D4(M2C_FIELD(digitSlot, void ***, 0x40), M2C_FIELD(self, s32 *, 0x14), (f32) M2C_FIELD(self, s32 *, 0x28));
                        func_0038F5D4(M2C_FIELD(digitSlot, void ***, 0x40), M2C_FIELD(self, s32 *, 0x18), (f32) M2C_FIELD(self, s32 *, 0x2C));
                        func_0038F5D4(M2C_FIELD(digitSlot, void ***, 0x40), M2C_FIELD(self, s32 *, 0x1C), (f32) M2C_FIELD(self, s32 *, 0x30));
                        func_0038F5D4(M2C_FIELD(digitSlot, void ***, 0x40), M2C_FIELD(self, s32 *, 0x20), (f32) M2C_FIELD(self, s32 *, 0x34));
                        func_0038F5D4(M2C_FIELD(digitSlot, void ***, 0x40), M2C_FIELD(self, s32 *, 0x24), (f32) M2C_FIELD(self, s32 *, 0x38));
                        positionGroup = M2C_FIELD(digitSlot, void ***, 0x40);
                        x = M2C_FIELD(self, f32 *, 0);
                        y = M2C_FIELD(self, f32 *, 4);
setPosition:
                        func_0038EBB8(positionGroup, x, y);
                        break;
                    case 1:
                        frameSlot = (void *)(offset + (s32)groupBase);
                        firstGroup = M2C_FIELD(frameSlot, void ***, 0x40);
                        frameValue = (void *)(offset + (u32)(self + 0xC));
                        func_0038F560(firstGroup, (M2C_FIELD(*firstGroup, f32 *, 8) - 1.0f) * M2C_FIELD(frameValue, f32 *, 0x60));
                        secondGroup = M2C_FIELD(frameSlot, void ***, 0x40);
                        func_0038F10C(secondGroup, (M2C_FIELD(*secondGroup, f32 *, 8) - 1.0f) * M2C_FIELD(frameValue, f32 *, 0x60));
                        thirdGroup = M2C_FIELD(frameSlot, void ***, 0x40);
                        func_0038F858(thirdGroup, (M2C_FIELD(*thirdGroup, f32 *, 8) - 1.0f) * M2C_FIELD(frameValue, f32 *, 0x60), 1.0f, 1.0f);
                        lastGroup = M2C_FIELD(frameSlot, void ***, 0x40);
                        func_0038F3CC(lastGroup, (M2C_FIELD(*lastGroup, f32 *, 8) - 1.0f) * M2C_FIELD(frameValue, f32 *, 0x60));
                        break;
                    case 2:
                        colorSlot = (void *)(offset + (s32)groupBase);
                        colorValue = (void *)(offset + (u32)(self + 0xC));
                        func_0038F560(M2C_FIELD(colorSlot, void ***, 0x40), M2C_FIELD(colorValue, f32 *, 0x80));
                        func_0038F10C(M2C_FIELD(colorSlot, void ***, 0x40), M2C_FIELD(colorValue, f32 *, 0x80));
                        func_0038F858(M2C_FIELD(colorSlot, void ***, 0x40), M2C_FIELD(colorValue, f32 *, 0x80), 1.0f, 1.0f);
                        func_0038F3CC(M2C_FIELD(colorSlot, void ***, 0x40), M2C_FIELD(colorValue, f32 *, 0x80));
                        func_0038DE20(M2C_FIELD(colorSlot, void ***, 0x40), M2C_FIELD(self, f32 *, 8), M2C_FIELD(self, f32 *, 0xC), M2C_FIELD(self, f32 *, 0x10));
                        positionGroup = M2C_FIELD(colorSlot, void ***, 0x40);
                        x = M2C_FIELD(self, f32 *, 0x3C);
                        y = M2C_FIELD(self, f32 *, 0x40);
                        goto setPosition;
                    case 4:
                        scaleSlot = (void *)(offset + (s32)groupBase);
                        scaleGroup = M2C_FIELD(scaleSlot, void ***, 0x40);
                        func_0038F10C(scaleGroup, (M2C_FIELD(*scaleGroup, f32 *, 8) - 1.0f) * M2C_FIELD((self + offset), f32 *, 0x6C));
                        func_0038EBB8(M2C_FIELD(scaleSlot, void ***, 0x40), M2C_FIELD(self, f32 *, 0), M2C_FIELD(self, f32 *, 4));
                        func_0038DE20(M2C_FIELD(scaleSlot, void ***, 0x40), M2C_FIELD(self, f32 *, 8), M2C_FIELD(self, f32 *, 0xC), M2C_FIELD(self, f32 *, 0x10));
                        break;
                    case 3:
                    case 5:
                    case 6:
                    case 7:
                        otherSlot = (void *)(offset + (s32)groupBase);
                        otherValue = (void *)(offset + (u32)(self + 0xC));
                        func_0038F10C(M2C_FIELD(otherSlot, void ***, 0x40), M2C_FIELD(otherValue, f32 *, 0x80));
                        func_0038F858(M2C_FIELD(otherSlot, void ***, 0x40), M2C_FIELD(otherValue, f32 *, 0x80), 1.0f, 1.0f);
                        func_0038F3CC(M2C_FIELD(otherSlot, void ***, 0x40), M2C_FIELD(otherValue, f32 *, 0x80));
                        break;
                    }
                    func_0038DBF8(M2C_FIELD(((u8 *)self + (i << 2)), void ***, 0x44), func_002ABCB4(D_006A3318), 0);
                }
            }
            i += 1;
            M2C_FIELD(flag, u8 *, 0x64) = 0U;
        } while ((s32) i < 8);
    }
}
