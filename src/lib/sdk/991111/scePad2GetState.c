#include "common.h"

typedef unsigned long u_long __attribute__((mode(DI)));

typedef union {
    struct {
        u_long a : 14;
        u_long b : 2;
        u_long c : 8;
        u_long d : 8;
    } bits;
    s32 word;
} Pad2Cmd;

typedef struct {
    u8 state;
    u8 pad1[3];
    s32 linked;
} Pad2Dma;

typedef struct {
    s32 unk0;
    s32 linked;
    u8 pad[0x334 - 8];
} Pad2Port;

extern Pad2Port D_007525D0[];

s32 scePad2LinkDriver(s32 port);
s32 scePad2CheckDma(s32 port);
Pad2Dma *scePad2GetSide2(s32 port);
s32 sceDbcReceiveData(s32 port, s32 cmd, s32 *resp, u8 *state);
s32 scePad2InitDmaDBuff(s32 port);

s32 scePad2GetState(s32 port)
{
    u8 state;
    s32 resp;
    Pad2Cmd cmd;
    Pad2Dma *p;

    if (D_007525D0[port].linked == 0) {
        if (scePad2LinkDriver(port) < 0) {
            return 0;
        }
    }
    if (scePad2CheckDma(port) != 0) {
        p = scePad2GetSide2(port);
        if (p->linked == 0 && scePad2LinkDriver(port) < 0) {
            goto fail;
        }
        state = p->state;
        goto done;
    }
    cmd.bits.a = 12;
    cmd.bits.b = 2;
    cmd.bits.c = 1;
    cmd.bits.d = 1;
    if (sceDbcReceiveData(port, cmd.word, &resp, &state) >= 0) {
        goto done;
    }
fail:
    D_007525D0[port].linked = 0;
    scePad2InitDmaDBuff(port);
    return 0;
done:
    return state;
}
