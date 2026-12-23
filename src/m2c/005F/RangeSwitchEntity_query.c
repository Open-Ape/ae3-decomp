#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"

void *_Znwj(M2C_UNK);
typedef struct { s128 a, b; } Name;
void func_0037494C(void *, const Name *);
extern s128 D_0071B200;
extern s128 D_0071B210;
extern s128 D_0071B220;
extern s128 D_0071B230;
extern s128 D_0071B240;

void *RangeSwitchEntity_query(void *arg0, s128 arg1) {
    Name key;
    void *temp_v0;
    void *var_v0;

    var_v0 = arg0 + 0x5F0;
    if (EQ128(arg1, (s128) D_0071B200) == 0) {
        var_v0 = arg0 + 0x864;
        if (EQ128(arg1, (s128) D_0071B210) == 0) {
            if (EQ128(arg1, (s128) D_0071B220) != 0) {
                var_v0 = M2C_FIELD(arg0, void **, 0x86C);
            } else {
                var_v0 = arg0 + 0x8B4;
                if (EQ128(arg1, (s128) D_0071B230) == 0) {
                    var_v0 = NULL;
                    if (EQ128(arg1, (s128) D_0071B240) != 0) {
                        if (M2C_FIELD(arg0, void **, 0x8C0) == NULL) {
                            temp_v0 = _Znwj(0x40);
                            key = M2C_FIELD(arg0, Name *, 0x10);
                            func_0037494C(temp_v0, &key);
                            M2C_FIELD(arg0, void **, 0x8C0) = temp_v0;
                        }
                        var_v0 = M2C_FIELD(arg0, void **, 0x8C0);
                    }
                }
            }
        }
    }
    return var_v0;
}
