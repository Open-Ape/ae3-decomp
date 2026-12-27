#include "common.h"

/* libkernl: InitAlarm */

typedef struct {
    s32 num;
    void *func;
} SyscallEntry;

extern SyscallEntry D_006A2DE0[];
extern u8 D_006A2678[];
extern u8 D_006A2DB8[];

extern void setup_alarm(s32 num, void *func);
extern int Copy_alarm(u32 dst, void *src, s32 size);
extern void FlushCache(s32 n);
extern void *GetEntryAddress_alarm(s32 num);

void InitAlarm(void)
{
    u32 i;

    if (*(volatile u32 *)0x10001810 & 0x100)
        return;

    setup_alarm(D_006A2DE0[0].num, D_006A2DE0[0].func);
    Copy_alarm(0x80076000, D_006A2678, 0x740);
    Copy_alarm(0x82000, D_006A2DB8, 0x28);
    FlushCache(0);
    FlushCache(2);
    setup_alarm(D_006A2DE0[1].num, D_006A2DE0[1].func);
    for (i = 2; i < 8; i++)
        setup_alarm(D_006A2DE0[i].num, GetEntryAddress_alarm(D_006A2DE0[i].num));
}
