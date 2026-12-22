#include "common.h"
#include "m2c_macros.h"
void func_001043E8();
void func_00104470();
void *func_00107118();
void func_0010A73C();
void func_0010A744();
void func_0010CD14();
void func_0010EFE0();
void func_0044809C();
extern M2C_UNK D_006B8538;

typedef struct Actor {
#ifndef VERSION_SCPS_15096
    u8 pad0[0x10];
#endif
    u8 sub[0x5C];
    s32 f6C;
    s32 f70;
    u8 pad74[8];
    f32 f7C;
    u8 pad80[4];
    s32 f84;
    u8 f88;
    u8 pad89[0x67];
    s32 fF0;
#ifdef VERSION_SCPS_15096
    u8 gapF4[0xFC];
#else
    u8 gapF4[0x11C];
#endif
    s32 left, right;
    u8 gap218[0x14C0 - 0x218];
    u8 first[0x80], second[0x1CE0 - 0x1540];
    u8 tail[4];
} Actor;

/* Actor state step: state 0 re-arms the actor, state 1 restarts its sub-object. */
void func_00447138(Actor *arg0) {
    s32 state = -1;
    if (arg0->f88 == 0 && !(arg0->f7C > 0.0f)) {
        state = arg0->f70;
    }
    switch (state) {
    case 0: {
        void *tail = arg0->tail;
        void *actor = arg0->sub;
        func_0010A744(tail, 0);
        func_0010A73C(tail, 0);
        func_0010EFE0(arg0->fF0, &D_006B8538);
        func_0010EFE0(arg0->left, &D_006B8538);
        func_0010EFE0(arg0->right, &D_006B8538);
        func_00104470(actor, 1);
        arg0->f84 = 0;
        arg0->f88 = 1;
        func_0010CD14(func_00107118(0, arg0->first, arg0->second, 0, 0, 0));
        break;
    }
    case 1:
        func_001043E8(arg0->sub, arg0->f6C, 1);
        break;
    }
    func_0044809C(arg0);
}
