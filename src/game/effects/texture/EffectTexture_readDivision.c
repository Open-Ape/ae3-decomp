/* A function of texture.cpp in a file of its own: it does not match next to the others yet. */
#include "common.h"

extern char *strstr(const char *, const char *);
extern s32 strlen(const char *);

/* The part of EffectTexture (game/effects/texture.h, for C++) that is used here. */
typedef struct EffectTexture {
    u8 unknown_00[0x10];
    char name[0x24];
    s8 columns;                 /* 0x34 */
    s8 rows;
} EffectTexture;

/* Stores the number, but at least 1 and at most 9. */
/* matching device: a function of its own for the first of the two numbers, so that the two places stay apart. */
static inline void setCount(s8 *place, s32 count)
{
    /* matching device: the place is calculated before the number is limited. */
    asm("" : : "r"(place));
    s32 most = 9;
    /* matching device: the limit is loaded before the number is tested. */
    asm("" : "+r"(count) : "r"(most));
    s32 limited = count < 10 ? count : most;
    *place = count > 0 ? limited : 1;
}

/* Called when a texture is made; the second argument is not used. The name says how the picture is
 * divided: "..._UV42" has 4 pictures of an animation side by side, in 2 rows. Without such an ending nothing is set. */
void EffectTexture_readDivision(EffectTexture *self, const void *name)
{
    char *ending = strstr(self->name, "_UV");
    if (ending == NULL || strlen(ending) != 5) {
        return;
    }

    s32 columns = ending[3] - '0';
    s32 rows = ending[4] - '0';
    setCount(&self->columns, columns);

    /* The same for the rows. */
    /* matching device: the first number is stored before the second is limited. */
    asm volatile("" ::: "memory");
    s8 *place = &self->rows;
    s32 count;
    if (rows > 0) {
        /* matching device: keeps the place in its register on both ways. */
        asm("" : : "r"(place));
        /* matching device: keeps the comparison in t6 for the conditional move. */
        register s32 isDigit asm("t6") = rows < 10;
        count = 9;
        /* matching device: takes the number without a second branch. */
        asm("movn %0,%1,%2" : "+r"(count) : "r"(rows), "r"(isDigit));
    } else {
        /* matching device: the same place for the lower limit. */
        asm("" : : "r"(place));
        count = 1;
    }
    *place = count;
}
