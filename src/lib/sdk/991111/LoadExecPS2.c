#include "common.h"

extern char *D_006A1BB8;
char *SetArg(const char *filename, s32 argc, char **argv);
void TerminateLibrary(void);
void _LoadExecPS2(char *, s32, char *);

void LoadExecPS2(const char *filename, s32 argc, char **argv)
{
    char *p = SetArg(filename, argc, argv);

    TerminateLibrary();
    _LoadExecPS2(p, argc, D_006A1BB8 + 4);
}
