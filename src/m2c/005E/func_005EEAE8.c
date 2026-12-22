#include "common.h"
#include "m2c_macros.h"

void **func_0020B150();           /* extern */
M2C_UNK func_0035AB88();           /* extern */
M2C_UNK func_00378100();            /* extern */
M2C_UNK func_003781D0();            /* extern */
void func_0037A6DC(void *, f32);
M2C_UNK func_00380008();                 /* extern */
void **func_0041B800(s32);
extern M2C_UNK D_006B5C10;
extern s128 D_0071A0A0;
extern M2C_UNK D_0071A278;

void func_005EEAE8(void *arg0) {
    s128 buf[2];
    void **v;
    void *r;
    void **obj;

    func_00380008(buf, M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s32 *, 0x14));
    v = func_0020B150(buf);
    if (v != NULL) {
        r = M2C_FIELD(*v, void *(**)(void **, s128), 8)(v, D_0071A0A0);
        if (r != NULL && M2C_FIELD(r, u8 *, 4) != 0) {
            obj = func_0041B800(0x50);
            func_0035AB88(buf, &D_0071A278);
            func_00378100(obj, buf);
            *obj = &D_006B5C10;
            func_0037A6DC((u8 *)obj + 0x40, 0.0f);
            func_003781D0(arg0, obj);
        }
    }
}
