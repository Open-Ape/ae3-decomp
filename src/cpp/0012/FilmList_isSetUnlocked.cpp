#include "common.h"

/* Two quadwords holding a name of up to 31 characters. The quadwords form an array: two separate members give another
 * store order. */
struct Name {
    u128 word[2];
    Name() {}
    Name(const Name &other) {
        word[0] = other.word[0];
        word[1] = other.word[1];
    }
};

extern "C" {
extern const Name D_006C76C0;
extern const Name D_006C76E0;
extern const Name D_006C7700;
extern const Name D_006C7720;
extern const Name D_006C7740;
extern const Name D_006C7760;
extern const Name D_006C7780;
extern const Name D_006C77A0;
extern const Name D_006C77C0;
extern const Name D_006C77E0;
extern const Name D_006C7800;
extern const Name D_006C7820;
extern const Name D_006C7840;
extern const Name D_006C7860;
extern const Name D_006C7880;
extern const Name D_006C78A0;
extern const Name D_006C78C0;
extern const Name D_006C78E0;
extern const Name D_006C7900;
extern const Name D_006C7920;
extern const Name D_006C7940;
extern const Name D_006C7960;

void *getGameValues();
s32 Variables_getNumber(void *, const Name &);
u8 FilmList_isSetUnlocked(void *, s32);
}

/* Reads the saved value of one content key as a byte. The key table is filled in on the first call. */
u8 FilmList_isSetUnlocked(void *, s32 content) {
    static Name keys[22] = {
        D_006C76C0, D_006C76E0, D_006C7700, D_006C7720,
        D_006C7740, D_006C7760, D_006C7780, D_006C77A0,
        D_006C77C0, D_006C77E0, D_006C7800, D_006C7820,
        D_006C7840, D_006C7860, D_006C7880, D_006C78A0,
        D_006C78C0, D_006C78E0, D_006C7900, D_006C7920,
        D_006C7940, D_006C7960,
    };

    return Variables_getNumber(getGameValues(), keys[content]);
}
