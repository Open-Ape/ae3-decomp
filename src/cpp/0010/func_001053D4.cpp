#include "common.h"

struct Target {
    virtual void unk0();
    virtual void unk4();
    virtual void set(s32 mode, void *data);
};

struct Source {
    virtual void unk0();
    virtual void unk4();
    virtual Target *find(u128 key);
};

struct Owner {
    u8 pad0[0x10];
    u8 data[0x40];
    u8 active;
    u8 pad51;
    u8 busy;
};

extern "C" {
extern u128 D_006B9850;
extern s32 D_006A3318;
extern void *D_006A331C;
void func_0020AE18(s32 *, s32, s32, s32, s32, s32, s32, s32, s32);
void entities_setRunningKinds(s32);
Source *getPlayer(void);
void func_0026CC74(s32);
void func_002ABCA0(s32, f32, f32);
void func_002B8354(void *, f32, f32);
s32 func_002B803C(void *);
void func_002B81CC(void *, s32);
void func_001053D4(Owner *self);
}

void func_001053D4(Owner *self)
{
    s32 handle;

    self->busy = 1;
    s32 *out = &handle;
    func_0020AE18(out, 2, 1, 5, 6, 8, 0, 0, 0);
    entities_setRunningKinds(handle);
    if (self->active) {
        getPlayer()->find(D_006B9850)->set(1, self->data);
    } else {
        getPlayer()->find(D_006B9850)->set(1, 0);
    }
    func_002ABCA0(D_006A3318, 0.0f, 0.08f);
    func_002B8354(D_006A331C, 0.0f, 0.08f);
    func_0026CC74(0);
    if (func_002B803C(D_006A331C)) {
        func_002B81CC(D_006A331C, 0);
    }
}
