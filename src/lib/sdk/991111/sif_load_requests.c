#include "common.h"

typedef struct { u32 entry, gp; } ExecInfo;
extern const char defaultSection[] __asm__("D_0072B888");
int _sceSifLoadModule(const char *path, int argLen, const char *args, int *result, int command);
int _sceSifLoadElfPart(const char *path, const char *section, ExecInfo *exec, int command);

int sceSifLoadStartModule(const char *path, int argLen, const char *args, int *result)
{
    return _sceSifLoadModule(path, argLen, args, result, 0);
}

int sceSifLoadElfPart(const char *path, const char *section, ExecInfo *exec)
{
    return _sceSifLoadElfPart(path, section, exec, 1);
}

int sceSifLoadElf(const char *path, ExecInfo *exec)
{
    return _sceSifLoadElfPart(path, defaultSection, exec, 1);
}
