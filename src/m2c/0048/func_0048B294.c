#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00104470(void *, M2C_UNK);             /* extern */
M2C_UNK func_0010CD14(void *);                      /* extern */
M2C_UNK func_0010EFE0(void *, M2C_UNK *);           /* extern */
M2C_UNK func_0048BC78(void *);                      /* extern */
extern M2C_UNK D_006C1E18;

void func_0048B294(void *arg0) {
    s32 var_s0;

    var_s0 = -1;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        var_s0 = M2C_FIELD(arg0, s32 *, 0x60);
    }
    switch (var_s0) {                               /* irregular */
    case 0:
        func_0010EFE0(M2C_FIELD(arg0, void **, 0xE0), &D_006C1E18);
        func_0010EFE0(M2C_FIELD(M2C_FIELD(arg0, void **, 0x1AC), void **, 0xE0), &D_006C1E18);
        func_0010CD14(arg0 + 0x1140);
        func_0010CD14(arg0 + 0x2140);
        func_00104470(arg0, 1);
        M2C_FIELD(arg0, f32 *, 0x6C) = 0.2f;
        return;
    case 2:
        M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), f32 *, 0x114) = 0.01f;
        M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x1AC), void **, 0xE0), f32 *, 0x114) = 0.01f;
        func_0048BC78(arg0);
        return;
    case 1:
        func_00104470(arg0, 1);
        M2C_FIELD(arg0, u8 *, 0x78) = (u8) var_s0;
        M2C_FIELD(arg0, M2C_UNK **, 0x74) = &D_006C1E18;
        break;
    }
}
