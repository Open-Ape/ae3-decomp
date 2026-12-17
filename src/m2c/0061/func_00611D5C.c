#include "common.h"

typedef struct { u128 a, b; } Name;
extern char D_0071CA00[], D_0071C9E0[], D_006B6E90[];
void func_0037A738(void *, f32);
void func_00378728(void *);
int func_0037A7AC(void);
int func_0037E060(void *, const char *);
void *_Znwj(u32);
void func_0035AB88(Name *, const char *);
void func_00378100(void *, const Name *);
void func_0037A6DC(void *, f32);
void func_00378820(void *, void *);

void func_00611D5C(u8 *self)
{
    Name key;
    func_0037A738(self + 0x320, 1.0f);
    func_00378728(*(void **)(self + 0x2E0));
    func_0037A7AC();
    if (func_0037E060(self + 0x334, D_0071CA00)) {
        self[0x33C] = 1;
        u8 *task = _Znwj(0x50);
        func_0035AB88(&key, D_0071C9E0);
        /* matching device: materialize the name pointer in a1 before moving the task pointer. */
        register const Name *param asm("a1") = &key;
        __asm__("" : : "r"(param));
        func_00378100(task, param);
        *(void **)task = D_006B6E90;
        func_0037A6DC(task + 0x40, 0.0f);
        /* matching device: issue the flag constant before reloading the target. */
        int on;
        void *target;
        __asm__ volatile("li %0,1\n\tlw %1,%2" : "=&r"(on), "=r"(target) : "m"(*(void **)(self + 0x2E0)));
        task[0x48] = on;
        int code = -2;
        *(int *)(task + 0x44) = code;
        func_00378820(target, task);
    }
}
