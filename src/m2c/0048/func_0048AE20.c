#include "common.h"
#include "m2c_macros.h"

typedef struct Obj Obj;
void func_001043E8(Obj *, s32, u8);
void func_00104470(Obj *, s32);
void **func_00107118(s32, void *, void *, void *, s32, s32);
void func_0010A73C(char *, int);
void func_0010A744(char *, int);
void func_0010CD14(void **);
void func_0010CD64(void *, f32);
void func_0010EFE0(u8 *, const char *);
extern const char D_006C1F28[];

#define OBJECT(p) M2C_FIELD(p, u8 **, 0xE0)
#define PARTNER(p) M2C_FIELD(p, u8 **, 0x1AC)

void func_0048AE20(u8 *self)
{
    char *settings;
    void **item;
    s32 mode = -1;
    s32 on;

    if (!self[0x78] && !(M2C_FIELD(self, f32 *, 0x6C) > 0.0f)) {
        mode = M2C_FIELD(self, s32 *, 0x60);
    }
    on = 1;
    switch (mode) {
    case 0:
        settings = (char *)self + 0x23F0;
        func_0010EFE0(OBJECT(self), D_006C1F28);
        func_0010EFE0(OBJECT(PARTNER(self)), D_006C1F28);
        item = func_00107118(0, self + 0x10C0, self + 0x1140, self + 0x1240, 0, 0);
        M2C_FIELD(item, s8 *, 0x7B) = on;
        func_0010CD14(item);
        func_0010CD14((void **)(self + 0x2140));
        func_00104470((Obj *)self, 1);
        M2C_FIELD(self, f32 *, 0x6C) = 0.2f;
        M2C_FIELD(self, f32 *, 0x7C) = 0.5f;
        func_0010A744(settings, 0);
        func_0010A73C(settings, 0);
        return;

    case 2:
        M2C_FIELD(OBJECT(self), f32 *, 0x114) = 0.01f;
        M2C_FIELD(OBJECT(PARTNER(self)), f32 *, 0x114) = 0.01f;
        func_001043E8((Obj *)self, 2, 1);
        self[0x7B] = on;
        return;

    case 1:
        func_0010CD64(self + 0x2340, 0.35f);
        func_0010CD64(self + 0x700, 0.34f);
        func_0010CD64(self + 0x1AC0, 1.0f);
        func_00104470((Obj *)self, 1);
        __asm__ volatile("" : : "r"(on)); /* matching device: retain the shared flag across calls. */
        self[0x78] = on;
        M2C_FIELD(self, const char **, 0x74) = D_006C1F28;
        break;
    }
}
