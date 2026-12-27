#include "common.h"

typedef struct {
    u128 a, b;
} Name;

typedef struct {
    u8 pad[8];
    void *a;
    u8 pad0C[0x28 - 0x0C];
    void *b;
} Obj;

extern const Name D_006FA1C0;
void mgsPlayStatus_setPlayTime(void *);
void mgsPlayStatus_setClearCount(void *);
void *getGameValues(void);
void *Variables_getText(Name *, void *, Name *);

/* Puts the playing time and the number of finished games into the game values before saving; also reads mgs_progress
 * without using it. */
void MGSPlayStatus_storeTimeAndClears(Obj *self) {
    Name out;
    Name name;
    void *owner;
    mgsPlayStatus_setPlayTime(self->a);
    mgsPlayStatus_setClearCount(self->b);
    owner = getGameValues();
    name = D_006FA1C0;
    Variables_getText(&out, owner, &name);
}
