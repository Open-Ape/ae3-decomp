#include "common.h"

typedef struct MTState MTState;
extern MTState gameRandom;
extern char D_006931D8[];
extern const char *D_006931F8[];
u32 Random_next(MTState *);
char *strcpy(char *, const char *);

/* Chooses at random which of nine sound streams the game over screen will play; called when the player dies. */
char *mgsGameoverScreen_pickStream(void)
{
    u32 index = (Random_next(&gameRandom) >> 8) % 9;
    return strcpy(D_006931D8, D_006931F8[index]);
}
