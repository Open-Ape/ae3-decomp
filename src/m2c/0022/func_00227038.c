#include "common.h"

extern s32 D_006AE518;
s32 func_0037052C(s32);
s32 func_003704E8(s32);
void func_001F0268(s32);
void func_0020BD78(void *, s32, f32);
s32 func_0020B944(s32);
void func_004EB4A8(void *);

typedef struct {
    void *vtbl;
    u8 pad4[0x17C];
    s32 unk180;
    u8 pad184[0x2C];
    u8 unk1B0[0x60];
    s32 unk1DC;
    s32 unk1E0;
    s32 unk1E4;
} Obj;
extern s32 D_006AE4A0;



void func_00227038(Obj *self) {
    self->vtbl = &D_006AE4A0;
    if ((u8)func_0037052C(self->unk1DC)) {
        func_001F0268(func_003704E8(self->unk1DC));
    }
    if ((u8)func_0037052C(self->unk1E0)) {
        func_001F0268(func_003704E8(self->unk1E0));
    }
    if ((u8)func_0037052C(self->unk1E4)) {
        func_001F0268(func_003704E8(self->unk1E4));
    }
    func_0020BD78(self->unk1B0, 0, 0.8f);
    func_0020B944(self->unk180);
    func_004EB4A8(self);
    /* matching device: keeps the last call before the epilogue (retail makes no tail call here). */
    __asm__("");
}
