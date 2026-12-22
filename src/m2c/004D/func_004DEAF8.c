#include "common.h"
#include "m2c_macros.h"

void func_0025B550();
void func_0028E6A4();
void * func_004DFBC8();
extern M2C_UNK D_006ADEC8;
/* matching device: keep the callback pair accessible at word alignment. */
typedef struct __attribute__((packed)) { s64 value; } Callback;
extern Callback D_006E04A0;
extern M2C_UNK D_006E04A8;

void func_004DEAF8(void *arg0) {
    s32 *var_t7;
    s32 var_t5;
    s32 var_t6_2;
    s32 var_t6_3;
    void *var_t6;

    func_0025B550(arg0);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006ADEC8;
    func_0028E6A4(arg0 + 0x238);
    var_t6 = arg0 + 0x7D0;
    var_t5 = 3;
    do {
        var_t5 -= 1;
        M2C_FIELD(var_t6, s16 *, 0) = -1;
        M2C_FIELD(var_t6, s16 *, 2) = -1;
        var_t6 += 4;
    } while (var_t5 != -1);
    var_t6_2 = 3;
    do {
        var_t6_2 -= 1;
    } while (var_t6_2 != -1);
    M2C_FIELD(arg0, s32 *, 0x84C) = 0;
    var_t7 = arg0 + 0x7B0;
    var_t6_3 = 3;
    do {
        *var_t7 = 0;
        var_t6_3 -= 1;
        var_t7++;
    } while (var_t6_3 >= 0);
    M2C_FIELD(arg0, s32 *, 0x830) = 0;
    func_004DFBC8(arg0, &D_006E04A8, D_006E04A0.value, 0x10);
}
