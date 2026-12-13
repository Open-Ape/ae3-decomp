#include "common.h"
#include "m2c_macros.h"

s32 _Znwj(M2C_UNK);                                 /* extern */
M2C_UNK func_001043E8();    /* extern */
M2C_UNK func_00104470();             /* extern */
M2C_UNK func_0010CD14();                      /* extern */
M2C_UNK func_0010EFE0();              /* extern */
M2C_UNK func_0020C0F8(f32, f32, f32, f32);      /* extern */
M2C_UNK func_0047E1C0();                         /* extern */
extern M2C_UNK D_006BFC50;





void func_0047BD04(void *arg0) {
    u32 var_t6;

    var_t6 = -1U;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        var_t6 = M2C_FIELD(arg0, u32 *, 0x60);
    }
    switch (var_t6) {
    case 0:
        M2C_FIELD(arg0, s32 *, 0x2F0) = 0;
        func_0010CD14(arg0 + 0xD20);
        func_0010EFE0(M2C_FIELD(arg0, s32 *, 0xE0), &D_006BFC50);
        func_00104470(arg0, 1);
        M2C_FIELD(arg0, f32 *, 0x6C) = (f32) (1.5f);
        func_0010CD14(arg0 + 0x1CA0);
        return;
    case 1:
        func_00104470(arg0, 1);
        func_0010CD14(arg0 + 0x1820);
        func_0047E1C0(_Znwj(0x250));
        M2C_FIELD(arg0, s8 *, 0x7B) = 0;
        M2C_FIELD(arg0, f32 *, 0x6C) = (f32) (0.200000003f);
        /* fallthrough */
    default:
        return;
    case 2:
        func_0020C0F8(8.0f, 8.0f, 0.5f, 0.0f);
        func_00104470(arg0, 1);
        M2C_FIELD(arg0, u8 *, 0x78) = 1U;
        M2C_FIELD(arg0, M2C_UNK **, 0x74) = &D_006BFC50;
        break;
    case 3:
        M2C_FIELD(arg0, s8 *, 0x7B) = 1;
        func_001043E8(arg0, 0xB, 1);
        return;
    case 4:
        /* Duplicate return node #11. Try simplifying control flow for better match */
        func_001043E8(arg0, 0xB, 1);
        return;
    }
}
