#include "common.h"
#include "m2c_macros.h"

M2C_UNK _ZdlPv(void *);                             /* extern */
M2C_UNK func_002A7AF8(void *);                      /* extern */
M2C_UNK func_002B4490(void *);                      /* extern */
M2C_UNK func_002B5700(void *);                      /* extern */
M2C_UNK func_002B5AB0(void *);                      /* extern */
M2C_UNK func_0038C18C(void *);                      /* extern */
M2C_UNK func_0038C7A0(void *);                      /* extern */
M2C_UNK func_0038D4FC(void *);                      /* extern */
M2C_UNK func_0052E310();                            /* extern */
M2C_UNK func_0052F9DC(void *);                      /* extern */
extern M2C_UNK D_006AE568;
extern M2C_UNK D_006B0150;

void func_0052E198(void *arg0) {
    void *temp_fp;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s1;
    void *temp_s2;
    void *temp_s3;
    void *temp_s4;
    void *temp_s5;
    void *temp_s6;

    temp_s0 = arg0 + 0x470;
    temp_s1 = arg0 + 0x410;
    temp_s2 = arg0 + 0x3B0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0150;
    temp_s3 = arg0 + 0x350;
    temp_s4 = arg0 + 0x2F0;
    temp_s5 = arg0 + 0x290;
    temp_s6 = arg0 + 0x230;
    func_0052E310();
    temp_fp = arg0 + 0x110;
    func_0038C7A0(arg0 + 0x530);
    func_0038C18C(arg0 + 0x4D0);
    func_002B4490(temp_s0);
    func_0038D4FC(temp_s0);
    func_002B4490(temp_s1);
    func_0038D4FC(temp_s1);
    func_002B4490(temp_s2);
    func_0038D4FC(temp_s2);
    func_002B4490(temp_s3);
    func_0038D4FC(temp_s3);
    func_002B4490(temp_s4);
    func_0038D4FC(temp_s4);
    func_002B4490(temp_s5);
    func_0038D4FC(temp_s5);
    func_002B4490(temp_s6);
    func_0038D4FC(temp_s6);
    func_0052F9DC(arg0 + 0x188);
    temp_s0_2 = M2C_FIELD(arg0, void **, 0x174);
    if (temp_s0_2 != NULL) {
        func_002A7AF8(temp_s0_2);
        _ZdlPv(temp_s0_2);
    }
    M2C_FIELD(arg0, void **, 0x174) = NULL;
    func_002B5AB0(temp_fp);
    if (M2C_FIELD(arg0, u8 *, 0xF0) != 0) {
        M2C_FIELD(arg0, u8 *, 0xF0) = 0U;
    }
    func_002B5700(temp_fp);
    func_002B5700(arg0 + 0x80);
    func_002B5700(arg0 + 0x30);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AE568;
    _ZdlPv(arg0);
}
