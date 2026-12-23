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
extern s32 _lf_version();
extern s32 sceSifCallRpc(ClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
extern void *memcpy(void *, const void *, u32);

extern LfRpcData D_0076D980;
extern ClientData D_0076DB80;

s32 _sceSifLoadModuleBuffer(void *ptr, s32 arg_len, const char *args, s32 *modres) {
    if (_lf_bind() < 0) {
        return -0x10000;
    }
    if (_lf_version() != 0) {
        return -0x10004;
    }
    D_0076D980.addr = ptr;
    if (args != NULL) {
        if (arg_len > 252) {
            memcpy(D_0076D980.args, args, 252);
            D_0076D980.arg_len = 252;
        } else {
            memcpy(D_0076D980.args, args, arg_len);
            D_0076D980.arg_len = arg_len;
        }
    } else {
        D_0076D980.arg_len = 0;
    }
    if (sceSifCallRpc(&D_0076DB80, 6, 0, &D_0076D980, 0x200, &D_0076D980, 8, 0, 0) < 0) {
        return -0x10001;
    }
    *modres = D_0076D980.arg_len;
    return (s32)D_0076D980.addr;
}
