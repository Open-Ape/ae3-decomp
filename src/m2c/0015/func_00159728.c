#include "common.h"

extern s32 func_0042BDA0(char *buf, s32 size, const char *fmt, ...);
extern char *func_0042D4C0(const char *s, s32 c);
extern char *strchr(const char *s, s32 c);
extern s32 func_00159C20(void);

extern char *D_00635268;
extern char *D_0063526C;
extern char D_00635270[0x100];
extern char D_00635370[0x100];
extern s32 D_00635474;
extern char D_006CC980[];
extern char D_006CC990[];
extern char D_006CC9A8[];
extern char D_006CC9B8[];
extern char D_006CC9C8[];
extern char D_006CC9E0[];

void func_00159728(char *a0, char *a1)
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
    switch (D_00635474) {
    case 0:
        func_0042BDA0(D_00635270, 0x100, D_006CC980);
        func_0042BDA0(D_00635370, 0x100, D_006CC990);
        break;
    case 1:
        func_0042BDA0(D_00635270, 0x100, D_006CC9C8, func_00159C20());
        func_0042BDA0(D_00635370, 0x100, D_006CC9E0, func_00159C20());
        break;
    case 2:
        p = strchr(a0, ',');
        if (p != NULL) {
            p++;
            s = D_00635270;
            func_0042BDA0(s, 0x100, p);
            q = func_0042D4C0(s, '/');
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
            func_0042BDA0(u, 0x100, p);
            q = func_0042D4C0(u, '/');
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
