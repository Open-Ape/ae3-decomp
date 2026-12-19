#include "common.h"

struct Task {
    u8 pad[0x70];
    u16 priority;
    Task *next;
};

struct TaskList {
    u8 pad[0x140];
    Task *head;
};

extern "C" {
void func_00542A98(Task *, s32, s32, s32, s32, u16);

/* Create a task and insert it into the list, kept sorted by priority. */
s32 func_005424D8(TaskList *self, s32 a, s32 b, s32 c, s32 d, u16 priority) {
    Task *cur = self->head;
    Task *t = (Task *)operator new(0x80);
    func_00542A98(t, a, b, c, d, priority);
    if (t == 0) return -1;
    if (self->head == 0 || priority < self->head->priority) {
        t->next = self->head;
        self->head = t;
        return 0;
    }
    while (cur->next != 0) {
        if (priority < cur->next->priority) break;
        cur = cur->next;
    }
    t->next = cur->next;
    cur->next = t;
    return 0;
}
}
