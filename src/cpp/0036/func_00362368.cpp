// func_00362368: builds std::string from the name, prefixes it with D_00714380 / D_00714378 when the sound mode
// D_00697F8C is 1 / 2, converts the result back to a Name (Octaword_fromText) and looks it up with func_0035B0A8.
// func_0049BF08 = operator+(const string &, const string &), func_00627718 = string::operator=.
#include "common.h"

struct Name { u128 a, b; };

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String;

extern "C" {
extern char D_0072BFB4;
extern char D_00714380[];
extern char D_00714378[];
extern s32 D_00697F8C;
extern s32 D_00697D4C;
void func_00627128(String *s, const char *str, const Alloc *a) throw();
void func_00626D48(Rep *r, Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(String *s) throw();
String *func_00627718(String *s, const String *o) throw();
Name Octaword_fromText(const char *s) throw();
s32 func_0035B0A8(s32 a, Name n) throw();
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
    String &operator=(const String &o) { func_00627718(this, &o); return *this; }
    const char *c_str() { p[((Rep *)p - 1)->len] = D_0072BFB4; return p; }
} __attribute__((aligned(16)));

extern "C" String func_0049BF08(const String &a, const String &b) throw();

extern "C" s32 func_00362368(const Name &n)
{
    String s((const char *)&n);
    switch (D_00697F8C) {
    case 1:
        s = func_0049BF08(String(D_00714380), s);
        break;
    case 2:
        s = func_0049BF08(String(D_00714378), s);
        break;
    }
    return func_0035B0A8(D_00697D4C, Octaword_fromText(s.c_str()));
}
