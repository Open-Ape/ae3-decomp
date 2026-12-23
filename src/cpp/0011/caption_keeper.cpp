// captionKeeper::captionKeeper() (name from the game's own debug text at 0x006C4048): makes the list of captions of a
// cinema scene. Both copies of the constructor and of the destructor come from here. Member names are guesses.
#include "common.h"

/* A line of text and the frames between which it is shown. */
struct Caption {
    s16 start, end;
    char text[64];
};

enum { CAPTIONS = 15 };

class captionKeeper {
public:
    captionKeeper();
    ~captionKeeper();

    Caption *captions;
};

extern "C" {
extern const char D_006C4048[]; /* "captionKeeper::captionKeeper()" */
extern const char D_006C4068[]; /* "caption" */
extern s32 D_006318A8; /* handle of an object that ends with the captions */
void *func_0036EDAC(u32 size, const char *name, const char *function);
void func_0036EDE8(void *);
s32 func_0037052C(s32 handle); /* does the object still exist? The answer is in the low byte. */
void *func_003704E8(s32 handle);
void func_001F0268(void *);
}

captionKeeper::captionKeeper()
{
    captions = (Caption *)func_0036EDAC(CAPTIONS * sizeof(Caption), D_006C4068, D_006C4048);
}

captionKeeper::~captionKeeper()
{
    if (func_0037052C(D_006318A8) & 0xFF)
        func_001F0268(func_003704E8(D_006318A8));
    func_0036EDE8(captions);
}
