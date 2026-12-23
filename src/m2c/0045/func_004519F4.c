#include "common.h"
#include "m2c_macros.h"

s32 func_0010E310(s32 *, s32);
void func_0010E34C(u8 **, s32, void *);
void func_0015C098(void *, s32, s32, s32, s32, void *);
void func_0015C0B4(void *, const char *);
s32 func_0015C19C(void *, s32);
void *func_0015C1E8(void);
void func_0015DB9C(void **);
void func_0015DC24(void *);
void func_0015DC68(void *, void *);
void *entities_find_0020B130(const void *);
void func_0044F1C8(void *);
void func_0044F364(void *);
void func_0044F434(void *);
void func_0044F72C(void *);
extern s32 D_006A3788;
extern s32 D_006A37E8;
extern s32 D_006A3818;
extern s32 D_006A3878;
extern s32 D_006BA018;
extern s32 D_006BA170;
extern s32 D_006BA1B8;

void func_004519F4(void *self) {
    u8 sp[0xF0] __attribute__((aligned(16)));
    s128 *key;
    s128 second;
    s128 second2;
    s128 first;
    s128 first2;
    void *final;
    s32 *labels;

    key = self + 0x10;
    if (entities_find_0020B130(key) != NULL) {
        func_0015DB9C((void **)(sp + 0xE0));
        M2C_FIELD(sp, void **, 0) = &D_006A3878;
        M2C_FIELD(sp, void **, 4) = key;
        final = sp + 0xA0;
        func_0015DC68(sp + 0xE0, sp);
        func_0044F1C8(sp);
        first = M2C_FIELD(self, s128 *, 0x10);
        second = M2C_FIELD(self, s128 *, 0x20);
        M2C_FIELD(sp, void **, 0x14) = &D_006BA018;
        M2C_FIELD(sp, s128 *, 0x50) = first;
        M2C_FIELD(sp, s128 *, 0x60) = second;
        M2C_FIELD(sp, s128 *, 0x70) = first;
        M2C_FIELD(sp, s128 *, 0x80) = second;
        M2C_FIELD(sp, s128 *, 0x20) = first;
        M2C_FIELD(sp, s128 *, 0x30) = second;
        M2C_FIELD(sp, void **, 0x10) = &D_006A37E8;
        M2C_FIELD(sp, _Bool *, 0x40) = 0;
        M2C_FIELD(sp, s32 *, 0x44) = 0;
        func_0015DC68(sp + 0xE0, sp + 0x10);
        func_0044F434(sp + 0x10);
        M2C_FIELD(sp, void **, 0x94) = &D_006BA1B8;
        M2C_FIELD(sp, void **, 0x90) = &D_006A3818;
        func_0015DC68(sp + 0xE0, sp + 0x90);
        func_0044F364(sp + 0x90);
        first2 = M2C_FIELD(self, s128 *, 0x10);
        second2 = M2C_FIELD(self, s128 *, 0x20);
        M2C_FIELD(sp, void **, 0xA4) = &D_006BA170;
        M2C_FIELD(sp, s128 *, 0x70) = first2;
        M2C_FIELD(sp, s128 *, 0x80) = second2;
        M2C_FIELD(sp, _Bool *, 0xD0) = 1;
        M2C_FIELD(sp, s128 *, 0x50) = first2;
        M2C_FIELD(sp, s128 *, 0x60) = second2;
        M2C_FIELD(sp, s128 *, 0xB0) = first2;
        M2C_FIELD(sp, void **, 0xA0) = &D_006A3788;
        M2C_FIELD(sp, s128 *, 0xC0) = second2;
        M2C_FIELD(sp, s32 *, 0xD4) = 0;
        if (entities_find_0020B130(sp + 0xB0) != NULL) {
            M2C_FIELD(sp, s32 *, 0xD4) = M2C_FIELD(entities_find_0020B130(sp + 0xB0), s32 *, 0x58);
        }
        func_0015DC68(sp + 0xE0, final);
        func_0044F72C(final);
        labels = entities_find_0020B130(key) + 0x94;
        func_0010E34C((u8 **)(entities_find_0020B130(key) + 0x94), M2C_FIELD(self, s32 *, 0x34), sp + 0xE0);
        func_0015C098(func_0015C1E8(), 0xA, 0x14, 0xA0, 0x17C, sp + 0xE0);
        func_0015C0B4(func_0015C1E8(), (const char *)func_0010E310(labels, M2C_FIELD(self, s32 *, 0x34)));
        func_0015C19C(func_0015C1E8(), 3);
        func_0015DC24(sp + 0xE0);
    }
}
