#include "common.h"
#include "m2c_macros.h"

extern void func_0031AD24(void *);
extern s32 func_0031AF8C(s32, void *, s32, f32);
extern const void *func_0034367C(void *, const char *, s32);
extern void *func_00344D90(void *);
extern s32 func_00350F10(void *, const void *);
extern s32 func_00350FA8(void *, const void *);
extern char D_0070FBC0[], D_0070FBD0[], D_0070FBE0[], D_0070FBF0[];

void func_0033CBF0(void *self, s32 arg)
{
    /* Inferred from the two key lookups and the three floats written by func_0031AD24. */
    struct {
        s128 first[2];
        f32 param[4];
        s128 second[3];
    } args;
    const char *name;
    func_0031AD24(args.param);
    name = D_0070FBC0;
    if (!M2C_FIELD(self, u8 *, 0x47E)) {
        /* matching device: constrain scheduling. */ asm("");
        name = D_0070FBD0;
    }
    if (func_00350F10(args.first, func_0034367C(self, name, -1))) {
        func_0031AF8C(M2C_FIELD(func_00344D90(self), s32 *, 8), args.first, arg, 1.0f);
    } else {
        if (!M2C_FIELD(self, s32 *, 0x844))
            name = D_0070FBF0;
        else
            name = D_0070FBE0;
        func_00350FA8(args.second, func_0034367C(self, name, -1));
        func_0031AF8C(M2C_FIELD(func_00344D90(self), s32 *, 8), args.second, arg, 1.0f);
    }
    func_00344D90(self);
}
