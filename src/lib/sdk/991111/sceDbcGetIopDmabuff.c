#include "common.h"

extern u8 dbcClient[] __asm__("D_00755940");
extern u32 packet[36] __asm__("D_00755A40");
int sceSifCallRpc(void *, u32, int, void *, int, void *, int, void *, void *);

void *sceDbcGetIopDmabuff(void)
{
    if (sceSifCallRpc(dbcClient, 0x80001305u, 0, packet, sizeof(packet), packet, sizeof(packet), NULL, NULL) < 0)
        return NULL;
    return (void *)packet[1];
}
