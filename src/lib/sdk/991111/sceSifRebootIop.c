#include "common.h"

extern char D_0072B890[];
extern char D_0072B8A0[];

void scePrintf(const char *, ...);
s32 sceSifInitRpc(s32);
s32 sceSifExitRpc(void);
s32 sceSifResetIop(const char *, s32);

s32 sceSifRebootIop(const char *img) {
    char param_str[80];
    const char *s = D_0072B890;
    const char *p = img;
    char *d;
    char c;

    while (*p) {
        p++;
    }
    if ((u32)(p + 11 - img) > 80) {
        scePrintf(D_0072B8A0, img);
        return 0;
    }
    sceSifInitRpc(0);
    sceSifExitRpc();
    d = param_str;
    while ((c = *s) != 0) {
        *d++ = *s++;
    }
    while ((c = *img) != 0) {
        *d++ = *img++;
    }
    *d = 0;
    return sceSifResetIop(param_str, 0);
}
