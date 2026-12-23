#include "common.h"

#ifdef VERSION_SCES_53642
#define CINEMA_PHASE 1
#define DEFAULT_NAME "abc"
#elif defined(VERSION_SCPS_15096)
#define CINEMA_PHASE 2
/* "Jannu Daruku" (Jeanne d'Arc) in hiragana. */
#define DEFAULT_NAME "\xe3\x81\x98\xe3\x82\x83\xe3\x82\x93\xe3\x81\xac\xe3\x81\xa0\xe3\x82\x8b\xe3\x81\x8f"
#else
#define CINEMA_PHASE 2
#define DEFAULT_NAME "a"
#endif

struct Name {
    s128 lo, hi;
    Name(const Name &o) : lo(o.lo), hi(o.hi) {}
};
struct Table;

extern "C" {
s32 func_00126F94(s32);
void func_00237728();
Table *func_002716BC();
void func_00371424(Table *, Name, s32);
Name func_003714A0(Table *, Name);
void func_003714F4(Table *, Name, Name);
Name Octaword_fromText(const char *);
u32 strlen(const Name &);
extern s32 D_006A5AB4;
extern s32 D_006496F8;
extern const Name D_006C6AD0, D_006C6AF0, D_006C6B10, D_006C6B30;
extern const Name D_006C6B50, D_006C6B70, D_006C6B90, D_006C6BB0;
extern const Name D_006C6BD0, D_006C6BF0, D_006C6C10, D_006C6C30;
extern const Name D_006C6C50, D_006C6C70, D_006C6C90, D_006C6CB0;
extern const Name D_006C6CD0, D_006C6CF0, D_006C6D10, D_006C6D30;
extern const Name D_006C6D50, D_006C6D70;
/* The two keys after D_006C6D70 (0x006C6D90 and 0x006C6DB0 in NTSC-U), named by offset because the PAL data map has
   a gap there. */
extern const Name D_006C6D70_20 asm("D_006C6D70+0x20");
extern const Name D_006C6D70_40 asm("D_006C6D70+0x40");
}

static inline bool Held(s32 pad, s32 button) { return (pad & button) != 0; }

static inline void SetFlag(Table *table, const Name &key)
{
    /* matching device: register pin, so the flag value is loaded before the key address. */
    register s32 on asm("a2") = 1;
    func_00371424(table, key, on);
}

/* With the four pad buttons held together: sets the cinema phase, names an unnamed player and marks every listed
   "conte" entry. */
extern "C" void func_0012C010()
{
    if (func_00126F94(D_006A5AB4))
        return;
    s32 pad = D_006496F8;
    if (Held(pad, 0x400) & Held(pad, 0x2000) & Held(pad, 0x800) & Held(pad, 0x4000)) {
        Table *table = func_002716BC();
        func_00371424(table, D_006C6AD0, CINEMA_PHASE);
        if (strlen(func_003714A0(func_002716BC(), D_006C6AF0)) == 0) {
            table = func_002716BC();
            func_003714F4(table, D_006C6B10, Octaword_fromText(DEFAULT_NAME));
        }
        func_00237728();
        SetFlag(func_002716BC(), D_006C6B30);
        SetFlag(func_002716BC(), D_006C6B50);
        SetFlag(func_002716BC(), D_006C6B70);
        SetFlag(func_002716BC(), D_006C6B90);
        SetFlag(func_002716BC(), D_006C6BB0);
        SetFlag(func_002716BC(), D_006C6BD0);
        SetFlag(func_002716BC(), D_006C6BF0);
        SetFlag(func_002716BC(), D_006C6C10);
        SetFlag(func_002716BC(), D_006C6C30);
        SetFlag(func_002716BC(), D_006C6C50);
        SetFlag(func_002716BC(), D_006C6C70);
        SetFlag(func_002716BC(), D_006C6C90);
        SetFlag(func_002716BC(), D_006C6CB0);
        SetFlag(func_002716BC(), D_006C6CD0);
        SetFlag(func_002716BC(), D_006C6CF0);
        SetFlag(func_002716BC(), D_006C6D10);
        SetFlag(func_002716BC(), D_006C6D30);
        SetFlag(func_002716BC(), D_006C6D50);
        SetFlag(func_002716BC(), D_006C6D70);
        SetFlag(func_002716BC(), D_006C6D70_20);
        SetFlag(func_002716BC(), D_006C6D70_40);
    }
}
