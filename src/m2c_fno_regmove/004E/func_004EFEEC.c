#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"

typedef struct { s128 a, b; } Name;

void *_Znwj(u32);
void func_0015A708(void *, s32);
void **func_001683DC(void);
s32 func_00203460(void *, s32);
s32 func_0020B7D0(void);
void **func_0020C14C(void);
s32 func_0022C86C(const char *);
s32 func_0022C970(const char *);
s32 func_0022CA1C(const char *);
s32 func_0022CB2C(const char *);
void *func_0024CEC4(void);
s32 func_00255284(s32, void *, s32);
void func_00255718(s32 *);
void func_00255784(const char *);
void *func_002559A0(void);
void func_00255B34(void);
s32 func_0026706C(void *);
void func_0026CAE0(void);
void func_0026CB18(void);
void func_0026CC74(u8);
void func_0026CF50(f32);
void func_0027A14C(s32, s32);
void func_0027A674(void);
s32 func_0027CE10(s32);
void ***func_00281870(void);
void *func_002818B8(void *, void *);
s32 func_00281994(void ****);
void func_00286EA4(s32);
void func_004F0668(void **);
void func_004F0850(void *, void *);
s32 strncmp(const char *, const char *, u32);
extern s32 D_00649670;
extern const Name D_006E6EA0;
extern const char D_006E6EC0[], D_006E6EC8[];
extern s32 D_006E6ED0, D_006E6EE0;

/* The lookup at 004F0850 clears two consecutive names in its output. */
/* matching device: -fno-regmove keeps the lookup key in s0. */
void func_004EFEEC(void *self)
{
    Name names[3];
    char *name;
    void *list;
    s32 empty;
    s8 found;
    u32 count;
    s32 mode;

    M2C_FIELD(self, s32 *, 0x48) = 0;
    M2C_FIELD(self, s32 *, 0x3C) = 0;
    name = self + 0x10;
    /* matching device: keep the name address available across the reset. */
    while (0) {}
    func_00255B34();

    Name *key = &names[1];
    /* matching device: form the key address before the upper half of the default name address. */
    register const Name *base asm("t7");
    __asm__("lui %0,%%hi(D_006E6EA0)" : "=r"(base) : "r"(key));
    const Name *source;
    /* matching device: keep the complete address for the second quadword. */
    __asm__("addiu %0,%1,%%lo(D_006E6EA0)" : "=r"(source) : "r"(base));
    /* matching device: reuse the upper address register and fold the displacement into lq. */
    register s128 first asm("t7");
    __asm__("lq %0,%%lo(D_006E6EA0)(%1)" : "=r"(first) : "r"(base) : "memory");
    names[0].a = first;
    names[0].b = source->b;
    func_002818B8(func_00281870(), names);
    func_0027CE10(func_00281994((void ****)func_00281870()));
    func_004F0850(key, name);

    empty = 0;
    if (EQ128_ZERO(key->a))
        empty = EQ128_ZERO(key->b) != 0;
    found = empty ^ 1;
    M2C_FIELD(self, s8 *, 0x30) = found;
    if (found) {
        func_00255784((const char *)key);
        func_0026706C(func_002559A0());
        func_00203460(key, 0);
        if (func_0022C86C(name)) {
            void *object = _Znwj(8);
            func_004F0668(object);
            M2C_FIELD(self, void **, 0x38) = object;
        } else {
            func_00255284(D_00649670, &names[2], 0);
        }
    } else {
        if (func_0022C970(name))
            func_00255718(&D_006E6ED0);
        else if (func_0022CA1C(name))
            func_00255718(&D_006E6EE0);
        func_0027CE10(func_00281994((void ****)func_00281870()));
    }

    list = self + 0x50;
    func_0020B7D0();
    func_0015A708(list, (s32)func_0024CEC4());
    func_0015A708(list, (s32)func_0020C14C());
    func_0015A708(list, (s32)func_001683DC());
    func_0026CB18();
    func_0026CAE0();
    func_0026CF50(10000.0f);
    func_0026CC74(0);
    func_0027A14C((s32)name, 1);
    count = func_0022CB2C(name);
    M2C_FIELD(self, u32 *, 0x44) = count;
    if (count < 2U)
        func_0027A674();

    mode = func_0022CA1C(name);
    mode = strncmp(name, D_006E6EC0, 4) == 0 ? 1 : mode;
    func_00286EA4(strncmp(name, D_006E6EC8, 4) == 0 ? 1 : mode);
}
