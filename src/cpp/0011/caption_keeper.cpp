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
void *MemoryManager_allocate(u32 size, const char *name, const char *function);
void MemoryManager_free(void *);
s32 SHandle_isAlive(s32 handle); /* does the object still exist? The answer is in the low byte. */
void *SHandle_h2p(s32 handle);
void CTask_kill(void *);
}

captionKeeper::captionKeeper()
{
    captions = (Caption *)MemoryManager_allocate(CAPTIONS * sizeof(Caption), D_006C4068, D_006C4048);
}

captionKeeper::~captionKeeper()
{
    if (SHandle_isAlive(D_006318A8) & 0xFF)
        CTask_kill(SHandle_h2p(D_006318A8));
    MemoryManager_free(captions);
}
