#include "common.h"
#include "m2c_macros.h"

void func_002A7AF8(void *);
void func_002A7B3C(void *);
void func_002A7B54(void *);
unsigned char func_002A7B6C(void *);
int func_002A7B78(void *);
void func_0035AB88(void *, void *);
s32 func_00362178(void *);
void func_0036825C(u32);
M2C_UNK _ZdlPv(void *);                             /* extern */
M2C_UNK func_002083E8(void *, M2C_UNK);             /* extern */
M2C_UNK func_002085B4(void *);                      /* extern */
typedef struct { u32 field0; void *name; u32 pad[2]; } NameRecord;
extern NameRecord D_00692288[];
extern void *D_00692390[];
extern M2C_UNK D_006F0DB8;

void func_002978F0(void *arg0) {
    u8 sp[32];
    s32 temp_t6;
    s32 temp_v0;
    void *temp_a0;
    void *temp_s0;

    temp_a0 = M2C_FIELD(arg0, void **, 0x140);
    if (temp_a0 != NULL) {
        func_002A7B3C(temp_a0);
        if (func_002A7B6C(M2C_FIELD(arg0, void **, 0x140)) != 0) {
            M2C_FIELD(arg0, s8 *, 0x10) = 1;
            temp_v0 = func_002A7B78(M2C_FIELD(arg0, void **, 0x140));
            M2C_FIELD(arg0, s32 *, 0x13C) = temp_v0;
            if (temp_v0 == 0) {
                temp_t6 = M2C_FIELD(arg0, s32 *, 0x134);
                switch (temp_t6) {                  /* irregular */
                case 0:
                    func_0035AB88(sp, D_00692390[M2C_FIELD(arg0, u32 *, 0x138)]);
                    func_002085B4(sp);
                    break;
                case 2:
                    func_0035AB88(sp, &D_006F0DB8);
                    func_00362178(sp);
                    func_0036825C(M2C_FIELD(arg0, u32 *, 0x138));
                    break;
                case 1:
                    func_0035AB88(sp, D_00692288[M2C_FIELD(arg0, u32 *, 0x138)].name);
                    func_002083E8(sp, 2);
                    break;
                }
            }
            temp_s0 = M2C_FIELD(arg0, void **, 0x140);
            if (temp_s0 != NULL) {
                func_002A7AF8(temp_s0);
                _ZdlPv(temp_s0);
            }
            M2C_FIELD(arg0, void **, 0x140) = NULL;
        } else {
            func_002A7B54(M2C_FIELD(arg0, void **, 0x140));
        }
    }
}
