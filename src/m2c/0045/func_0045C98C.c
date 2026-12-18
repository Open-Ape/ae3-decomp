#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

void _ZdlPv(void *);
void *_Znwj(u32);
void func_001072A4(void *, const char *);
void func_0010CD14(void **);
void func_0010CD64(void *, f32);
void func_0010EFE0(u8 *, const char *);
s32 func_0010F760(u8 *);
s32 strcmp(const char *, const char *);
extern char D_006BB688[], D_006BB690[], D_006BB6D0[], D_006BB710[], D_006BB780[];
extern const f32 D_006BC180[15];
extern char D_006BC1C0[], D_006BC1D0[], D_006BC1E0[], D_006BC1F0[];
extern s128 D_0072DD90;
extern f32 D_0072DDA0;
extern s32 D_0072DDA4;

/* The previous and current times bracket the entries processed by this update. */
void func_0045C98C(void *self)
{
    f32 times[15];
    f32 now;
    u32 i;
    /* matching device: keep the early allocations separate from the later items that share a live zero. */
    register void *item asm("s1");
    void *early;

    now = M2C_FIELD(M2C_FIELD(M2C_FIELD(self, void **, 0x134), void **, 0x124), f32 *, 0x24);
    __builtin_memcpy(times, D_006BC180, sizeof(times));
    for (i = 0; i < 15; i++) {
        if (M2C_FIELD(self, f32 *, 0x238) <= times[i] && times[i] < now) {
            switch (i) {
            case 0:
                D_0072DD90 = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f);
                D_0072DDA0 = 0.5f;
                D_0072DDA4 = 0;
                break;
            case 3:
                func_0010EFE0(M2C_FIELD(self, u8 **, 0xE0), D_006BB690);
                if (strcmp((const char *)func_0010F760(M2C_FIELD(self, u8 **, 0x124)), D_006BB688) != 0) {
                    M2C_FIELD(M2C_FIELD(self, u8 **, 0x124), s32 *, 0x114) = 0;
                    func_0010EFE0(M2C_FIELD(self, u8 **, 0x124), D_006BB688);
                }
                break;
            case 5:
                func_0010CD64(self + 0x1770, 0.0f);
                func_0010CD64(self + 0x17F0, 2.0f);
                _ZdlPv(M2C_FIELD(self, void **, 0x150));
                early = _Znwj(0x30);
                func_001072A4(early, D_006BC1C0);
                M2C_FIELD(self, void **, 0x150) = early;
                M2C_FIELD(self, f32 *, 0x154) = now;
                break;
            case 7:
                func_0010EFE0(M2C_FIELD(self, u8 **, 0xE0), D_006BB6D0);
                func_0010CD14(self + 0xFF0);
                func_0010CD64(self + 0x1870, 0.0f);
                func_0010CD64(self + 0x18F0, 3.0f);
                func_0010CD64(self + 0x1970, 5.0f);
                func_0010CD64(self + 0x19F0, 7.0f);
                func_0010CD64(self + 0x1A70, 13.0f);
                _ZdlPv(M2C_FIELD(self, void **, 0x150));
                early = _Znwj(0x30);
                func_001072A4(early, D_006BC1D0);
                M2C_FIELD(self, void **, 0x150) = early;
                M2C_FIELD(self, f32 *, 0x154) = now;
                break;
            case 9:
                func_0010EFE0(M2C_FIELD(self, u8 **, 0xE0), D_006BB710);
                func_0010CD14(self + 0x1070);
                func_0010CD64(self + 0x1AF0, 0.0f);
                _ZdlPv(M2C_FIELD(self, void **, 0x150));
                item = _Znwj(0x30);
                func_001072A4(item, D_006BC1E0);
                M2C_FIELD(self, void **, 0x150) = item;
                M2C_FIELD(self, f32 *, 0x154) = now;
                D_0072DD90 = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f);
                func_0010CD14(self + 0x10F0);
                break;
            case 10:
                func_0010EFE0(M2C_FIELD(self, u8 **, 0xE0), D_006BB688);
                M2C_FIELD(M2C_FIELD(self, u8 **, 0x124), s32 *, 0x114) = 0;
                func_0010EFE0(M2C_FIELD(self, u8 **, 0x124), D_006BB780);
                break;
            case 11:
                func_0010CD14(self + 0x1B70);
                break;
            case 12:
                D_0072DDA4 = 1;
                break;
            case 13:
                func_0010CD64(self + 0x1C70, 0.0f);
                func_0010CD64(self + 0x1CF0, 3.0f);
                func_0010CD64(self + 0x1D70, 13.0f);
                func_0010CD64(self + 0x1DF0, 15.0f);
                _ZdlPv(M2C_FIELD(self, void **, 0x150));
                item = _Znwj(0x30);
                func_001072A4(item, D_006BC1F0);
                M2C_FIELD(self, void **, 0x150) = item;
                M2C_FIELD(self, f32 *, 0x154) = now;
                D_0072DD90 = m2c_ee_vec4_bits(0.0f, 0.0f, 120.0f, 0.0f);
                D_0072DDA0 = 0.0f;
                break;
            }
        }
    }
    M2C_FIELD(self, f32 *, 0x238) = now;
}
