#include "common.h"

/* The byte tracks whether the input equals one. The mode checks select the final value. */
struct Obj {
    void *target;
    s32 index;
    bool flag;
};

extern "C" {
extern u8 D_00647930;
s32 func_00236674(void);
s32 func_00236878(void);
s32 func_002368C0(void);
s32 func_00236928(void);
void func_0038F560(void *);
void func_0038F5D4(void *, s32, f32);

#ifdef VERSION_SCPS_15096
extern s32 D_006354CC; /* language */
static inline bool isLanguage(s32 language) { return D_006354CC == language; }
#endif

void func_0053A330(Obj *self, f32 value) {
    func_0038F560(self->target);
    if (value == 1.0f) {
        self->flag = true;
    } else {
        self->flag = false;
    }

#ifdef VERSION_SCPS_15096
    if (isLanguage(1) || func_00236928()) {
#else
    if (D_00647930 || func_00236928()) {
#endif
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
