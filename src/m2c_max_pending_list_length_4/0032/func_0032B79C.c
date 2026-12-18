#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void func_0031C314(void *, void *);
void func_00588B70(M2C_UNK **, void *, s64, f32, f32);
extern f32 D_00635488;
extern void *D_00697CF4;
extern void *D_00697CF8;
extern M2C_UNK D_006B25B0;

void func_0032B79C(void *self)
{
    /* matching device: keep the owner live across allocation and construction. */
    void *owner = self;
    void *entry = _Znwj(0x38);
    void *child = owner + 0x380;
    func_00588B70(entry, owner, M2C_FIELD(owner, s64 *, 0x3A0),
                  M2C_FIELD(M2C_FIELD(D_00697CF4, void **, 0xF0), f32 *, 0x34), D_00635488);

    /* matching device: use a word for the child address so the group load
     * can overlap the store with a pending list length of four. */
    M2C_FIELD(entry, s32 *, 0x24) = (s32)child;
    void *group = D_00697CF8;
    /* matching device: keep both owner stores after the child. */
    asm("" : "+r"(owner) : "m"(M2C_FIELD(entry, s32 *, 0x24)));
    M2C_FIELD(entry, void **, 0x28) = owner;
    M2C_FIELD(entry, void **, 0x30) = owner;
    M2C_FIELD(entry, _Bool *, 0x2C) = 0;
    M2C_FIELD(entry, M2C_UNK **, 0) = &D_006B25B0;
    func_0031C314(group, entry);
}
