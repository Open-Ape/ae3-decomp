// func_001E8380: builds std::string(D_006DBA80) + name and hands it to func_001EFA94 on the current object;
// if that fails, retries with std::string(D_006DBAA0) + name. On success the result is passed to func_001F0268.
#include "common.h"

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String;

extern "C" {
extern char D_006DBA80[];
extern char D_006DBAA0[];
void func_00627128(String *s, const char *str, const Alloc *a) throw();
void func_00626D48(Rep *r, Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(String *s) throw();
s32 func_001EEE34(void) throw();
s32 func_003704E8(s32) throw();
s32 func_001EFA94(s32, const String *) throw();
s32 func_0037052C(s32) throw();
void func_001F0268(s32) throw();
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

extern "C" void func_001E8380(const char *name)
{
    {
        String s = func_0049BF08(String(D_006DBA80), String(name));
        s32 r = func_001EFA94(func_003704E8(func_001EEE34()), &s);
        if ((u8)func_0037052C(r)) {
            func_001F0268(func_003704E8(r));
            return;
        }
    }
    String s = func_0049BF08(String(D_006DBAA0), String(name));
    s32 r = func_001EFA94(func_003704E8(func_001EEE34()), &s);
    if (!(u8)func_0037052C(r)) {
        return;
    }
    func_001F0268(func_003704E8(r));
}
