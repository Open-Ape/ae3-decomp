#include "common.h"

extern char execName[] __asm__("D_0072B960");
extern char *execArgs __asm__("D_006A1BB8");
char *SetArg(const char *, int, char **);
void TerminateLibrary(void);
int _ExecPS2(void *, void *, int, char *);

int ExecPS2(void *entry, void *gp, int argc, char **argv)
{
    SetArg(execName, argc, argv);
    TerminateLibrary();
    return _ExecPS2(entry, gp, argc, execArgs + 4);
}
