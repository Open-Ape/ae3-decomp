#include "common.h"

extern char D_0072B960[];
extern char *D_006A1BB8;
char *SetArg(const char *filename, s32 argc, char **argv);
void TerminateLibrary(void);
void _ExecOSD(s32 argc, char *args);

void ExecOSD(s32 argc, char **argv)
{
    SetArg(D_0072B960, argc, argv);
    TerminateLibrary();
    _ExecOSD(argc, D_006A1BB8 + 4);
}
