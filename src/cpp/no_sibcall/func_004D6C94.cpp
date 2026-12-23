/* matching device: keep the factory call before the shared epilogue. */
#include "common.h"

struct Obj_004D6C94 {
    s32 pad0;
    void *scene;
    bool started;
};

extern "C" {
extern s32 D_006496FC;
void entities_setRunningKinds(s32);
void func_001656F4(s32);
void func_0020C5CC(s32);
void func_002A1948(s32);
s32 func_002A1988();
void func_0037744C();
void *func_00207AB4(void *, s32);
}

extern "C" void *func_004D6C94(Obj_004D6C94 *self)
{
    if (!self->started) {
        entities_setRunningKinds(0);
        func_001656F4(1);
        func_0020C5CC(0);
        if (D_006496FC & 2) {
            func_002A1948(1);
        } else {
            func_002A1948(2);
        }
        self->started = true;
    }
    if (func_002A1988() != 0) {
        func_0037744C();
        return 0;
    }
    return func_00207AB4(self->scene, 0);
}
