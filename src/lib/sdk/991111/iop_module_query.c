#include "common.h"

typedef struct {
    u32 data[9];
    void *serve;
} ClientData;

typedef struct {
    void *addr;
    s32 arg_len;
    char path[252];
    char args[252];
} LfRpcData;

extern s32 _lf_bind();
extern s32 func_0043E3E0();
extern s32 sceSifCallRpc(ClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
extern char *strncpy(char *, const char *, u32);

extern LfRpcData D_0076D980;
extern ClientData D_0076DB80;

s32 sceSifUnloadModule(s32 id)
{
    if (_lf_bind() < 0)
        return -0x10000;
    if (func_0043E3E0())
        return -0x10004;
    D_0076D980.addr = (void *)id;
    if (sceSifCallRpc(&D_0076DB80, 8, 0, &D_0076D980, 4, &D_0076D980, 4, 0, 0) < 0)
        return -0x10001;
    return (s32)D_0076D980.addr;
}

s32 sceSifSearchModuleByName(const char *name)
{
    if (_lf_bind() < 0)
        return -0x10000;
    if (func_0043E3E0())
        return -0x10004;
    strncpy(D_0076D980.path, name, sizeof(D_0076D980.path));
    D_0076D980.path[251] = 0;
    if (sceSifCallRpc(&D_0076DB80, 9, 0, &D_0076D980, 512, &D_0076D980, 4, 0, 0) < 0)
        return -0x10001;
    return (s32)D_0076D980.addr;
}

s32 sceSifSearchModuleByAddress(void *address)
{
    if (_lf_bind() < 0)
        return -0x10000;
    if (func_0043E3E0())
        return -0x10004;
    D_0076D980.addr = address;
    if (sceSifCallRpc(&D_0076DB80, 10, 0, &D_0076D980, 4, &D_0076D980, 4, 0, 0) < 0)
        return -0x10001;
    return (s32)D_0076D980.addr;
}
