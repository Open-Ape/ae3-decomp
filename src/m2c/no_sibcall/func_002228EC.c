#include "common.h"

char *strncpy(char *, const char *, u32);
char *strcpy(char *, const char *);
char *strcat(char *, const char *);

extern const char D_006E4FE8[];

/* prefix followed by the four characters of a tag */
void func_002228EC(char *dst, u32 tag)
{
    char text[16];
    s32 i;
    for (i = 0; i < 16; i++) {
        text[i] = 0;
    }
    strncpy(text, (char *)&tag, 4);
    strcpy(dst, D_006E4FE8);
    strcat(dst, text);
}
