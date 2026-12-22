/* Restart into another executable: forward the program arguments plus the formatted mode argument. */
#include "common.h"

#ifdef VERSION_SCPS_15096
extern char D_JP_006BD4A0[];
extern s32 D_00647920;
extern const char *D_00635260;

void func_003647B8(void);
void func_003626D8(void);
void func_003631CC(void);
void sceGsSyncV(s32);
void func_0026EAE8(void);
void func_00438BC0(void);
#else
extern s32 D_006354CC;
extern char D_006DFAA0[];
extern s32 D_00647928;
extern char **D_0064792C;
extern char *D_00647920;
extern char *D_00635268;

void func_00208734(void);
#endif
s32 snprintf(char *dst, u32 n, const char *fmt, ...);
void *memcpy(void *dst, const void *src, u32 n);
void LoadExecPS2(const char *path, s32 argc, char **argv);

void func_0020897C(void)
{
#ifdef VERSION_SCPS_15096
    char *args[1];

    func_003647B8();
    func_003626D8();
    func_003631CC();
    sceGsSyncV(0);
    sceGsSyncV(0);
    func_0026EAE8();
    func_00438BC0();
    if (D_00647920 < 0) {
        LoadExecPS2(D_00635260, 0, NULL);
    } else {
        const char *path = D_00635260;
        D_JP_006BD4A0[0] = D_00647920 + '0';
        args[0] = D_JP_006BD4A0;
        LoadExecPS2(path, 1, args);
    }
#else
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
#endif
}
