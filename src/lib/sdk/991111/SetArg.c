#include "common.h"

extern char *D_006A1BB8;
extern s32 D_006A2670[];
extern s32 setup_00440070(s32, s32);
extern s32 Copy_00440030(void *, const void *, s32);
extern s32 strlen(const char *);

char *SetArg(const char *filename, s32 argc, char **argv)
{
    char **q = (char **)D_006A1BB8;
    char *p = (char *)q + 0x40;
    char *ret = p;
    s32 len;
    s32 i;

    setup_00440070(D_006A2670[0], D_006A2670[1]);
    if (argc > 15) {
        argc = 15;
    }
    Copy_00440030(q++, &p, 4);
    len = strlen(filename) + 1;
    Copy_00440030(p, filename, len);
    p += len;
    for (i = 0; i < argc; i++) {
        Copy_00440030(q++, &p, 4);
        len = strlen(argv[i]) + 1;
        Copy_00440030(p, argv[i], len);
        p += len;
    }
    return ret;
}
