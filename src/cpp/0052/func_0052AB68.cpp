#include "common.h"
#include "m2c_ee_packed.h"

/* Update of a menu state. Once the menu is closing, the name it holds selects the next state: a movie, a real-time
   demo, or the travel to the player's gallery or theater. Names are guesses from the strings and callees. */
struct Name {
    s128 low;
    s128 high;
};

extern "C" {
extern const Name D_006F1340; /* "mpegdemo_" */
extern const Name D_006F1360; /* "strdemo_" */
extern const Name D_006F1380; /* "travel_a" */
extern const char D_006F13A0[]; /* "player_gallery" */
extern const char D_006F13B0[]; /* "player_theater" */

void func_0026CC30();
void func_0052C58C(void *menu);
void func_00288798();
void func_002402CC();
void func_0026CBC4();
void func_00202CD4();
s32 func_0044BDD8(s128 value, s128 pattern);
Name Octaword_fromText(const char *text);
s32 func_0029BA28(Name *name);
void *func_0021AEC0(const Name &name, s32, s32);
void *func_0022D2B4(const Name &name, bool);
void *func_0020C3F8(const Name &kind, const Name &name);
}

/* matching device: pceqb compares each byte with the zero register. */
static inline s128 zeroBytes(s128 value) {
    s128 mask;
    __asm__("pceqb %0,%1,$0" : "=r"(mask) : "r"(value));
    return mask;
}

/* Compares only the bytes that are set in the pattern. */
static inline s32 matchesLow(s128 value, s128 pattern) {
    s128 mask = zeroBytes(zeroBytes(pattern));
    s128 kept = (s128)__builtin_mips5900_pand((m2c_ee_v2di)value, (m2c_ee_v2di)mask);
    s128 same;
    s32 result;

    /* matching device: the word compare and its reduction to one flag as three statements; they set the register
       order of the compare. */
    __asm__("pceqw %0,%1,%2" : "=r"(same) : "r"(kept), "r"(pattern));
    __asm__("ppach %0,$0,%1" : "=r"(same) : "r"(same));
    __asm__("not %0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(same));
    return result;
}

struct MenuState {
    u8 pad0[0x10];
    u8 menu[0x110];
    u8 closing;
    u8 pad121[0xBF];
    Name name;
    u8 pad200[0x10];
    Name entry;

    bool startsWith(const Name &prefix) const {
        return matchesLow(name.low, prefix.low) && func_0044BDD8(name.high, prefix.high);
    }
    const char *text(s32 start) const { return (const char *)&name + start; }
};

extern "C" void *func_0052AB68(MenuState *self) {
    func_0026CC30();
    func_0052C58C(self->menu);
    func_00288798();
    func_002402CC();
    func_0026CBC4();
    func_00202CD4();
    if (!self->closing) {
        return NULL;
    }

    if (self->startsWith(Name(D_006F1340))) {
        return func_0021AEC0(Octaword_fromText(self->text(9)), 1, 0);
    }
    if (self->startsWith(Name(D_006F1360))) {
        return func_0022D2B4(Octaword_fromText(self->text(8)), true);
    }

    Name stage = Octaword_fromText(D_006F13A0);
    if (func_0029BA28(&self->entry)) {
        stage = Octaword_fromText(D_006F13B0);
    }
    return func_0020C3F8(Name(D_006F1380), stage);
}
