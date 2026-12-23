#include "common.h"

s32 _sceCallCode(const char *path, s32 code);

s32 sceRemove(const char *path)
{
    return _sceCallCode(path, 6);
}

s32 sceRmdir(const char *path)
{
    return _sceCallCode(path, 8);
}

s32 sceDelDrv(const char *path)
{
    return _sceCallCode(path, 16);
}

s32 sceChdir(const char *path)
{
    return _sceCallCode(path, 18);
}

s32 sceUmount(const char *path)
{
    return _sceCallCode(path, 21);
}
