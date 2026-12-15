/* Restart into another executable: forward the program arguments plus the formatted mode argument. */
#include "common.h"

extern s32 D_006354CC;
extern char D_006DFAA0[];
extern s32 D_00647928;
extern char **D_0064792C;
extern char *D_00647920;
extern char *D_00635268;

void func_00208734(void);
s32 snprintf(char *dst, u32 n, const char *fmt, ...);
void *memcpy(void *dst, const void *src, u32 n);
void LoadExecPS2(const char *path, s32 argc, char **argv);

void func_0020897C(void)
{
    char buf[0x10];

    func_00208734();
    snprintf(buf, 3, D_006DFAA0, D_006354CC);
    {
        char *args[D_00647928 + 1];
        memcpy(args, D_0064792C + 1, (D_00647928 - 1) * 4);
        args[D_00647928] = D_00647920;
        args[D_00647928 - 1] = buf;
        LoadExecPS2(D_00635268, D_00647928 + 1, args);
    }
}
