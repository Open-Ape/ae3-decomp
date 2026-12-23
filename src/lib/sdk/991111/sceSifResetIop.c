#include "common.h"

typedef struct {
    u64 psize:8;
    u64 dsize:24;
    u64 dest:32;
    s32 cid;
    u32 opt;
} SifCmdHdr;

typedef struct {
    SifCmdHdr chdr;
    s32 size;
    s32 mode;
    char arg[80];
} SifCmdResetData;

typedef struct {
    u32 data;
    u32 addr;
    s32 size;
    s32 mode;
} SifDmaData;

extern SifCmdResetData D_0076DBC0;

s32 sceSifExecNotifyHandler(s32, s32);
s32 sceSifStopDma(void);
u32 sceSifGetReg(s32);
s32 sceSifSetReg(u32, u32);
s32 sceSifSetDma(SifDmaData *, s32);
s32 sceSifWriteBackDCache(void *, s32);

s32 sceSifResetIop(const char *arg, s32 mode)
{
    SifDmaData dmat;
    s32 i;
    u32 addr;

    sceSifExecNotifyHandler(0, 0);
    sceSifExecNotifyHandler(1, 0);
    sceSifStopDma();
    addr = sceSifGetReg((s32)0x80000000);
    D_0076DBC0.mode = mode;
    for (i = 0; arg[i] != 0; i++) {
        D_0076DBC0.arg[i] = arg[i];
    }
    D_0076DBC0.chdr.dest = 0;
    D_0076DBC0.size = i;
    D_0076DBC0.chdr.cid = 0x80000003;
    D_0076DBC0.chdr.dsize = 0;
    D_0076DBC0.chdr.psize = 0x68;
    dmat.data = (u32)&D_0076DBC0;
    dmat.addr = addr;
    dmat.size = 0x68;
    dmat.mode = 0x44;
    sceSifWriteBackDCache(&D_0076DBC0, 0x68);
    sceSifSetReg(4, 0x40000);
    if (sceSifSetDma(&dmat, 1) != 0) {
        sceSifSetReg(4, 0x10000);
        sceSifSetReg(4, 0x20000);
        sceSifSetReg(0x80000002, 0);
        sceSifSetReg(0x80000000, 0);
        return 1;
    }
    return 0;
}
