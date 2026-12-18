#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void func_0031C628(void *, u32);
void func_003235D4(void *, s32, u32);
M2C_UNK **func_003244CC(void *, void *);
void *func_003327B0(void *, s32);
void func_0033BE88(void *, const void *, const void *, s32);
void func_00344534(void *, s32);
s32 func_00350D00(s32, s32, s32);
void func_003554D4(void *);
void func_0035AB88(void *, const char *);
void func_00593718(s32 *);

extern s32 D_00697178;
extern M2C_UNK D_006B2848;
extern M2C_UNK D_006B2870;
extern M2C_UNK D_006B2898;
extern M2C_UNK D_006B28F0;
extern const char D_0070CF18[];
extern const char D_0070CF20[];
extern const char D_0070CF28[];
extern const char D_0070CF30[];

void func_0032D620(void *self, s32 owner) {
    /* matching device: align the temporary names for quadword copies. */
    u8 sp[0xE0] __attribute__((aligned(16)));
    f32 reset;
    s128 empty;
    s128 zeroVector;
    s32 *slot;
    u32 i;
    void **slots;
    void *firstChild;
    void *secondChild;
    void *child;

    func_003235D4(self, owner, 1);
    i = 0;
    slot = self + 0x30;
    M2C_FIELD(self, M2C_UNK **, 0) = &D_006B2898;
    do {
        *slot = 0;
        i += 1;
        slot += 1;
    } while (i < 3U);
    M2C_FIELD(self, s8 *, 0x44) = 0;
    M2C_FIELD(self, s8 *, 0x45) = 0;
    M2C_FIELD(self, s8 *, 0x46) = 0;
    M2C_FIELD(self, s32 *, 0x90) = 0;
    func_00350D00((s32)sp, 3, 0);
    M2C_FIELD(sp, s128 *, 0x20) = M2C_FIELD(sp, s128 *, 0x0);
    M2C_FIELD(sp, s128 *, 0x30) = M2C_FIELD(sp, s128 *, 0x10);
    M2C_FIELD(self, void **, 0x30) = func_003244CC(self, sp + 0x20);
    func_00344534((void *)owner, 0);
    slots = M2C_FIELD(self, void ***, 0xC);

    firstChild = _Znwj(0xA0);
    func_003327B0(sp + 0x40, (s32)D_0070CF18);
    /* matching device: pass the same name in both argument registers. */
    register void *first asm("a1") = sp + 0x40;
    register void *second asm("a2") = sp + 0x40;
    func_0033BE88(firstChild, first, second, 0);
    M2C_FIELD(firstChild, s32 *, 0x6C) = owner;
    M2C_FIELD(firstChild, s32 *, 0x70) = 0xD;
    M2C_FIELD(firstChild, s8 *, 0x74) = 0;
    M2C_FIELD(firstChild, s8 *, 0x75) = 0;
    M2C_FIELD(firstChild, s8 *, 0x76) = 0;
    M2C_FIELD(firstChild, M2C_UNK **, 0) = &D_006B28F0;
    M2C_FIELD(firstChild, s32 *, 0x78) = 0;
    M2C_FIELD(firstChild, s32 *, 0x7C) = 0;
    func_0031C628(firstChild + 0x80, 2);
    *slots = firstChild;
    D_00697178 = (s32)firstChild;
    M2C_FIELD(self, s32 *, 0x3C) = 0;
    M2C_FIELD(self, s32 *, 0x40) = 0;

    secondChild = _Znwj(0xB0);
    func_00350D00((s32)(sp + 0xA0), 3, (s32)D_0070CF20);
    func_0035AB88(sp + 0xC0, D_0070CF28);
    func_0033BE88(secondChild, sp + 0xA0, sp + 0xC0, 1);
    M2C_FIELD(self, void **, 0x34) = secondChild;
    M2C_FIELD(secondChild, s32 *, 0xA0) = (s32)self;
    M2C_FIELD(secondChild, M2C_UNK **, 0) = &D_006B2870;

    child = _Znwj(0x350);
    empty = 0;
    M2C_FIELD(sp, s128 *, 0xC0) = empty;
    M2C_FIELD(sp, s128 *, 0xD0) = empty;
    func_00350D00((s32)(sp + 0x80), 3, (s32)D_0070CF30);
    func_0033BE88(child, sp + 0x80, sp + 0xC0, 1);
    M2C_FIELD(child, M2C_UNK **, 0) = &D_006B2848;
    func_003554D4(child + 0x70);
    M2C_FIELD(child, f32 *, 0x204) = 0;
    zeroVector = 0;
    M2C_FIELD(child, f32 *, 0x200) = 0;
    /* matching device: reload the reset value once for all float fields. */
    reset = M2C_FIELD(child, volatile f32 *, 0x204);
    /* matching device: store the child address as a word after both scalar resets. */
    M2C_FIELD(self, s32 *, 0x38) = (s32)child;
    M2C_FIELD(child, f32 *, 0x24C) = reset;
    M2C_FIELD(child, f32 *, 0x254) = reset;
    M2C_FIELD(child, f32 *, 0x250) = reset;
    M2C_FIELD(child, f32 *, 0x244) = reset;
    M2C_FIELD(child, f32 *, 0x240) = reset;
    M2C_FIELD(child, f32 *, 0xD4) = reset;
    M2C_FIELD(child, f32 *, 0xD0) = reset;
    M2C_FIELD(child, f32 *, 0x11C) = reset;
    M2C_FIELD(child, f32 *, 0x124) = reset;
    M2C_FIELD(child, f32 *, 0x120) = reset;
    M2C_FIELD(child, f32 *, 0x114) = reset;
    M2C_FIELD(child, f32 *, 0x110) = reset;
    M2C_FIELD(child, void **, 0x340) = self;
    M2C_FIELD(child, s128 *, 0x210) = zeroVector;
    M2C_FIELD(child, s128 *, 0x230) = zeroVector;
    M2C_FIELD(child, s128 *, 0x220) = zeroVector;
    M2C_FIELD(child, s128 *, 0xE0) = zeroVector;
    M2C_FIELD(child, s128 *, 0x100) = zeroVector;
    M2C_FIELD(child, s128 *, 0xF0) = zeroVector;
    /* matching device: delay the owner update until all six vectors are clear. */
    asm("" : "+r"(self));
    M2C_FIELD(self, f32 *, 0x60) = reset;
    M2C_FIELD(child, _Bool *, 0x344) = 0;
}
