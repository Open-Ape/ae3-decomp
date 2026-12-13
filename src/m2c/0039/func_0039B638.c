#include "common.h"
#include "m2c_macros.h"

void func_002B1924(void *, f32, f32);
void func_002B19B8(void *, f32);
void func_002B19C8(void *);
void *func_005256DC(s32);
M2C_UNK func_002B1900(void *);                      /* extern */
M2C_UNK func_0039B26C(void **);                     /* extern */

void func_0039B638(void **arg0) {
    void *temp_a0;
    void *temp_t7;
    void *temp_v0;

    temp_v0 = func_005256DC(0);
    temp_a0 = temp_v0;
    if (M2C_FIELD(*arg0, u8 *, 0x990) != 0) {
        func_002B19C8(temp_a0);
    }
    func_002B1924(temp_v0, 0.0f, -0.2f);
    func_0039B26C(arg0);
    func_002B19B8(temp_v0, M2C_FIELD(*arg0, f32 *, 0x988) * 0.5f);
    temp_t7 = *arg0;
    if ((M2C_FIELD(temp_t7, f32 *, 0x60) / M2C_FIELD(temp_t7, f32 *, 0x64)) < 0.3f) {
        func_002B1900(temp_v0);
    }
}
