#include "common.h"
#include "m2c_macros.h"

f64 fptodp(f32);
s32 func_0010F818(void *, s32);
f32 func_0010F86C(void *, s32);
void *entities_find_0020B130(const void *);
s32 func_00450C48(u8 *);
int sprintf(char *, const char *, ...);
extern char D_006BA018;
extern char D_006BA388;
extern char D_006BA390;

char *func_00451538(void *arg0, char *arg1) {
    /* matching device: keep the formatted result in the return temporary. */
    register char *var_t7 asm("t7");
    void *temp_s0;

    s32 show = func_00450C48(arg0);
    var_t7 = &D_006BA018;
    if (show != 0) {
        temp_s0 = M2C_FIELD(entities_find_0020B130(arg0 + 0x10), void **, 0xE0);
        if (func_0010F818(temp_s0, M2C_FIELD(arg0, s32 *, 0x34)) != -1) {
            sprintf(arg1, &D_006BA390, fptodp(func_0010F86C(temp_s0, M2C_FIELD(arg0, s32 *, 0x34))));
        } else {
            sprintf(arg1, &D_006BA388);
        }
        var_t7 = arg1;
    }
    __asm__("" : "+r"(var_t7));
    return var_t7;
}
