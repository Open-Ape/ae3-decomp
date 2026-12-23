#include "common.h"

typedef void (*SifCmdHandler)(void *, void *);

typedef struct SifCmdHandlerData {
    SifCmdHandler func;
    void *data;
    s32 unk8;
} SifCmdHandlerData;

typedef struct SifCmdData {
    void *pktbuf;
    void *cmdbuf;
    void *iopbuf;
    SifCmdHandlerData *sys_cmd_handlers;
    u32 nr_sys_handlers;
    SifCmdHandlerData *usr_cmd_handlers;
    u32 nr_usr_handlers;
    s32 *sregs;
} SifCmdData;

typedef struct SifCmdPacket {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    void *buf;
} SifCmdPacket;

extern s32 D_006A1790;
extern u8 D_0076A440[];
extern u8 D_0076A4C0[];
extern SifCmdPacket D_0076A500;
extern s32 D_0076A514;
extern SifCmdData D_0076A518;
extern SifCmdHandlerData D_0076A540[32];
extern s32 D_0076A6C0[32];

void DIntr(void);
void EIntr(void);
void FlushCache(s32);
void sceSifSetDChain(void);
s32 AddDmacHandler(s32, void *, s32);
s32 EnableDmac(s32);
u32 sceSifGetReg(u32);
u32 sceSifSetReg(u32, u32);
s32 sceSifSendCmd(u32, void *, s32, void *, void *, s32);
void _change_addr(void *, void *);
void _set_sreg(void *, void *);
void _sceSifCmdIntrHdlr(void);

void sceSifInitCmd(void) {
    s32 i;

    DIntr();
    if (D_006A1790 != 0) {
        EIntr();
        return;
    }
    D_006A1790 = 1;
    D_0076A518.pktbuf = (void *)((u32)D_0076A440 | 0x20000000);
    D_0076A518.cmdbuf = (void *)((u32)D_0076A4C0 | 0x20000000);
    D_0076A518.iopbuf = 0;
    D_0076A518.sys_cmd_handlers = D_0076A540;
    D_0076A518.nr_sys_handlers = 32;
    D_0076A518.usr_cmd_handlers = 0;
    D_0076A518.nr_usr_handlers = 0;
    D_0076A518.sregs = D_0076A6C0;
    for (i = 0; i < 32; i++) {
        D_0076A540[i].func = 0;
        D_0076A540[i].data = 0;
    }
    for (i = 0; i < 32; i++) {
        D_0076A6C0[i] = 0;
    }
    D_0076A540[0].func = _change_addr;
    D_0076A540[0].data = &D_0076A518;
    D_0076A540[1].func = _set_sreg;
    D_0076A540[1].data = &D_0076A518;
    EIntr();
    FlushCache(0);
    if (*(volatile u32 *)0x1000E010 & 0x20) {
        *(volatile u32 *)0x1000E010 = 0x20;
    }
    if (!(*(volatile u32 *)0x1000C000 & 0x100)) {
        sceSifSetDChain();
    }
    D_0076A514 = AddDmacHandler(5, _sceSifCmdIntrHdlr, 0);
    EnableDmac(5);
    D_0076A518.iopbuf = (void *)sceSifGetReg(0x80000000);
    if (D_0076A518.iopbuf != 0) {
        D_0076A500.buf = D_0076A440;
        sceSifSendCmd(0x80000000, &D_0076A500, 0x14, 0, 0, 0);
        return;
    }
    while (!(sceSifGetReg(4) & 0x20000)) {
    }
    D_0076A518.iopbuf = (void *)sceSifGetReg(2);
    sceSifSetReg(0x80000000, (u32)D_0076A518.iopbuf);
    sceSifSetReg(0x80000001, (u32)&D_0076A518);
    D_0076A500.buf = D_0076A440;
    D_0076A500.unkC = 0;
    sceSifSendCmd(0x80000002, &D_0076A500, 0x14, 0, 0, 0);
}
