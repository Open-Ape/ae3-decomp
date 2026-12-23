// Reads the list of the stages and areas from the file worldinfo3 and keeps the address and the length of the list of
// the stages.
#include "world_info.h"

struct Iter;
extern "C" {
void *func_00252E1C(void) throw();
void func_0024DA28(Iter *it) throw();
s32 func_00252BC4(void *mgr, Iter *it, const char *name, void *pat) throw();
void func_0024DAC0(Iter *it) throw();
s32 func_0024DC84(Iter *it, const char *key) throw();
s32 func_0024DC9C(Iter *it, const char *key) throw();
extern char D_006EF670[];
extern char D_006EF678[];
extern char D_006EF688[];
extern StageInfo *D_00691FD8; /* the stages */
extern s32 D_00691FDC; /* their number */
}

struct Iter {
    u8 pad[0x10];
    Iter() { func_0024DA28(this); }
    ~Iter() { func_0024DAC0(this); }
};

extern "C" s32 func_0036C3B4(B_0036C308 *self, s32 buf, s32 size, s32 mode) throw();

extern "C" void func_00290C64(void)
{
    /* dead block: its freed 8-byte slot at sp+0 is reused by obj below, putting it under Iter like retail */
    if (0) { WorldInfoParser tmp; }
    void *mgr = func_00252E1C();
    Iter it;
    func_00252BC4(mgr, &it, D_006EF678, D_006EF670);
    s32 buf = func_0024DC84(&it, D_006EF688);
    {
        WorldInfoParser obj;
        func_0036C3B4(&obj, buf, func_0024DC9C(&it, D_006EF688), 1);
    }
    D_00691FD8 = worldInfo()->stages;
    D_00691FDC = worldInfo()->stageCount;
}
