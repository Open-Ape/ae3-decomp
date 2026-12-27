#include "common.h"

extern s32 snprintf(char *buf, s32 size, const char *fmt, ...);
extern char *strrchr(const char *s, s32 c);
extern char *strchr(const char *s, s32 c);
extern s32 language_getCode(void);

extern char *D_00635268;
extern char *D_0063526C;
extern char D_00635270[0x100];
extern char D_00635370[0x100];
extern s32 game_startSource;
extern char D_006CC980[];
extern char D_006CC990[];
extern char D_006CC9A8[];
extern char D_006CC9B8[];
extern char D_006CC9C8[];
extern char D_006CC9E0[];

/* Keeps the path and first argument of the program and derives from the start medium where debug.sdb and exception.elf
 * lie; called by main before the game starts. */
void debugFiles_setPaths(char *a0, char *a1)
{
    char *s;
    char *p;
    char *q;
    char *t;
    char *u;
    char *src;
    char *src2;

    D_00635268 = a0;
    D_0063526C = a1;
    switch (game_startSource) {
    case 0:
        snprintf(D_00635270, 0x100, D_006CC980);
        snprintf(D_00635370, 0x100, D_006CC990);
        break;
    case 1:
        snprintf(D_00635270, 0x100, D_006CC9C8, language_getCode());
        snprintf(D_00635370, 0x100, D_006CC9E0, language_getCode());
        break;
    case 2:
        p = strchr(a0, ',');
        if (p != NULL) {
            p++;
            s = D_00635270;
            snprintf(s, 0x100, p);
            q = strrchr(s, '/');
            t = q ? q + 1 : D_00635270;
            D_00635270[0xFF] = 0;
            q = t;
            src = D_006CC9A8;
            if (*src) {
                do {
                    *q++ = *src++;
                    if (D_00635270[0xFF]) {
                        D_00635270[0] = 0;
                        break;
                    }
                } while (*src);
            }
            u = D_00635370;
            snprintf(u, 0x100, p);
            q = strrchr(u, '/');
            D_00635370[0xFF] = 0;
            if (q != NULL) {
                u = q + 1;
            }
            q = u;
            src2 = D_006CC9B8;
            if (*src2) {
                do {
                    *q++ = *src2++;
                    if (D_00635370[0xFF]) {
                        D_00635370[0] = 0;
                        break;
                    }
                } while (*src2);
            }
        } else {
            D_00635270[0] = 0;
            D_00635370[0] = 0;
        }
        break;
    }
}
