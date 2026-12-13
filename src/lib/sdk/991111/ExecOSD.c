#include "common.h"

extern char D_0072B960[];
extern char *D_006A1BB8;
char *SetArg(const char *filename, s32 argc, char **argv);
void func_00440198(void);
void func_00435F00(s32 argc, char *args);

void ExecOSD(s32 argc, char **argv)
{
    SetArg(D_0072B960, argc, argv);
    func_00440198();
    func_00435F00(argc, D_006A1BB8 + 4);
}
