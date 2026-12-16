#include "common.h"
#include "m2c_macros.h"
s32 func_0025D878(void *, s32, u8);
s32 func_0029C104();
void func_002B4490();
M2C_UNK func_002B4558();
M2C_UNK func_002B461C();
s32 func_00319968();
typedef struct { s128 a, b; } Name;
s32 func_00362178(const Name *);
void *func_0038AA78(void *, s32);
void func_005330CC();
void func_00533878();
void func_0053395C();
M2C_UNK func_005339F0();
void func_00533D78();
M2C_UNK func_00534188();
M2C_UNK func_005349B0();
M2C_UNK func_00534F68();
void func_005351F8(void *);
extern u8 D_00649910[];
extern f32 D_00635488;
extern M2C_UNK D_00699D38;
extern Name D_006F2800;
extern Name D_006F2820;
extern Name D_006F2840;
extern Name D_006F2860;
extern Name D_006F2880;
extern Name D_006F28A0;
extern M2C_UNK D_006F28C0;

/* matching device: clamp the timer with a single EE max.s. */
static inline f32 clamp(f32 x)
{
    __asm__("max.s %0,%1,%0" : "+f"(x) : "f"(0.0f));
    return x;
}

static inline u8 InUse(void *entry)
{
    u8 result = (M2C_FIELD(entry, s32 *, 0x6C) >= 0 || M2C_FIELD(entry, s32 *, 0x84) >= 0);
    return result;
}

static inline u8 Active(void *obj)
{
    s32 index = M2C_FIELD(obj, s32 *, 0x18C);
    s32 busy = 0;
    u8 result;
    if (index >= 0) {
        busy = (func_0025D878(obj + 0x78, index, 0) ^ 1) & 0xff;
    }
    result = (busy || InUse(M2C_FIELD(obj, void **, 0x68)));
    return result;
}

static inline u8 Blocked(void *self)
{
    u8 result = (M2C_FIELD(self, u8 *, 0x4B8) || Active(M2C_FIELD(self, void **, 0x2E0)));
    return result;
}

void func_00532A9C(void *self)
{
    Name name;
    void *part70;
    void *pad;

    if (M2C_FIELD(self, u8 *, 5)) {
        func_005351F8(self);
        if (M2C_FIELD(self, f32 *, 0x14) != 0.0f) {
            M2C_FIELD(self, f32 *, 0x14) = clamp(M2C_FIELD(self, f32 *, 0x14) - D_00635488);
        }
        pad = &D_00699D38;
        switch (M2C_FIELD(self, u32 *, 0x18)) {
        case 0:
            if (func_0038AA78(pad, 0) == (void *)5) {
                name = D_006F2800;
                func_00362178(&name);
                M2C_FIELD(self, s32 *, 0x4BC) = 0x80505050;
                func_005349B0(self + 0x140);
                s32 one = 1;
                M2C_FIELD(self, s8 *, 0x2DC) = one;
                M2C_FIELD(self, u32 *, 0x18) = one;
            }
            func_00534F68(self + 0x2E0);
            if (func_0038AA78(pad, 0) == (void *)6) {
                if (!Blocked(self)) {
                    part70 = self + 0x70;
                    name = D_006F2820;
                    func_00362178(&name);
                    func_00533D78(self + 0x140);
                    if (M2C_FIELD(self, u8 *, 0x10C) != 0) {
                        func_0053395C(part70);
                        func_002B4490(part70);
                        func_00319968(self + 0xD4);
                        func_00319968(self + 0xEC);
                        M2C_FIELD(self, u8 *, 0x10C) = 0U;
                    }
                    func_005330CC(self + 0x20);
                    M2C_FIELD(self, u32 *, 0x18) = 4U;
                }
            }
            break;
        case 1:
            if (func_0038AA78(pad, 0) == (void *)5) {
                void **rows = M2C_FIELD(self, void ***, 0x1B0);
                int can = 0;
                if (rows) {
                    int enabled = 0;
                    if (M2C_FIELD(self, u8 *, 0x2DD) ||
                        D_00649910[M2C_FIELD(*rows + M2C_FIELD(self, s32 *, 0x284) * 8, s32 *, 0) + 0xCC]) {
                        enabled = 1;
                    }
                    can = enabled;
                }
                if (!(can & 0xFF)) {
                    s32 offset = M2C_FIELD(self, s32 *, 0x394) * 0x50;
                    if (!(func_0029C104(M2C_FIELD(self + offset, s32 *, 0x2FC)) & 0xFF)) {
                        name = D_006F2840;
                        func_00362178(&name);
                        break;
                    }
                }
                name = D_006F2860;
                func_00362178(&name);
                M2C_FIELD(self, s8 *, 0x4C0) = 1;
                func_002B4558(self + 0x398, &D_006F28C0);
                M2C_FIELD(self, s8 *, 0x2DE) = 1;
                M2C_FIELD(self, u32 *, 0x18) = 2U;
                M2C_FIELD(self, s8 *, 0x120) = 1;
                M2C_FIELD(self, s8 *, 0x2DC) = 0;
            }
            if (func_0038AA78(pad, 0) == (void *)6) {
                name = D_006F2880;
                func_00362178(&name);
                M2C_FIELD(self, s8 *, 0x2DC) = 0;
                M2C_FIELD(self, s32 *, 0x4BC) = 0x80808080;
                func_005339F0(self + 0x70);
                M2C_FIELD(self, u32 *, 0x18) = 0U;
            }
            func_00534F68(self + 0x2E0);
            func_00534188(self + 0x140);
            break;
        case 2:
            func_0038AA78(pad, 0);
            if (func_0038AA78(pad, 0) == (void *)6) {
                if (M2C_FIELD(self, u8 *, 0x121) == 0) {
                    name = D_006F28A0;
                    func_00362178(&name);
                    M2C_FIELD(self, s8 *, 0x4C0) = 0;
                    func_002B461C(self + 0x398, &D_006F28C0);
                    func_005349B0(self + 0x140);
                    M2C_FIELD(self, s8 *, 0x2DE) = 0;
                    s32 one = 1;
                    M2C_FIELD(self, s8 *, 0x2DC) = one;
                    M2C_FIELD(self, u32 *, 0x18) = one;
                    M2C_FIELD(self, s8 *, 0x120) = 0;
                }
            }
            func_00534F68(self + 0x2E0);
            func_00534188(self + 0x140);
            func_00533878(self + 0x70);
            break;
        case 3:
            break;
        case 4:
            M2C_FIELD(self, u8 *, 5) = 0U;
            break;
        }
    }
}
