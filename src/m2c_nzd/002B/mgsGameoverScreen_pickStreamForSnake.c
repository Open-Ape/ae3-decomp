#include "common.h"

typedef struct MTState MTState;
extern MTState gameRandom;
extern char D_006931D8[];
extern const char *D_006931F8[];
u32 Random_next(MTState *);
char *strcpy(char *, const char *);

/* Chooses at random one of three sound streams for the game over screen when the Snake character of the area, not the
 * player, takes a deadly hit. */
char *mgsGameoverScreen_pickStreamForSnake(void)
{
    u32 index = (Random_next(&gameRandom) >> 8) % 3;
    return strcpy(D_006931D8, D_006931F8[index]);
}
