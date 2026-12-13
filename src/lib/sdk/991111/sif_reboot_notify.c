#include "common.h"

typedef void (*RebootHandler)(void *);
typedef struct {
    RebootHandler handler;
    void *argument;
    void *gp;
    u32 reserved;
} RebootSlot;

extern RebootSlot *userSlots __asm__("D_006A2E40");
extern u32 userCount __asm__("D_006A2E44");
extern RebootSlot systemSlots[32] __asm__("D_00771288");
void *memset(void *, int, u32);
int DIntr(void);
int enableInterrupts(void) __asm__("func_0043FBF0");

RebootSlot *sceSifSetRebootNotifyBuffer(RebootSlot *slots, u32 count)
{
    int intr = DIntr();
    RebootSlot *old = userSlots;
    userSlots = slots;
    userCount = count;
    memset(slots, 0, count * sizeof(*slots));
    if (intr)
        enableInterrupts();
    return old;
}

int sceSifAddRebootNotifyHandler(int id, RebootHandler handler, void *argument)
{
    int intr;
    void *gp;
    RebootSlot *slots;
    u32 limit;
    if (id < 0) {
        slots = systemSlots;
        id &= 0x7fffffff;
        limit = 32;
    } else {
        slots = userSlots;
        limit = userCount;
    }
    if ((u32)id >= limit)
        return 0x80000069u;
    intr = DIntr();
    slots[id].handler = handler;
    slots[id].argument = argument;
    __asm__ volatile("move %0,$gp" : "=r"(gp));
    slots[id].gp = gp;
    if (intr)
        enableInterrupts();
    return 0;
}

int sceSifRemoveRebootNotifyHandler(int id)
{
    RebootSlot *slots;
    u32 limit;
    if (id < 0) {
        slots = systemSlots;
        id &= 0x7fffffff;
        limit = 32;
    } else {
        slots = userSlots;
        limit = userCount;
    }
    if ((u32)id >= limit)
        return -105;
    slots[id].handler = NULL;
    return 0;
}
