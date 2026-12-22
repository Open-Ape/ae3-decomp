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

struct Pair_001E8BE8 {
    u128 a, b;
};

struct Desc_001E8BE8 {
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
extern "C" void func_001E3B9C(Desc_001E8BE8 *, const Pair_001E8BE8 *) throw();

struct Obj_001E8BE8 {
    s32 pad[7];
    static void *operator new(unsigned int n) { return func_0041B800(n); }
};
extern "C" void func_001E438C(Obj_001E8BE8 *, const char *, const char *, Desc_001E8BE8 *) throw();

extern "C" {
void func_001E3CE4(Desc_001E8BE8 *, const Pair_001E8BE8 *) throw();
s32 func_001E89B4(const char *, const char *, Pair_001E8BE8 *) throw();
s32 func_0037052C(s32) throw();
s32 func_001E85CC(const char *, const char *) throw();
s32 func_003705AC(void) throw();
u32 strlen(const char *) throw();
}

extern "C" s32 func_001E8BE8(const char *name, const char *key, Pair_001E8BE8 p)
{
    s32 r;
    if (strlen(key) == 0) {
        r = func_003705AC();
    } else {
        r = func_001E89B4(name, key, &p);
        if (!(u8)func_0037052C(r)) {
            if (!func_001E85CC(name, key)) {
                r = func_003705AC();
            } else {
            s32 node = func_001EF82C(func_003704E8(func_001EF82C(func_003704E8(func_001EF82C(func_003704E8(func_001EEE34()), D_006DBA60)), D_006DBAC0)), name);
            func_00370560(node, D_006DB830);
            Desc_001E8BE8 d;
            func_001E3B9C(&d, &p);
            func_001E3CE4(&d, &p);
            Obj_001E8BE8 *o = new Obj_001E8BE8;
            func_001E438C(o, name, key, &d);
            r = func_001EF4CC(func_003704E8(node), o);
            func_001EF708(func_003704E8(r), key);
            }
        }
    }
    return r;
}
