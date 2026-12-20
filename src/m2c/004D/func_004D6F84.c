#include "common.h"

/* Layouts inferred from the timer checks, slot load and two quadword copies. */
typedef struct { u128 parts[2]; } Name;
typedef struct { s32 pad, state; f32 timer; } Info;
typedef struct { void *vt; void **slot; } Action;

extern const Name D_006DF270;
extern Info D_00649910;
void func_00203660(void);
u128 *func_00207F78(void);
s32 func_00207F84(void);
void func_0020C2D8(void **, s32);
void *func_0020C2F4(Name *, s32);
void *func_0020C3F8(u128 *, u128 *);
void *func_0020C4EC(void);
s32 func_00236878(void);
s32 func_002368C0(void);
void func_0026FA1C(Info *, s32);
void func_0026FB24(Info *, s32);
void func_00270DA8(void);
s32 func_00271764(void);
s32 func_00290FF0(u128 *);
void *func_002BE054(void);
void func_002EA66C(s32);
Name *func_003714A0(Name *, s32 *, void *);

void func_004D6F84(Action *self)
{
    Info *info = &D_00649910;
    Name output, key;
    if (func_00207F84()) {
        func_002EA66C(1);
        func_00270DA8();
        void **slot = self->slot;
        func_0020C2D8(slot, (s32)func_002BE054());
        return;
    }
    if (info->timer <= 0.0f) {
        info->timer = 100.0f;
        if (func_00236878()) {
            func_0026FB24(info, 0);
            func_00203660();
            func_00270DA8();
            void *result = func_0020C2F4((Name *)func_00290FF0(func_00207F78()), 3);
            func_0020C2D8(self->slot, (s32)result);
            return;
        }
        if (!func_002368C0()) {
            if (!info->state) {
                func_00203660();
                func_00270DA8();
                void **slot = self->slot;
                func_0020C2D8(slot, (s32)func_0020C4EC());
                return;
            }
            func_0026FA1C(info, -1);
        }
    }
    s32 *object = (s32 *)func_00271764();
    key = D_006DF270;
    func_003714A0(&output, object, &key);
    void **slot = self->slot;
    func_0020C2D8(slot, (s32)func_0020C3F8(func_00207F78(), output.parts));
}
