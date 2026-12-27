#include "common.h"

int strcmp(const char *, const char *);
extern const char D_006EBCC0[];
extern const char D_006EBCC8[];
extern const char D_006EBCD0[];
extern const char D_006EBCD8[];
extern const char D_006EBCE0[];
extern const char D_006EBCE8[];
extern const char D_006EBCF0[];

/* Turns the Japanese word for the colour of the trousers into a number: black 0, blue 1, light blue 2, green 3, red 4,
 * white 5, yellow 6, otherwise 7. */
int MonkeyMapReader_getTrousers(void *owner, const char *key)
{
    if (!strcmp(key, D_006EBCC0))
        return 0;
    if (!strcmp(key, D_006EBCC8))
        return 1;
    if (!strcmp(key, D_006EBCD0))
        return 2;
    if (!strcmp(key, D_006EBCD8))
        return 3;
    if (!strcmp(key, D_006EBCE0))
        return 4;
    if (!strcmp(key, D_006EBCE8))
        return 5;
    if (!strcmp(key, D_006EBCF0))
        return 6;
    return 7;
}
