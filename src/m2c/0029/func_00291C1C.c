#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00288530();                     /* extern */
M2C_UNK func_002A9E90();                  /* extern */
M2C_UNK func_002AC360();                  /* extern */
M2C_UNK func_002AD290();                  /* extern */
M2C_UNK func_002AEC38();                  /* extern */
M2C_UNK func_002AF428();                  /* extern */
M2C_UNK func_002B38A4();                  /* extern */
M2C_UNK func_002B692C();                  /* extern */
M2C_UNK func_002B81CC();         /* extern */
M2C_UNK func_0038ADB4();                  /* extern */
M2C_UNK func_0038B104();                  /* extern */
M2C_UNK func_0038C18C();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK **func_0041B800();       /* extern */
M2C_UNK func_00498A38();                     /* extern */
M2C_UNK func_004F05E8();                     /* extern */
M2C_UNK func_005254DC();                     /* extern */
M2C_UNK func_0052555C();                     /* extern */
M2C_UNK func_005255DC();                     /* extern */
M2C_UNK func_0052565C();                     /* extern */
M2C_UNK func_005256DC();                     /* extern */
M2C_UNK func_0052575C();                     /* extern */
M2C_UNK func_005257DC();                     /* extern */
M2C_UNK func_0052585C();                     /* extern */
extern M2C_UNK **D_00691FF0;
extern M2C_UNK **D_00691FF4;
extern M2C_UNK **D_00691FF8;
extern M2C_UNK **D_00691FFC;
extern M2C_UNK **D_00692000;
extern M2C_UNK **D_00692004;
extern M2C_UNK **D_00692008;
extern M2C_UNK **D_0069266C;
extern M2C_UNK **D_006A5B08;

void func_00291C1C(void) {
    M2C_UNK **temp_s0;
    M2C_UNK **temp_s0_2;
    M2C_UNK **temp_s0_3;
    M2C_UNK **temp_s0_4;
    M2C_UNK **temp_s0_5;
    M2C_UNK **temp_s0_6;
    M2C_UNK **temp_s0_7;
    M2C_UNK **temp_s0_8;
    M2C_UNK **temp_v0;

    func_002B81CC(D_00691FF0, 1);
    temp_s0 = D_00691FF0;
    if (temp_s0 != NULL) {
        func_002B692C(temp_s0);
        func_0041A3B0(temp_s0);
    }
    temp_s0_2 = D_00691FF4;
    if (temp_s0_2 != NULL) {
        func_002A9E90(temp_s0_2);
        func_0041A3B0(temp_s0_2);
    }
    temp_s0_3 = D_00691FF8;
    if (temp_s0_3 != NULL) {
        func_002AC360(temp_s0_3);
        func_0041A3B0(temp_s0_3);
    }
    temp_s0_4 = D_00691FFC;
    if (temp_s0_4 != NULL) {
        func_002AF428(temp_s0_4);
        func_0041A3B0(temp_s0_4);
    }
    temp_s0_5 = D_00692000;
    if (temp_s0_5 != NULL) {
        func_002AEC38(temp_s0_5);
        func_0041A3B0(temp_s0_5);
    }
    temp_s0_6 = D_00692004;
    if (temp_s0_6 != NULL) {
        func_002AD290(temp_s0_6);
        func_0041A3B0(temp_s0_6);
    }
    temp_s0_7 = D_00692008;
    if (temp_s0_7 != NULL) {
        func_0038C18C(temp_s0_7);
        func_0041A3B0(temp_s0_7);
    }
    func_005254DC(1);
    func_0052555C(1);
    func_0052565C(1);
    func_004F05E8(1);
    func_005256DC(1);
    func_005255DC(1);
    func_0052575C(1);
    func_005257DC(1);
    func_0052585C(1);
    temp_s0_8 = D_0069266C;
    if (temp_s0_8 != NULL) {
        func_002B38A4(temp_s0_8);
        func_0041A3B0(temp_s0_8);
        D_0069266C = NULL;
    }
    if (D_006A5B08 == NULL) {
        temp_v0 = func_0041B800(0x1000);
        func_0038ADB4(temp_v0);
        D_006A5B08 = temp_v0;
    }
    func_0038B104(D_006A5B08);
    func_00498A38(1);
    func_00288530(1);
    func_00288530(3);
    func_00288530(4);
    func_00288530(5);
    func_00288530(6);
    func_00288530(7);
}
