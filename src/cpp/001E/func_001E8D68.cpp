#include "common.h"

extern "C" {
extern s32 D_0063F918;
extern char D_006DBA60[];
extern char D_006DBAC0[];
extern char D_006DB830[];
extern char D_006DBAD0[];
s32 func_001EEE34(void) throw();
s32 func_003704E8(s32) throw();
s32 func_001EF82C(s32, const char *) throw();
void func_00370560(s32, const char *) throw();
s32 sprintf(char *, const char *, ...) throw();
void *func_0041B800(unsigned int) throw();
s32 func_001EF4CC(s32, void *) throw();
void func_001E4CF4(s32, s32) throw();
void func_001EF708(s32, const char *) throw();
}

struct Pair_001E8D68 {
    u128 a, b;
};

struct Desc_001E8D68 {
#ifdef VERSION_SCPS_15096
    u8 pad[0x64];
    s32 unk54;
    u8 pad68[0xE0 - 0x68];
#else
    u8 pad[0x54];
    s32 unk54;
    u8 pad58[0xD0 - 0x58];
#endif
};
extern "C" void func_001E3B9C(Desc_001E8D68 *, const Pair_001E8D68 *) throw();

struct Obj_001E8D68 {
    s32 pad[7];
    static void *operator new(unsigned int n) { return func_0041B800(n); }
};
extern "C" void func_001E438C(Obj_001E8D68 *, const char *, const char *, Desc_001E8D68 *) throw();

extern "C" s32 func_001E8D68(const char *name, s32 arg)
{
    s32 node = func_001EF82C(func_003704E8(func_001EF82C(func_003704E8(func_001EF82C(func_003704E8(func_001EEE34()), D_006DBA60)), D_006DBAC0)), name);
    func_00370560(node, D_006DB830);
    char buf[64];
    sprintf(buf, D_006DBAD0, D_0063F918++);
    Desc_001E8D68 d;
    Pair_001E8D68 z;
    z.a = 0;
    z.b = 0;
    func_001E3B9C(&d, &z);
    d.unk54 = 2;
    Obj_001E8D68 *o = new Obj_001E8D68;
    func_001E438C(o, name, buf, &d);
    s32 r = func_001EF4CC(func_003704E8(node), o);
    func_001E4CF4(func_003704E8(r), arg);
    func_001EF708(func_003704E8(r), buf);
    return r;
}
