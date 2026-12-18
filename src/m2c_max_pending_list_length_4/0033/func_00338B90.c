#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void func_0031C314(void *, void *);
s32 func_0034AAC0(s32, s32);
void func_00588B70(M2C_UNK **, void *, s64, f32, f32);
extern f32 D_00635488;
extern s32 D_00697CF4;
extern void *D_00697CF8;
extern u8 D_006B3088[], D_0070F340[];

/* The owner supplies a child at +0x3C0 and an ID at +0x3E0. */
void func_00338B90(void *self)
{
    void *p = _Znwj(0x38);
    void *data = self + 0x3C0;
    s64 id = M2C_FIELD(self, s64 *, 0x3E0);
    void *source = (void *)func_0034AAC0(D_00697CF4, (s32)D_0070F340);
    /* matching device: prepare the owner in a1 for the constructor delay slot. */
    register void *owner asm("a1") = self;
    asm("" : "+r"(owner));
    func_00588B70(p, owner, id, M2C_FIELD(source, f32 *, 0x20), D_00635488);
    M2C_FIELD(p, s32 *, 0x24) = (s32)data;

    /* matching device: use a pending list of four and fetch the group before publishing the owner pointers. */
    void *group = *(void *volatile *)&D_00697CF8;
    /* matching device: tie the group and owner to the completed child store. */
    asm("" : "+r"(group), "+r"(self) : "m"(M2C_FIELD(p, s32 *, 0x24)));
    M2C_FIELD(p, void **, 0x30) = self;
    M2C_FIELD(p, void **, 0x28) = self;
    M2C_FIELD(p, _Bool *, 0x2C) = 1;
    M2C_FIELD(p, void **, 0) = D_006B3088;
    func_0031C314(group, p);
}
