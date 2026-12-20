#include "common.h"

/* The data source and active flag are inferred from the mode checks and lookup. */
struct Source {
    void *data;
    u8 pad[8];
    s128 read(const char *name);
};

struct Obj {
    void *target;
    void *child;
    Source source;
    bool active;
};

extern "C" {
extern u8 D_00699D38[];
extern char D_006F1FD0[], D_006F1F10[];
void func_002A7B3C(void *);
s32 func_0038AA78(void *, s32);
s128 func_002B508C(void *, const char *, s32);
f32 func_0044C3A8(s128);
void func_0038C44C(void *, f32, f32, f32);
}

inline s128 Source::read(const char *name) {
    return func_002B508C(data, name, 4);
}

extern "C" void func_00530460(Obj *self) {
    if (self->child) {
        func_002A7B3C(self->child);
    }
    if (func_0038AA78(D_00699D38, 0) == 3) {
        if (!self->active) {
            self->active = true;
        }
    } else if (func_0038AA78(D_00699D38, 0) == 4) {
        if (self->active) {
            self->active = false;
        }
    }

    Source *src = &self->source;
    s128 v = src->read(self->active ? D_006F1FD0 : D_006F1F10);
    f32 y = func_0044C3A8(v);
    f32 x;
    /* matching device: extract the low word of the packed vector. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    func_0038C44C(self->target, x, y, 0.0f);
    /* matching device: retain the epilogue after the final call. */
    asm volatile("");
}
