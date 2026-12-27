// sound_playPlayerVoice: builds std::string from the name, prefixes it with D_00714380 / D_00714378 when the sound mode
// D_00697F8C is 1 / 2, converts the result back to a Name (Octaword_fromText) and looks it up with SoundEffectManager_play.
// string_concat = operator+(const string &, const string &), string_assign = string::operator=.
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
void string_constructWithCString(String *s, const char *str, const Alloc *a) throw();
void string_Rep_M_dispose(Rep *r, Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
String *string_assign(String *s, const String *o) throw();
Name Octaword_fromText(const char *s) throw();
s32 SoundEffectManager_play(s32 a, Name n) throw();
}

struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, &a); }
    ~String()
    {
        Alloc a;
        string_Rep_M_dispose((Rep *)p - 1, &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
    String &operator=(const String &o) { string_assign(this, &o); return *this; }
    const char *c_str() { p[((Rep *)p - 1)->len] = D_0072BFB4; return p; }
} __attribute__((aligned(16)));

extern "C" String string_concat(const String &a, const String &b) throw();

extern "C" s32 sound_playPlayerVoice(const Name &n)
{
    String s((const char *)&n);
    switch (D_00697F8C) {
    case 1:
        s = string_concat(String(D_00714380), s);
        break;
    case 2:
        s = string_concat(String(D_00714378), s);
        break;
    }
    return SoundEffectManager_play(D_00697D4C, Octaword_fromText(s.c_str()));
}
