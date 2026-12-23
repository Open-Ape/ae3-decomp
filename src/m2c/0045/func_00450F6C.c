#include "common.h"
#include "m2c_macros.h"

f64 fptodp(f32);
f32 func_0010F78C(void *, s32);
f32 func_0010F7FC(void *, s32);
s32 func_0010F818(void *, s32);
void *entities_find_0020B130(const void *);
s32 func_00450C48(u8 *);
int sprintf(char *, const char *, ...);
extern char D_006BA018;
extern char D_006BA2F0;
extern char D_006BA2F8;

char *func_00450F6C(void *arg0, char *arg1) {
    /* matching device: keep the formatted result in the return temporary. */
    register char *var_t7 asm("t7");
    f64 temp_s0;
    void *temp_s1;

    s32 show = func_00450C48(arg0);
    var_t7 = &D_006BA018;
    if (show != 0) {
        temp_s1 = M2C_FIELD(entities_find_0020B130(arg0 + 0x10), void **, 0xE0);
        if (func_0010F818(temp_s1, M2C_FIELD(arg0, s32 *, 0x34)) != -1) {
            temp_s0 = fptodp(func_0010F78C(temp_s1, M2C_FIELD(arg0, s32 *, 0x34)));
            sprintf(arg1, &D_006BA2F8, temp_s0, fptodp(func_0010F7FC(temp_s1, M2C_FIELD(arg0, s32 *, 0x34))));
        } else {
            sprintf(arg1, &D_006BA2F0);
        }
        var_t7 = arg1;
    }
    __asm__("" : "+r"(var_t7));
    return var_t7;
}
