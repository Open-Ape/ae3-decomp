#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

typedef struct { s128 a, b; } Name;

void func_001E4594();
void func_001E45A0();
void func_001E45C4();
void func_001E48FC();
s32 func_001E497C();
u8 func_001E7470();
#ifdef VERSION_SCPS_15096
void func_001E7614(s32, s128);
#else
void func_001E7614(s32, s128, u8);
#endif
s32 func_001E8BE8();
void func_001F0268();
s32 func_0026CC60();
void func_0026CCF0(f32);
void func_0026CD6C(f32);
void func_0027275C();
void func_0027651C();
M2C_UNK func_002767F4();
s32 func_00276B68(void *, void *, s32, s32, f32);
f32 func_002773D4();
void func_002CCAC0();
s32 func_002CCD6C();
s32 func_002CCE34();
M2C_UNK func_002CCF04();
void func_002CD0BC();
void func_002CD0D4();
s32 func_002CD0DC();
s32 func_002CD13C();
void func_002CD19C();
void func_002CD1B4();
s32 func_002CD1C0();
s32 func_002CD25C();
void func_002CD2F8();
void func_002CD310();
s32 func_002CD388();
s32 func_002CD4E4();
void func_002CD640();
M2C_UNK func_002CD658();
void func_002CD830();
void func_002CD888();
void func_002CD92C();
void func_0035AB88(void *, const void *);
s32 func_00362178(const Name *);
M2C_UNK func_003622A8();
s32 func_003704E8(s32);
s32 func_0037052C(s32);
void *func_0038AA78(void *, s32);
void func_0038D9CC();

extern f32 D_00635488;
extern s128 D_00699D38;
extern Name D_006FBF60;
extern Name D_006FBF80;
extern Name D_006FBFA0;
extern Name D_006FBFC0;
extern Name D_006FBFE0;
extern M2C_UNK D_006FC000;
extern M2C_UNK D_006FC010;
extern M2C_UNK D_006FC020;
extern M2C_UNK D_006FC038;
extern M2C_UNK D_006FC048;

void func_002CD984(void *arg)
{
    Name names[2];
    Name *first;
    f32 remaining;
    f32 timer;
    void *panel;
    void *name;
    void *pad;
    s32 frame;
    s32 handle;
    u16 initial;
    u16 step;
    s32 count, obj;
    s128 v, hi, lo;
    void *key1;
    void *key2;
    void *self;

    initial = M2C_FIELD(arg, u16 *, 0x29C);
    self = arg;
    if ((s16) initial >= 0) {
        pad = &D_00699D38;
        if ((u32) (initial - 6) >= 2U) {
            if (func_0038AA78(pad, 0) == (void *)9) {
                func_0026CCF0(0.3f);
                M2C_FIELD(self, u16 *, 0x29C) = 6U;
                if (func_0037052C(M2C_FIELD(self, s32 *, 0x2C8)) & 0xFF) {
                    func_003622A8(M2C_FIELD(self, s32 *, 0x2C8), 1);
                }
                if (func_0037052C(M2C_FIELD(self, s32 *, 0x60)) & 0xFF) {
                    func_001F0268(func_003704E8(M2C_FIELD(self, s32 *, 0x60)));
                }
                func_0035AB88(&names[0], &D_006FC000);
                func_00362178(&names[0]);
            }
        }
        step = M2C_FIELD(self, u16 *, 0x29C);
        switch (step) {
        case 0:
            func_0026CD6C(0.3f);
            func_0038D9CC(M2C_FIELD(self, s32 *, 0x268), 8);
            func_0038D9CC(M2C_FIELD(self, s32 *, 0x26C), 8);
            first = &names[0];
            *first = D_006FBF60;
            panel = M2C_FIELD(self, s128 **, 0x298);
            if (func_00276B68(panel, first, 0, 0, 0.0f) != 0) {
                func_002767F4(panel);
            }
            func_002773D4(panel, 0, 0);
            if (!(M2C_FIELD(self, s32 *, 0x2A4) & 4)) {
                func_0027651C(M2C_FIELD(self, s128 **, 0x298), 1);
            }
            func_002CD310(M2C_FIELD(self, s32 *, 0x270), self + 0x84);
            func_002CD1B4(M2C_FIELD(self, s32 *, 0x274), self + 0x174);
            func_002CD0D4(M2C_FIELD(self, s32 *, 0x278), self + 0x194);
            M2C_FIELD(self, s16 *, 0x2B2) = 0x34;
            M2C_FIELD(self, s16 *, 0x2B0) = 0x34;
            M2C_FIELD(self, u16 *, 0x29C) += 1;
            break;
        case 1:
            func_0038D9CC(M2C_FIELD(self, s32 *, 0x268), 8);
            func_0038D9CC(M2C_FIELD(self, s32 *, 0x26C), 8);
            if (func_0026CC60() == 0) {
                if (M2C_FIELD(self, s32 *, 0x2A4) & 2) {
                    M2C_FIELD(self, u16 *, 0x29C) += 1;
                    M2C_FIELD(self, f32 *, 0x2C0) = 7.0f;
                } else {
                    M2C_FIELD(self, s32 *, 0x2B4) = 0;
                    M2C_FIELD(self, u16 *, 0x29C) = 3;
                }
            }
            break;
        case 2:
            func_0038D9CC(M2C_FIELD(self, s32 *, 0x268), 8);
            func_0038D9CC(M2C_FIELD(self, s32 *, 0x26C), 8);
            timer = M2C_FIELD(self, f32 *, 0x2BC) - D_00635488;
            remaining = M2C_FIELD(self, f32 *, 0x2C0) - D_00635488;
            M2C_FIELD(self, f32 *, 0x2BC) = timer;
            M2C_FIELD(self, f32 *, 0x2C0) = remaining;
            if (timer < 0.0f) {
                func_0035AB88(&names[1], &D_006FC010);
                M2C_FIELD(self, s32 *, 0x2C8) = func_00362178(&names[1]);
                M2C_FIELD(self, f32 *, 0x2BC) = 4.0f;
            }
            frame = M2C_FIELD(self, s32 *, 0x2A0) + 1;
            M2C_FIELD(self, s32 *, 0x2A0) = frame;
            if (frame & 8) {
                func_002CD0BC(M2C_FIELD(self, s32 *, 0x264), self + 0x64, 0);
            }
            if (M2C_FIELD(self, f32 *, 0x2C0) < 0.0f ||
                func_0038AA78(pad, 0) == (void *)5 ||
                func_0038AA78(pad, 0) == (void *)6) {
                M2C_FIELD(self, s32 *, 0x2B4) = 0;
                M2C_FIELD(self, u16 *, 0x29C) += 1;
                if (M2C_FIELD(self, s32 *, 0x2A4) & 4) {
                    M2C_FIELD(self, u16 *, 0x29C) = 8U;
                }
                if (func_0037052C(M2C_FIELD(self, s32 *, 0x2C8)) & 0xFF) {
                    func_003622A8(M2C_FIELD(self, s32 *, 0x2C8), 1);
                }
                func_0035AB88(&names[1], &D_006FC020);
                func_00362178(&names[1]);
            }
            break;
        case 3:
            func_0038D9CC(M2C_FIELD(self, s32 *, 0x268), 8);
            func_0038D9CC(M2C_FIELD(self, s32 *, 0x26C), 8);
            func_002CD1C0(M2C_FIELD(self, s32 *, 0x274), self + 0x174);
            func_002CD0DC(M2C_FIELD(self, s32 *, 0x278), self + 0x194);
            count = func_002CCD6C(self);
            count += func_002CD388(M2C_FIELD(self, s32 *, 0x270), self + 0x84);
            if (count == 2) {
                name = &names[1];
                key2 = self + 0x40;
                M2C_FIELD(self, u16 *, 0x29C) += 1;
                key1 = self + 0x20;
                __builtin_memcpy(&names[1], &D_006FBF80, sizeof(Name));
create_item:
                M2C_FIELD(self, s32 *, 0x2B4) = 0;
                handle = func_001E8BE8(key1, key2, name);
                M2C_FIELD(self, s32 *, 0x60) = handle;
                if (func_0037052C(handle) & 0xFF) {
                    obj = func_003704E8(M2C_FIELD(self, s32 *, 0x60));
                    func_0035AB88(name, &D_006FC048);
                    func_001E48FC(obj, name);
                    func_001E45A0(func_003704E8(M2C_FIELD(self, s32 *, 0x60)), 0);
                    /* matching device: reuse t7 for the packed 280.0f and 1.0f lanes. */
                    register s32 x asm("t7") = 0x438C0000;
                    s32 y = 0x42800000;
                    lo = m2c_ee_ppacw_bits(x, y);
                    /* matching device: reload t7 after packing the lower pair. */
                    register s32 one asm("t7") = 0x3F800000;
                    hi = m2c_ee_ppacw_bits(one, one);
                    v = m2c_ee_ppacw(hi, lo);
#ifdef VERSION_SCPS_15096
                    func_001E7614(func_003704E8(M2C_FIELD(self, s32 *, 0x60)), v);
#else
                    func_001E7614(func_003704E8(M2C_FIELD(self, s32 *, 0x60)), v, 0);
#endif
                    func_001E45C4(func_003704E8(M2C_FIELD(self, s32 *, 0x60)));
                    func_001E7470(func_003704E8(M2C_FIELD(self, s32 *, 0x60)));
                    func_001E4594(func_003704E8(M2C_FIELD(self, s32 *, 0x60)), 0);
                }
                func_0035AB88(name, &D_006FC038);
                func_00362178(name);
            }
            break;
        case 4:
            func_002CD658(self);
            if (M2C_FIELD(self, s32 *, 0x2A4) & 4) {
                func_002CD888(self);
                func_002CD92C(self);
            } else {
                func_002CD830(self);
            }
            func_002CD640(M2C_FIELD(self, s32 *, 0x270), self + 0x84);
            func_002CD2F8(M2C_FIELD(self, s32 *, 0x274), self + 0x174);
            func_002CD19C(M2C_FIELD(self, s32 *, 0x278), self + 0x194);
            func_0038D9CC(M2C_FIELD(self, s32 *, 0x268), 8);
            func_0038D9CC(M2C_FIELD(self, s32 *, 0x26C), 8);
            func_002CCF04(self);
            if (func_001E497C(func_003704E8(M2C_FIELD(self, s32 *, 0x60))) != 0) {
                M2C_FIELD(self, s32 *, 0x2B4) = 0;
                M2C_FIELD(self, u16 *, 0x29C) += 1;
                func_001F0268(func_003704E8(M2C_FIELD(self, s32 *, 0x60)));
                if (M2C_FIELD(self, s32 *, 0x2A4) & 4) {
                    M2C_FIELD(self, u16 *, 0x29C) = 9U;
                }
                func_0035AB88(&names[1], &D_006FC000);
                func_00362178(&names[1]);
            }
            break;
        case 5:
            func_0038D9CC(M2C_FIELD(self, s32 *, 0x268), 8);
            func_0038D9CC(M2C_FIELD(self, s32 *, 0x26C), 8);
            func_002CD25C(M2C_FIELD(self, s32 *, 0x274), self + 0x174);
            func_002CD13C(M2C_FIELD(self, s32 *, 0x278), self + 0x194);
            count = func_002CCE34(self);
            count += func_002CD4E4(M2C_FIELD(self, s32 *, 0x270), self + 0x84);
            if (count == 2) {
                func_0026CCF0(0.3f);
                panel = M2C_FIELD(self, s128 **, 0x298);
                __builtin_memcpy(&names[1], &D_006FBFA0, sizeof(Name));
                if (func_00276B68(panel, &names[1], 0, 0, 0.0f) != 0) {
                    func_002767F4(panel);
                }
                func_002773D4(panel, 0, 0);
                M2C_FIELD(self, u16 *, 0x29C) += 1;
            }
            break;
        case 6:
            func_0038D9CC(M2C_FIELD(self, s32 *, 0x268), 8);
            func_0038D9CC(M2C_FIELD(self, s32 *, 0x26C), 8);
            if (func_0026CC60() == 0) {
                M2C_FIELD(self, s32 *, 0x2A4) = (s32) (M2C_FIELD(self, s32 *, 0x2A4) | 1);
                M2C_FIELD(self, u16 *, 0x29C) += 1;
            }
            break;
        case 8:
            func_0038D9CC(M2C_FIELD(self, s32 *, 0x268), 8);
            func_0038D9CC(M2C_FIELD(self, s32 *, 0x26C), 8);
            func_002CD1C0(M2C_FIELD(self, s32 *, 0x274), self + 0x174);
            func_002CD0DC(M2C_FIELD(self, s32 *, 0x278), self + 0x194);
            if (func_002CD388(M2C_FIELD(self, s32 *, 0x270), self + 0x84) == 1) {
                name = &names[1];
                key2 = self + 0x40;
                key1 = self + 0x20;
                M2C_FIELD(self, u16 *, 0x29C) = 4U;
                __builtin_memcpy(&names[1], &D_006FBFC0, sizeof(Name));
                goto create_item;
            }
            break;
        case 9:
            func_0038D9CC(M2C_FIELD(self, s32 *, 0x268), 8);
            func_0038D9CC(M2C_FIELD(self, s32 *, 0x26C), 8);
            func_002CD25C(M2C_FIELD(self, s32 *, 0x274), self + 0x174);
            func_002CD13C(M2C_FIELD(self, s32 *, 0x278), self + 0x194);
            if (func_002CD4E4(M2C_FIELD(self, s32 *, 0x270), self + 0x84) == 1) {
                func_0026CCF0(0.3f);
                panel = M2C_FIELD(self, s128 **, 0x298);
                __builtin_memcpy(&names[1], &D_006FBFE0, sizeof(Name));
                if (func_00276B68(panel, &names[1], 0, 0, 0.0f) != 0) {
                    func_002767F4(panel);
                }
                func_002773D4(panel, 0, 0);
                M2C_FIELD(self, u16 *, 0x29C) = 6;
            }
            break;
        }
        func_002CCAC0(M2C_FIELD(self, s128 **, 0x298));
        func_0027275C(0x80);
    }
}
