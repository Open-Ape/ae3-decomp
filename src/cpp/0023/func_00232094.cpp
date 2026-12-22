#include "common.h"

// Negative steps handle the exit fade. Step zero starts the entrance fade
// and immediately updates it on the same frame.
struct Step {
    virtual ~Step();
};
struct Pair {
    s32 a, b;
};
struct Name {
    s128 a, b;
};
struct Grid {
    u8 pad0[128];
    s32 state[128], timer[128];
    int Get(int id)
    {
        return state[id];
    }
    void Set(int id, int v)
    {
        timer[id] = 0;
        state[id] = v;
    }
};
struct Sprite {
    u8 pad0[0x74];
    u32 color[4];
    void set(u32 a, u32 b, u32 c, u32 d)
    {
        color[0] = a;
        color[1] = b;
        color[2] = c;
        color[3] = d;
    }
    void set(u32 v)
    {
        set(v, v, v, v);
    }
};
struct Obj {
    u8 pad0[0x238];
    u8 f238;
    u8 pad239[0x3];
    Grid f23C;
    u8 pad6bc[0xa4];
    void *f760;
    u8 pad764[0x1a8];
    s32 f90C;
    u8 pad910[0x4];
    s32 f914;
    u8 pad918[0x130];
    f32 fA48;
    u8 pada4c[0x8];
    Sprite *fA54;
    u8 pada58[0x4];
    f32 fA5C;
    u8 pada60[0x4];
    Sprite *fA64;
    f32 fA68;
    s32 fA6C;
    u8 pada70[0x20];
    u8 fA90;
};
extern "C" {
/* Is this a demo disc? The Japanese version compares the language number, the later versions keep the answer in a flag. */
#ifdef VERSION_SCPS_15096
extern s32 D_006354CC;
static inline bool isDemo() { return D_006354CC == 1; }
#else
extern u8 D_00647930;
static inline bool isDemo() { return D_00647930; }
#endif
extern s32 D_006487D8[];
extern Name D_006E8610;
extern u8 D_006E8630[];
extern u8 D_00699D38[];
extern u8 D_006E8480[];
s32 func_0025B1E0(Step *);
Pair *func_00256F00(void *);
void func_00256F90(void *, s32, s32, s32);
void *func_00271668();
s32 func_003713F8(void *, void *);
void func_00257520(void *);
void func_0022EFB0(Obj *, f32);
void func_0025B2AC(Step *);
void func_0035E5FC(void *, s32);
void func_0022EFF0(Obj *);
void func_0028EBAC(f32, void *, s32, s32);
s32 func_0022EFE8(Obj *);
void func_0022EFC4(Obj *, f32);
void func_0025B284(Step *, s32);
s32 func_00257614(void *, s32, s32, s32);
void func_0035AB88(void *, void *);
void func_00362178(Name *);
s32 func_0038AA78(void *, s32);
void func_00232094(Obj *, Step *);
}

void func_00232094(Obj *self, Step *step)
{
    void *pad = D_00699D38;
    Pair pair;
    Name name;
    switch (func_0025B1E0(step)) {
    case 0:
        pair = *func_00256F00(&self->fA90);
        for (int i = 0; i < 4; i++) {
            if (i == pair.b) {
                self->f23C.Set(i + 5, 1);
            } else {
                self->f23C.Set(i + 5, 0);
            }
        }
        if (isDemo()) {
            func_00256F90(&self->fA90, 0, 1, -3);
            self->f23C.state[6] = 4;
#ifdef VERSION_SCPS_15096
            func_00256F90(&self->fA90, 0, 3, -3);
            self->f23C.state[8] = 4;
#endif
        } else {
            void *p = func_00271668();
            name = D_006E8610;
            if ((u8)func_003713F8(p, &name))
                func_00256F90(&self->fA90, 0, 3, 0);
            else {
                func_00256F90(&self->fA90, 0, 3, -3);
                self->f23C.state[8] = 4;
            }
        }
        func_00257520(&self->fA90);
        func_0022EFB0(self, 0.3f);
        func_0025B2AC(step);
        // Fall through.
    case 1:
        self->fA6C = 0;
        func_0035E5FC(self->f760, 1);
        func_0022EFF0(self);
        if (self->fA5C < 1) {
            self->fA5C = self->fA48;
            func_0028EBAC(self->fA48, &self->f238, 1, 0);
            func_0028EBAC(self->fA48, &self->f238, 2, 0);
            if (D_006487D8[self->f914]) {
                u32 c = (u32)(self->fA68 - self->fA68 * self->fA48) << 24;
                self->fA64->set(c);
            } else {
                f32 t = self->fA48;
                u32 c = (u32)(64.0f - t * 64.0f) << 24;
                {
                    Sprite *sprite = self->fA64;
                    sprite->color[2] = c;
                    sprite->color[0] = 0;
                    sprite->color[1] = 0;
                    sprite->color[3] = c;
                }
                u32 v = (u32)(t * 128.0f);
                self->fA54->set(0x80800000U | v | (v << 8));
            }
        }
        func_0028EBAC(self->fA48, &self->f238, 4, 0);
        if (!func_0022EFE8(self))
            func_0025B2AC(step);
        break;
    case -2:
        self->fA6C = 0;
        func_0035E5FC(self->f760, 1);
        func_0022EFF0(self);
        self->fA5C = self->fA48;
        func_0028EBAC(self->fA48, &self->f238, 1, 0);
        func_0028EBAC(self->fA48, &self->f238, 2, 0);
        func_0028EBAC(self->fA48, &self->f238, 4, 0);
        if (D_006487D8[self->f914]) {
            u32 c = (u32)(self->fA68 - self->fA68 * self->fA48) << 24;
            self->fA64->set(c);
        } else {
            f32 t = self->fA48;
            u32 c = (u32)(64.0f - t * 64.0f) << 24;
            {
                Sprite *sprite = self->fA64;
                sprite->color[2] = c;
                sprite->color[0] = 0;
                sprite->color[1] = 0;
                sprite->color[3] = c;
            }
            u32 v = (u32)(t * 64.0f);
            self->fA54->set(0x80800000U | v | (v << 8));
        }
        if (!func_0022EFE8(self))
            delete step;
        break;
    case -1:
        self->fA6C = 0;
        func_0035E5FC(self->f760, 1);
        func_0022EFC4(self, 0.14f);
        func_0025B284(step, -2);
        break;
    case 2:
        if (func_00257614(&self->fA90, 0, 0, 0)) {
            self->fA6C = 0;
            func_0035E5FC(self->f760, 1);
            func_0035AB88(&name, D_006E8630);
            func_00362178(&name);
            pair = *func_00256F00(&self->fA90);
            for (int i = 0; i < 4; i++) {
                if (i == pair.b) {
                    self->f23C.Set(i + 5, 1);
                } else if (self->f23C.Get(i + 5) != 4) {
                    self->f23C.Set(i + 5, 0);
                }
            }
        } else if (func_0038AA78(pad, 0) == 5 || func_0038AA78(pad, 0) == 9) {
            self->fA6C = 0;
            func_0035E5FC(self->f760, 1);
            func_0035AB88(&name, D_006E8480);
            func_00362178(&name);
            self->f90C = 1;
            pair = *func_00256F00(&self->fA90);
            self->f23C.Set(pair.b + 5, 1);
            func_0022EFC4(self, 0.14f);
            func_0025B284(step, -2);
        }
        break;
    }
}
