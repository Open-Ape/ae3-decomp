#include "common.h"

typedef struct { u32 entry, gp; } ExecInfo;
extern const char defaultSection[] __asm__("D_0072B888");
int _sceSifLoadModule(const char *path, int argLen, const char *args, int *result, int command);
int _sceSifLoadElfPart(const char *path, const char *section, ExecInfo *exec, int command);

int func_0043ED00(const char *path, int argLen, const char *args, int *result)
{
    return _sceSifLoadModule(path, argLen, args, result, 0);
}

int func_0043EE28(const char *path, const char *section, ExecInfo *exec)
{
    return _sceSifLoadElfPart(path, section, exec, 1);
}

int func_0043EE48(const char *path, ExecInfo *exec)
{
    return _sceSifLoadElfPart(path, defaultSection, exec, 1);
}
