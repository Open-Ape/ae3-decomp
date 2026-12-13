#include "common.h"

extern int func_004387C8(const char *, ...);
extern const char D_00727C28[];
extern const char D_00727D08[];
extern const char D_00727D38[];
extern const char D_00727D68[];
extern const char D_00727D90[];
extern const char D_00727C58[];
extern const char D_00727C68[];
extern const char D_00727C78[];
extern const char D_00727C88[];
extern const char D_00727C98[];
extern const char D_00727CA8[];
extern const char D_00727CB8[];
extern const char D_00727CC8[];
extern const char D_00727CD8[];
extern const char D_00727CF0[];

enum {
    VIF1_DMA_CHCR = 0x10009000,
    VIF1_DMA_MADR = 0x10009010,
    VIF1_DMA_QWC  = 0x10009020,
    VIF1_DMA_TADR = 0x10009030,
    GIF_DMA_CHCR  = 0x1000a000,
    GIF_DMA_MADR  = 0x1000a010,
    GIF_DMA_QWC   = 0x1000a020,
    GIF_DMA_TADR  = 0x1000a030,
    VIF1_STAT     = 0x10003c00,
    GIF_STAT      = 0x10003020
};

static inline unsigned read_register(unsigned address)
{
    return *(volatile unsigned *)address;
}

static inline unsigned read_vu_status(void)
{
    register unsigned status __asm__("$6");
    __asm__ volatile("cfc2 %0,$vi29" : "=r"(status));
    return status;
}

/* Each diagnostic samples its register at the printf call. */
#define PRINT_REGISTER(label, address) { \
    register const unsigned *reg __asm__("$2") = (const unsigned *)(address); \
    __asm__("" : "+r"(reg)); \
    func_004387C8(label, *reg); \
}

int sceGsSyncPath(int mode)
{
    unsigned count = 0;
    int status = 0;
    register const char *message __asm__("$4");

    if (mode == 0) {
        while (read_register(VIF1_DMA_CHCR) & 0x100) {
            if (count++ > 0x1000000u)
                goto vifDmaTimeout;
        }
        while (read_register(GIF_DMA_CHCR) & 0x100) {
            if (count++ > 0x1000000u)
                goto gifDmaTimeout;
        }
        while (read_register(VIF1_STAT) & 0x1f000003) {
            if (count++ > 0x1000000u)
                goto vifTimeout;
        }
        {
            register unsigned busy __asm__("$2") = read_vu_status() & 0x100;
            while (busy) {
                if (count++ > 0x1000000u)
                    goto vuTimeout;
                busy = read_vu_status() & 0x100;
            }
        }
        while (read_register(GIF_STAT) & 0xc00) {
            if (count++ > 0x1000000u)
                goto gifTimeout;
        }
        return 0;

    vifDmaTimeout:
        message = D_00727C28;
        goto report;
    gifDmaTimeout:
        message = D_00727D08;
        goto report;
    vifTimeout:
        message = D_00727D38;
        goto report;
    vuTimeout:
        message = D_00727D68;
        goto report;
    gifTimeout:
        message = D_00727D90;

    report:
        func_004387C8(message);
        PRINT_REGISTER(D_00727C58, VIF1_DMA_CHCR);
        PRINT_REGISTER(D_00727C68, VIF1_DMA_TADR);
        PRINT_REGISTER(D_00727C78, VIF1_DMA_MADR);
        PRINT_REGISTER(D_00727C88, VIF1_DMA_QWC);
        PRINT_REGISTER(D_00727C98, GIF_DMA_CHCR);
        PRINT_REGISTER(D_00727CA8, GIF_DMA_TADR);
        PRINT_REGISTER(D_00727CB8, GIF_DMA_MADR);
        PRINT_REGISTER(D_00727CC8, GIF_DMA_QWC);
        PRINT_REGISTER(D_00727CD8, VIF1_STAT);
        PRINT_REGISTER(D_00727CF0, GIF_STAT);
        return -1;
    }

    if (read_register(VIF1_DMA_CHCR) & 0x100)
        status |= 1;
    if (read_register(GIF_DMA_CHCR) & 0x100)
        status |= 2;
    if (read_register(VIF1_STAT) & 0x1f000003)
        status |= 4;
    if (read_vu_status() & 0x100)
        status |= 8;
    if (read_register(GIF_STAT) & 0xc00)
        status |= 16;
    return status;
}
