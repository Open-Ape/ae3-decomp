#include "common.h"
#include "m2c_macros.h"

void **entities_find_0020B150();
void func_0037FFC0(void *, void *);
void func_0037FAF0(void *, f32);
extern s128 D_0071A0A0;

void RollerHandlePathBehavior_onUpdate(void *arg0) {
    s128 buf[2];
    void **v;
    void *r;

    func_0037FFC0(buf, M2C_FIELD(arg0, void **, 0x14));
    v = entities_find_0020B150(buf);
    if (v != NULL) {
        r = M2C_FIELD(*v, void *(**)(void **, s128), 8)(v, D_0071A0A0);
        if (r != NULL) {
            f32 t = M2C_FIELD(r, f32 *, 0x10);
            func_0037FAF0(M2C_FIELD(arg0, void **, 0x14), t);
        }
    }
}
