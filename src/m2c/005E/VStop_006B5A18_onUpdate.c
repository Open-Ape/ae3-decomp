#include "common.h"
#include "m2c_macros.h"

void **entities_find_0020B150();
M2C_UNK Octaword_fromText();
M2C_UNK EntityState_construct_base();
M2C_UNK func_003781D0();
void Timer_set(void *, f32);
M2C_UNK func_00380008();
void **func_0041B800(s32);
extern M2C_UNK VMove_vtable;
extern s128 D_0071A0A0;
extern M2C_UNK D_0071A278;

void VStop_006B5A18_onUpdate(void *arg0) {
    s128 buf[2];
    void **v;
    void *r;
    void **obj;

    func_00380008(buf, M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s32 *, 0x14));
    v = entities_find_0020B150(buf);
    if (v != NULL) {
        r = M2C_FIELD(*v, void *(**)(void **, s128), 8)(v, D_0071A0A0);
        if (r != NULL && M2C_FIELD(r, u8 *, 4) != 0) {
            obj = func_0041B800(0x50);
            Octaword_fromText(buf, &D_0071A278);
            EntityState_construct_base(obj, buf);
            *obj = &VMove_vtable;
            Timer_set((u8 *)obj + 0x40, 0.0f);
            func_003781D0(arg0, obj);
        }
    }
}
