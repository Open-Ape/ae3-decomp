#include "common.h"

typedef struct { u128 a, b; } Name;
extern char D_0071CA00[], D_0071C9E0[], StationCamera_VWaitingForEscape_vtable[];
void Timer_advance(void *, f32);
void EntityStateMachine_update(void *);
int isDebugDisplayOn(void);
int MessagePipe_takeText(void *, const char *);
void *_Znwj(u32);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(void *, const Name *);
void Timer_set(void *, f32);
void EntityStateMachine_change(void *, void *);

void StationCameraEntity_update(u8 *self)
{
    Name key;
    Timer_advance(self + 0x320, 1.0f);
    EntityStateMachine_update(*(void **)(self + 0x2E0));
    isDebugDisplayOn();
    if (MessagePipe_takeText(self + 0x334, D_0071CA00)) {
        self[0x33C] = 1;
        u8 *task = _Znwj(0x50);
        Octaword_fromText(&key, D_0071C9E0);
        /* matching device: materialize the name pointer in a1 before moving the task pointer. */
        register const Name *param asm("a1") = &key;
        __asm__("" : : "r"(param));
        EntityState_construct_base(task, param);
        *(void **)task = StationCamera_VWaitingForEscape_vtable;
        Timer_set(task + 0x40, 0.0f);
        /* matching device: issue the flag constant before reloading the target. */
        int on;
        void *target;
        __asm__ volatile("li %0,1\n\tlw %1,%2" : "=&r"(on), "=r"(target) : "m"(*(void **)(self + 0x2E0)));
        task[0x48] = on;
        int code = -2;
        *(int *)(task + 0x44) = code;
        EntityStateMachine_change(target, task);
    }
}
