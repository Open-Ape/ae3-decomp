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
s32 CinemaDebug_isLocked(s32);
void gameProgress_catchAllMonkeys();
Table *getGameValues();
void Variables_setNumber(Table *, Name, s32);
Name Variables_getText(Table *, Name);
void Variables_setText(Table *, Name, Name);
Name Octaword_fromText(const char *);
u32 strlen(const Name &);
extern s32 D_006A5AB4;
extern s32 pads_states;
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
    Variables_setNumber(table, key, on);
}

/* With the four pad buttons held together: sets the cinema phase, names an unnamed player and marks every listed
   "conte" entry. */
extern "C" void cinemaTitle_checkUnlockAllButtons()
{
    if (CinemaDebug_isLocked(D_006A5AB4))
        return;
    s32 pad = pads_states;
    if (Held(pad, 0x400) & Held(pad, 0x2000) & Held(pad, 0x800) & Held(pad, 0x4000)) {
        Table *table = getGameValues();
        Variables_setNumber(table, D_006C6AD0, CINEMA_PHASE);
        if (strlen(Variables_getText(getGameValues(), D_006C6AF0)) == 0) {
            table = getGameValues();
            Variables_setText(table, D_006C6B10, Octaword_fromText(DEFAULT_NAME));
        }
        gameProgress_catchAllMonkeys();
        SetFlag(getGameValues(), D_006C6B30);
        SetFlag(getGameValues(), D_006C6B50);
        SetFlag(getGameValues(), D_006C6B70);
        SetFlag(getGameValues(), D_006C6B90);
        SetFlag(getGameValues(), D_006C6BB0);
        SetFlag(getGameValues(), D_006C6BD0);
        SetFlag(getGameValues(), D_006C6BF0);
        SetFlag(getGameValues(), D_006C6C10);
        SetFlag(getGameValues(), D_006C6C30);
        SetFlag(getGameValues(), D_006C6C50);
        SetFlag(getGameValues(), D_006C6C70);
        SetFlag(getGameValues(), D_006C6C90);
        SetFlag(getGameValues(), D_006C6CB0);
        SetFlag(getGameValues(), D_006C6CD0);
        SetFlag(getGameValues(), D_006C6CF0);
        SetFlag(getGameValues(), D_006C6D10);
        SetFlag(getGameValues(), D_006C6D30);
        SetFlag(getGameValues(), D_006C6D50);
        SetFlag(getGameValues(), D_006C6D70);
        SetFlag(getGameValues(), D_006C6D70_20);
        SetFlag(getGameValues(), D_006C6D70_40);
    }
}
