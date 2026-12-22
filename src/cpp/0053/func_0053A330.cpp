#include "common.h"

/* The byte tracks whether the input equals one. The mode checks select the final value. */
struct Obj {
    void *target;
    s32 index;
    bool flag;
};

extern "C" {
s32 func_00236674(void);
s32 func_00236878(void);
s32 func_002368C0(void);
s32 func_00236928(void);
void func_0038F560(void *);
void func_0038F5D4(void *, s32, f32);

/* Is this a demo disc? The Japanese version compares the language number, the later versions keep the answer in a flag. */
#ifdef VERSION_SCPS_15096
extern s32 D_006354CC;
static inline bool isDemo() { return D_006354CC == 1; }
#else
extern u8 D_00647930;
static inline bool isDemo() { return D_00647930; }
#endif

void func_0053A330(Obj *self, f32 value) {
    func_0038F560(self->target);
    if (value == 1.0f) {
        self->flag = true;
    } else {
        self->flag = false;
    }

    if (isDemo() || func_00236928()) {
        func_0038F5D4(self->target, self->index, 4.0f);
    } else if (func_002368C0()) {
        func_0038F5D4(self->target, self->index, 2.0f);
    } else if (!func_00236878() && func_00236674()) {
        func_0038F5D4(self->target, self->index, 4.0f);
    } else {
        func_0038F5D4(self->target, self->index, 0.0f);
    }
}
}
