#include "common.h"
#include "m2c_macros.h"

s32 func_0026CC60();
M2C_UNK func_0026CD6C(f32);
M2C_UNK func_002C211C();
M2C_UNK func_002C2158();
s32 func_002C216C();
M2C_UNK func_002D2C3C();
M2C_UNK func_002D2D18();
s32 func_002D2D74();
M2C_UNK func_002D3DA4();
M2C_UNK func_002D3DD8();
s32 func_002D3DEC();
s32 func_002D7D68();
M2C_UNK func_002D7DFC();
M2C_UNK func_002D7E88();
M2C_UNK func_002D7EB4();
s32 func_002D7F04();
s32 func_002D7FE8();
M2C_UNK func_002D80CC();
M2C_UNK func_002D80EC();
M2C_UNK func_002D80FC();
M2C_UNK func_002D81B8();
s32 func_002D81E4();
M2C_UNK func_002D8294();
s32 func_002D8398();
M2C_UNK func_002D847C();
void func_002D8568(void *);
void func_002D871C(void *);
void func_002D8878(void *);
M2C_UNK func_002D98F8();
M2C_UNK func_002D9944();
M2C_UNK func_002EB3FC();
M2C_UNK func_002EB42C();
M2C_UNK func_0038D9CC();

void func_002D89D8(void *arg0) {
    s32 var_v0;
    u16 temp_t6;
    s32 var_t7;
    void *temp_s1;

    temp_t6 = M2C_FIELD(arg0, u16 *, 0x1CC);
    switch (temp_t6) {
    case 0:
        func_0038D9CC(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        var_v0 = func_002D7D68(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
block_3:
        if (var_v0 != 0) {
block_4:
block_5:
            var_t7 = M2C_FIELD(arg0, u16 *, 0x1CC);
increment:
            var_t7 += 1;
block_6:
            M2C_FIELD(arg0, u16 *, 0x1CC) = var_t7;
        }
        /* fallthrough */
    default:
        return;
    case 1:
        func_0038D9CC(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        func_002D7DFC(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
        if (func_002D7F04(M2C_FIELD(arg0, s32 *, 0x1BC), arg0 + 0x50) != 0) {
            M2C_FIELD(arg0, u16 *, 0x1CC) = (u16) (M2C_FIELD(arg0, u16 *, 0x1CC) + 1);
            if (M2C_FIELD(arg0, s32 *, 0x1D0) != 0) {
                M2C_FIELD(arg0, u16 *, 0x1CC) = 4U;
                func_002D81B8(M2C_FIELD(arg0, s32 *, 0x1C4), arg0 + 0x110);
                M2C_FIELD(arg0, s32 *, 0x1D4) = 0;
            }
        }
        break;
    case 2:
        func_002D8568(arg0);
        func_0038D9CC(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        func_002D7DFC(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
        func_002D80CC(M2C_FIELD(arg0, s32 *, 0x1BC), arg0 + 0x50);
        func_002D80FC(M2C_FIELD(arg0, s32 *, 0x1C0), arg0 + 0xC0, M2C_FIELD(arg0, s32 *, 0x1D4));
        return;
    case 3:
        temp_s1 = arg0 + 0x50;
        func_0038D9CC(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        func_002D7DFC(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
        if (func_002D7FE8(M2C_FIELD(arg0, s32 *, 0x1BC), temp_s1) != 0) {
            M2C_FIELD(arg0, u16 *, 0x1CC) = (u16) M2C_FIELD(arg0, u16 *, 0x1CE);
            func_002D7EB4(M2C_FIELD(arg0, s32 *, 0x1BC), temp_s1, 0);
            func_002D80EC(M2C_FIELD(arg0, s32 *, 0x1C0), arg0 + 0xC0, M2C_FIELD(arg0, s32 *, 0x1D4), 0);
            return;
        }
        break;
    case 4:
        func_0038D9CC(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        func_002D7DFC(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
        func_002D80CC(M2C_FIELD(arg0, s32 *, 0x1BC), arg0 + 0x50);
        var_v0 = func_002D81E4(M2C_FIELD(arg0, s32 *, 0x1C4), arg0 + 0x110);
        goto block_3;
    case 5:
        func_002D871C(arg0);
        func_0038D9CC(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        func_002D7DFC(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
        func_002D80CC(M2C_FIELD(arg0, s32 *, 0x1BC), arg0 + 0x50);
        func_002D8294(M2C_FIELD(arg0, s32 *, 0x1C4), arg0 + 0x110, M2C_FIELD(arg0, s32 *, 0x1D4));
        return;
    case 6:
        func_0038D9CC(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        func_002D7DFC(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
        if (func_0026CC60() == 0) {
            func_002D98F8();
            func_002D2C3C();
            var_t7 = M2C_FIELD(arg0, u16 *, 0x1CC);
            /* Retain this read before resetting the adjacent control field. */
            __asm__("" : : "r"(var_t7));
            M2C_FIELD(arg0, s32 *, 0x1D0) = 0;
            goto increment;
        }
        break;
    case 7:
        if (func_002D2D74() != 0) {
            M2C_FIELD(arg0, u16 *, 0x1CE) = 1U;
            func_002D7E88(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20, 0);
            M2C_FIELD(arg0, u16 *, 0x1CC) = (u16) (M2C_FIELD(arg0, u16 *, 0x1CC) + 1);
            func_0026CD6C(0.3f);
            func_002D2D18();
            func_002D9944();
            return;
        }
        break;
    case 9:
        func_0038D9CC(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        func_002D7DFC(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
        if (func_0026CC60() == 0) {
            func_002C211C();
            goto block_4;
        }
        break;
    case 10:
        if (func_002C216C() != 0) {
            M2C_FIELD(arg0, u16 *, 0x1CE) = 1U;
            M2C_FIELD(arg0, u16 *, 0x1CC) = (u16) (M2C_FIELD(arg0, u16 *, 0x1CC) + 1);
            func_002D7E88(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20, 0);
            func_0026CD6C(0.3f);
            func_002C2158();
            return;
        }
        break;
    case 12:
        func_0038D9CC(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        func_002D7DFC(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
        if (func_0026CC60() == 0) {
            func_002D3DA4();
            goto block_4;
        }
        break;
    case 13:
        if (func_002D3DEC() != 0) {
            M2C_FIELD(arg0, u16 *, 0x1CE) = 1U;
            M2C_FIELD(arg0, u16 *, 0x1CC) = (u16) (M2C_FIELD(arg0, u16 *, 0x1CC) + 1);
            func_002D7E88(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20, 0);
            func_0026CD6C(0.3f);
            func_002D3DD8();
            return;
        }
        break;
    case 8:
    case 11:
    case 14:
        func_0038D9CC(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        func_002D7DFC(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
        if (func_0026CC60() == 0) {
            var_t7 = M2C_FIELD(arg0, u16 *, 0x1CE);
            goto block_6;
        }
        break;
    case 15:
        func_0038D9CC(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        func_002D7DFC(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
        func_002D80CC(M2C_FIELD(arg0, s32 *, 0x1BC), arg0 + 0x50);
        var_v0 = func_002D8398(M2C_FIELD(arg0, s32 *, 0x1C8), arg0 + 0x150);
        goto block_3;
    case 16:
        func_002D8878(arg0);
        func_0038D9CC(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        func_002D7DFC(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
        func_002D80CC(M2C_FIELD(arg0, s32 *, 0x1BC), arg0 + 0x50);
        func_002D847C(M2C_FIELD(arg0, s32 *, 0x1C8), arg0 + 0x150, M2C_FIELD(arg0, s32 *, 0x1D4));
        return;
    case 17:
        func_0038D9CC(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        func_002D7DFC(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
        if (func_0026CC60() == 0) {
            func_002EB3FC();
            var_t7 = -1;
            goto block_6;
        }
        break;
    case 18:
        func_0038D9CC(M2C_FIELD(arg0, s32 *, 0x1B8), 8);
        func_002D7DFC(M2C_FIELD(arg0, s32 *, 0x1B4), arg0 + 0x20);
        if (func_0026CC60() == 0) {
            func_002EB42C();
            var_t7 = -1;
            goto block_6;
        }
        break;
    }
}
