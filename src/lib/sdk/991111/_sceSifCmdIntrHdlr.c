#include "common.h"

typedef struct {
    u32 psize : 8;
    u32 dsize : 24;
    void *dest;
    s32 cid;
    u32 opt;
} SifCmdHeader;

typedef struct {
    void (*func)(void *, void *);
    void *harg;
    void *gp;
} SifCmdHandlerData;

typedef struct {
    void *pktbuf;
    void *unused;
    void *iopbuf;
    SifCmdHandlerData *sys_cmd_handlers;
    s32 nr_sys_handlers;
    SifCmdHandlerData *usr_cmd_handlers;
    s32 nr_usr_handlers;
} SifCmdData;

extern SifCmdData D_0076A518;

s32 isceSifSetDChain(void);

static inline void *set_gp(void *gp) {
    void *old;
    __asm__ volatile("move %0,$gp\n\tmove $gp,%1" : "=&r"(old) : "r"(gp) : "memory");
    return old;
}

s32 _sceSifCmdIntrHdlr(void)
{
    u128 packet[7];
    SifCmdData *cd = &D_0076A518;
    volatile SifCmdHeader *header;
    volatile SifCmdHeader *vh;
    u128 *src;
    u128 *dst; /* also carries the handler gp value (one variable reused) */
    s32 size;
    s32 i;
    void (*func)(void *, void *);
    void *old;

    header = (volatile SifCmdHeader *)cd->pktbuf;
    size = header->psize;
    if (size == 0)
        return 0;
    size = (size + 15) / 16;
    header->psize = 0;
    src = (u128 *)header;
    if (size > 0) {
        dst = packet;
        i = size;
        do {
            *dst++ = *src++;
        } while (--i);
    }

    isceSifSetDChain();

    vh = (volatile SifCmdHeader *)packet;
    if (vh->cid < 0) {
        size = vh->cid & 0x7FFFFFFF;
        if (size < cd->nr_sys_handlers) {
            func = cd->sys_cmd_handlers[size].func;
            if (func != NULL) {
                dst = (u128 *)cd->sys_cmd_handlers[size].gp;
                old = set_gp((void *)dst);
                func(packet, cd->sys_cmd_handlers[size].harg);
                set_gp(old);
            }
        }
    } else {
        size = vh->cid;
        if (size < cd->nr_usr_handlers) {
            func = cd->usr_cmd_handlers[size].func;
            if (func != NULL) {
                dst = (u128 *)cd->usr_cmd_handlers[size].gp;
                old = set_gp((void *)dst);
                func(packet, cd->usr_cmd_handlers[size].harg);
                set_gp(old);
            }
        }
    }
    __asm__ volatile("sync.l; ei");
    return 0;
}
