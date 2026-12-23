#include "common.h"

typedef struct {
    s32 size1;
    s32 size2;
    u8 *dest1;
    u8 *dest2;
    u8 buf1[0x40];
    u8 buf2[0x40];
} CdReadData;

extern s32 D_0069A560;
s32 _sceCd_cd_callback(void *);

void _sceCd_cd_read_intr(void *data) {
    CdReadData *p = (CdReadData *)((u32)data | 0x20000000);
    s32 i;

    if (p->size1 > 0) {
        u8 *d = p->dest1;
        u8 *ud = (u8 *)((u32)d | 0x20000000);
        for (i = 0; i < p->size1; i++) {
            d[i] = ud[i] = p->buf1[i];
        }
    }
    if (p->size2 > 0) {
        u8 *d = p->dest2;
        u8 *ud = (u8 *)((u32)d | 0x20000000);
        for (i = 0; i < p->size2; i++) {
            d[i] = ud[i] = p->buf2[i];
        }
    }
    _sceCd_cd_callback(&D_0069A560);
}
