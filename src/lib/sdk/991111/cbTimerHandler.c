#include "common.h"

typedef struct Counter {
    struct Counter *next;
    struct Counter *prev;
    u32 key;
    u32 flags;
    u64 base;
    u64 start;
    u64 schedule;
    u64 (*handler)(s32, u64, u64, void *, void *);
    void *gp;
    void *common;
    u32 pad34[3];
} Counter;

typedef struct TimerState {
    u64 overflow;
    u32 pad8[2];
    volatile s32 count;
    Counter *free;
    Counter *head;
    s32 cur;
} TimerState;

extern TimerState D_006A2E20;

Counter *UnlinkAlarm(Counter *p);
s32 InsertAlarm(Counter *p);
void SetNextComp(u64 t);
s32 SetT2_MODE(u32);


static inline u64 GetTime(void)
{
    u32 low = *(volatile u32 *)0x10001000;
    u32 mode = *(volatile u32 *)0x10001010;

    if (mode & 0x800) {
        D_006A2E20.overflow = *(volatile u64 *)&D_006A2E20.overflow + 1;
        SetT2_MODE(mode & ~0x400);
        low = *(volatile u32 *)0x10001000;
    }
    return ((*(volatile u64 *)&D_006A2E20.overflow << 16) | low) << ((mode & 3) << 2);
}

s32 cbTimerHandler(s32 cause, void *arg, void *addr)
{

    Counter *p;
    Counter *next;
    u64 target;
    u64 now;
    u64 ret;

    if (*(volatile u32 *)0x10001010 & 0x400) {
        p = D_006A2E20.head;
        while (p != 0) {
            target = p->schedule + p->base - p->start;
            now = GetTime();
            if (now < target) {
                break;
            }
            next = UnlinkAlarm(p);
            D_006A2E20.cur = ((u32)p << 4) | p->key;
            now = now + p->start - p->base;
            __asm__ volatile("lw $gp, %0" : : "m"(p->gp));
            ret = p->handler(((u32)p << 4) | p->key, p->schedule, now, p->common, addr);
            if (ret == 0) {
                p->flags &= ~2;
            } else if (ret == (u64)-1) {
                p->key = 0;
                p->flags = 0;
                p->next = D_006A2E20.free;
                D_006A2E20.free = p;
                D_006A2E20.count--;
            } else {
                if (ret < 0x3999) {
                    ret = 0x3999;
                }
                p->schedule += ret;
                InsertAlarm(p);
            }
            p = next;
        }
    }
    D_006A2E20.cur = -1;
    SetNextComp(GetTime());
    GetTime();
    __asm__ volatile("sync.l; ei");
    return 0;
}
