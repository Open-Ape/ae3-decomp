/* matching device: -fno-rerun-cse-after-loop preserves the retail instruction order. */
typedef struct { int first, second; } State;
typedef struct { int f0; int count; } Target;
typedef struct {
    void *vt;
    int actor;
    State state;
    void *task;
    int f14;
    Target *target;
    _Bool many;
    unsigned char mode;
    char pad1E[0x12];
    _Bool done;
} Action;
extern char monkey_WalkProcess_vtable[];
void monkey_WalkProcess_chooseStep(Action *);

void monkey_WalkProcess_construct(Action *p, int actor, Target *target, int mode)
{
    State init = {0, 0};
    p->state.first = init.first;
    p->actor = actor;
    p->task = 0;
    p->mode = mode;
    /* matching device: separate adjacent operations. */
    __asm__ volatile("");
    p->state.second = init.second;
    p->done = 0;
    /* matching device: preserve the neighboring load and store order. */
    while (0) {}
    p->f14 = 0;
    p->target = target;
    p->many = target->count >= 2;
    p->vt = monkey_WalkProcess_vtable;
    monkey_WalkProcess_chooseStep(p);
}
