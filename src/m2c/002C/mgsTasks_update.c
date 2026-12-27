/* Runs a task list: tasks flagged 4 get their remove callback and are unlinked, the others run their update
   callback unless paused (flag 2). */
#include "common.h"

typedef struct Task Task;
struct Task {
    void (*update)(Task *);
    void (*remove)(Task *);
    s32 pad8;
    Task *next;
    s32 flags;
};

typedef struct TaskList {
    Task *head;
} TaskList;

void mgsTasks_update(TaskList *l)
{
    Task *prev = 0;
    Task *t = l->head;
    while (t != 0) {
        Task *next = t->next;
        if (t->flags & 4) {
            if (t->remove)
                t->remove(t);
            if (prev)
                prev->next = next;
            else
                l->head = next;
        } else {
            if (!(t->flags & 2) && t->update)
                t->update(t);
            prev = t;
        }
        t = next;
    }
}
