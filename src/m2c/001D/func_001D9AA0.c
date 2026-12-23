#include "common.h"

extern s32 D_00635474;
extern s32 D_0063F6E0;
extern char D_00734070[];
extern char D_006DB2F0[];
extern char D_006DB2F8[];

s32 sceSifExitRpc(void);
s32 func_001D9640(char *, char *);
s32 sceCdInit(s32);
s32 LoadExecPS2(const char *, s32, char **);

static inline s32 getMode(void) { return D_00635474; }

s32 func_001D9AA0(void (*fn)(s32)) {
    char *argv[3];
    char buf1[16];
    char buf2[16];

    if (getMode() == 2 || getMode() == 1) {
        sceSifExitRpc();
        if (fn != 0) {
            if (D_0063F6E0 != 0) {
                func_001D9640(buf1, (char *)fn);
                func_001D9640(buf2, D_00734070);
                argv[0] = D_006DB2F0;
                argv[1] = buf1;
                argv[2] = buf2;
            } else {
                fn(0);
            }
        } else {
            sceCdInit(5);
            LoadExecPS2(D_006DB2F8, 0, 0);
        }
    }
    return 1;
}
