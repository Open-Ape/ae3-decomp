#include "common.h"
#include "m2c_macros.h"

typedef struct { f32 t; } Timer;

void **func_0020B150();
void func_0037A6DC(Timer *, f32);
extern s128 D_0071B200;

void func_005FE9C0(void *arg0) {
    void *o = M2C_FIELD(arg0, void **, 0x14);
    Timer *timer = (Timer *)((u8 *)o + 0x650);
    f32 *rate = (f32 *)((u8 *)o + 0x710);
    void **v;
    f32 f;
    Timer tmp;

    v = func_0020B150((u8 *)o + 0x180);
    if (v != NULL) {
        f = M2C_FIELD(M2C_FIELD(*v, void *(**)(void **, s128), 8)(v, D_0071B200), f32 *, 0x10);
    } else {
        f = 0.0f;
    }
    func_0037A6DC(&tmp, *rate * f);
    *timer = tmp;
}
