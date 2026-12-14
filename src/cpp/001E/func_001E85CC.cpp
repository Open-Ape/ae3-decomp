// func_001E85CC: builds std::string(D_006DBA80) + name, looks it up through func_001EFA94 on the current object
// and, if found, passes func_003704E8(result) and arg to func_001E7B80, returning whether both succeeded. The early return (not an if-body) is what
// lets the scheduler hoist the argument copies like retail.
#include "common.h"

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String;

extern "C" {
extern char D_006DBA80[];
void func_00627128(String *s, const char *str, const Alloc *a) throw();
void func_00626D48(Rep *r, Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(String *s) throw();
s32 func_001EEE34(void) throw();
s32 func_003704E8(s32) throw();
s32 func_001EFA94(s32, const String &) throw();
s32 func_0037052C(s32) throw();
s32 func_001E7B80(s32, void *) throw();
}

struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, &a); }
    ~String()
    {
        Alloc a;
        func_00626D48((Rep *)p - 1, &a);
        func_00626C70(&a);
        func_00626C68(this);
    }
} __attribute__((aligned(16)));

extern "C" String func_0049BF08(const String &a, const String &b) throw();

extern "C" s32 func_001E85CC(const char *name, void *arg)
{
    String s = func_0049BF08(String(D_006DBA80), String(name));
    s32 r = func_001EFA94(func_003704E8(func_001EEE34()), s);
    if (!(u8)func_0037052C(r)) return 0;
    if (func_001E7B80(func_003704E8(r), arg)) {
        return 1;
    } else {
        return 0;
    }
}
