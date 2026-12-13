#include "common.h"

s32 _sceCallCode(const char *path, s32 code);

s32 func_0043C100(const char *path)
{
    return _sceCallCode(path, 6);
}

s32 func_0043C2D8(const char *path)
{
    return _sceCallCode(path, 8);
}

s32 func_0043C6A8(const char *path)
{
    return _sceCallCode(path, 16);
}

s32 func_0043D060(const char *path)
{
    return _sceCallCode(path, 18);
}

s32 func_0043D4B0(const char *path)
{
    return _sceCallCode(path, 21);
}
